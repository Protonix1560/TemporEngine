
#ifndef ASSET_STORE_COMMON_HPP_
#define ASSET_STORE_COMMON_HPP_


#include "mat/contiguous_layout.hpp"
#include "mat/interval_union.hpp"
#include "misc/array_map.hpp"

#include <cstdint>
#include <ostream>
#include <span>
#include <vector>
#include <cstddef>
#include <functional>
#include <compare>
#include <memory>
#include <cassert>
#include <cstring>


struct MeshGenerator {
    private:

    public:
};


struct MeshData {
    public:
        struct VertexPos { float x, y, z; };
        struct VertexNormal { float x, y, z; };
        struct Primitive {
            struct Attributes {
                uint32_t material;
            } attributes;
            mat::interval<uint32_t> indices;
        };

    private:
        struct Index;

        const uint32_t mIndexSize;
        const contiguous_layout<uint32_t, array_map<mat::interval<uint32_t>, Primitive, Index, VertexPos, VertexNormal>> mHeader;

        std::vector<std::byte> mData;

    public:
        MeshData(
            uint32_t indexSize, std::span<const Primitive::Attributes> primitiveAttributes, const contiguous_layout<uint32_t>& primitiveIndices,
            uint32_t vertexPosCount, uint32_t vertexNormalCount
        ) : mIndexSize(indexSize), mHeader([&]() {
            contiguous_layout<uint32_t, array_map<mat::interval<uint32_t>, Primitive, Index, VertexPos, VertexNormal>> header;
            header.resize(header.get_iter<Primitive>(), primitiveIndices.size() * sizeof(Primitive));
            header.resize(header.get_iter<Index>(), primitiveIndices.length() * indexSize);
            header.resize(header.get_iter<VertexPos>(), vertexPosCount * sizeof(VertexPos));
            header.resize(header.get_iter<VertexNormal>(), vertexNormalCount * sizeof(VertexNormal));
            return header;
        }()) {
            assert(primitiveIndices.size() == primitiveMaterials.size());
            assert(indexSize == 1 || indexSize == 2 || indexSize == 4);
            mData.resize(mHeader.length());
            for (size_t i = 0; i < primitiveIndices.size(); i++) {
                Primitive primitive{};
                primitive.indices = {primitiveIndices[i].set_begin(), primitiveIndices[i].set_end()};
                primitive.attributes = primitiveAttributes[i];
                std::memcpy(mData.data() + (mHeader.get<Primitive>().set_begin() + i * sizeof(Primitive)), &primitive, sizeof(Primitive));
            }
        }

        void writeVertexPos(const VertexPos& pos, size_t index) noexcept {
            assert(index * sizeof(VertexPos) < mHeader.get<Vertex>().size());
            std::memcpy(mData.data() + mHeader.get<VertexPos>().set_begin() + index * sizeof(VertexPos), &pos, sizeof(VertexPos));
        }
        void writeVertexNormal(const VertexNormal& normal, size_t index) noexcept {
            assert(index * sizeof(VertexNormal) < mHeader.get<Vertex>().size());
            std::memcpy(mData.data() + mHeader.get<VertexNormal>().set_begin() + index * sizeof(VertexNormal), &normal, sizeof(VertexNormal));
        }
        void writeIndex(uint32_t value, size_t index) noexcept {
            assert(index * mIndexSize < mHeader.get<Index>().size());
            switch (mIndexSize) {
                case 1: {
                    auto v = static_cast<uint8_t>(value);
                    std::memcpy(mData.data() + mHeader.get<Index>().set_begin() + index * mIndexSize, &v, mIndexSize);
                    break;
                }
                case 2: {
                    auto v = static_cast<uint16_t>(value);
                    std::memcpy(mData.data() + mHeader.get<Index>().set_begin() + index * mIndexSize, &v, mIndexSize);
                    break;
                }
                case 4: {
                    auto v = static_cast<uint32_t>(value);
                    std::memcpy(mData.data() + mHeader.get<Index>().set_begin() + index * mIndexSize, &v, mIndexSize);
                    break;
                }
                default: ;
            }
        }
        void writePrimitiveAttributes(const Primitive::Attributes& attributes, size_t index) noexcept {
            assert(index * sizeof(Primitive) < mHeader.get<Primitive>().size());
            std::memcpy(
                mData.data() + mHeader.get<Primitive>().set_begin() + index * sizeof(Primitive) + offsetof(Primitive, attributes),
                &attributes, sizeof(Primitive::Attributes)
            );
        }

        mat::view_interval<const std::byte> primitiveIndexData(size_t index) const noexcept {
            assert(index * sizeof(Primitive) < mHeader.get<Primitive>().size());
            Primitive primitive;
            std::memcpy(&primitive, mData.data() + mHeader.get<Primitive>().set_begin() + index * sizeof(Primitive), sizeof(Primitive));
            return mat::view_interval<const std::byte>{
                mData.data() + (mHeader.get<Index>().set_begin() + primitive.indices.set_begin() * mIndexSize),
                mData.data() + (mHeader.get<Index>().set_begin() + primitive.indices.set_end() * mIndexSize),
                static_cast<size_t>(primitive.indices.set_begin() * mIndexSize)
            };
        }
        const std::byte* primitiveAttributes(size_t index) const noexcept {
            assert(index * sizeof(Primitive) < mHeader.get<Primitive>().size());
            return mData.data() + mHeader.get<Primitive>().set_begin() + index * sizeof(Primitive) + offsetof(Primitive, attributes);
        }
        std::span<const std::byte> indexData() const noexcept { return (mData.data() + mHeader.get<Index>()).span(); }
        std::span<const std::byte> vertexPosData() const noexcept { return (mData.data() + mHeader.get<VertexPos>()).span(); }
        std::span<const std::byte> vertexNormalData() const noexcept { return (mData.data() + mHeader.get<VertexNormal>()).span(); }
        uint32_t indexSize() const noexcept { return mIndexSize; }
};

// TODO: review written code


class AssetStore;

struct MeshWrapper {
    private:
        std::weak_ptr<MeshData> m_ptr;
        size_t m_hash;
        MeshWrapper(const std::shared_ptr<MeshData>& ptr) noexcept : m_ptr(ptr), m_hash(std::hash<MeshData*>()(ptr.get())) {}
        friend class AssetStore;
        friend class std::hash<MeshWrapper>;

    public:
        std::weak_ordering operator<=>(const MeshWrapper& other) const noexcept {
            if (m_ptr.owner_before(other.m_ptr)) return std::weak_ordering::less;
            if (other.m_ptr.owner_before(m_ptr)) return std::weak_ordering::greater;
            return std::weak_ordering::equivalent;
        }

        bool operator==(const MeshWrapper& other) const noexcept {
            return !m_ptr.owner_before(other.m_ptr) && !other.m_ptr.owner_before(m_ptr);
        }

        std::weak_ptr<const MeshData> getMeshData() const noexcept { return m_ptr; }

        bool expired() const noexcept { return m_ptr.expired(); }

        friend std::ostream& operator<<(std::ostream& stream, const MeshWrapper& wrapper) {
            stream << wrapper.m_ptr.lock().get();
            return stream;
        }
};

template <>
class std::hash<MeshWrapper> {
    public:
        size_t operator()(const MeshWrapper& wrapper) const noexcept {
            return wrapper.m_hash;
        }
};


#endif  // ASSET_STORE_COMMON_HPP_
