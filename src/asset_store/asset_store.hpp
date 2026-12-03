
#ifndef ASSET_STORE_ASSET_STORE_HPP_
#define ASSET_STORE_ASSET_STORE_HPP_

#include "tempor.h"
#include "core.hpp"
#include "assets_common.hpp"
#include "logger.hpp"
#include "filesystem.hpp"
#include "format_fix.hpp"

#include <atomic>
#include <limits>
#include <mutex>
#include <unordered_map>
#include <memory>
#include <cstdint>
#include <cstddef>
#include <stdexcept>
#include <cstring>
#include <vector>

#include <fastgltf/core.hpp>
#include <fastgltf/types.hpp>


/// @brief fastgltf::GltfDataGetter realisation for reading TprFile
/// @notice: does not create a file snapshot, so requires the file not to change
class GltfTprFileReader : public fastgltf::GltfDataGetter {
    private:
        TprFile mFile;
        Filesystem& mFs;
        std::vector<std::byte> mData;
        size_t mOffset = 0;
    public:
        GltfTprFileReader(TprFile file, Filesystem& rFs) noexcept : mFile(file), mFs(rFs) {}
        ~GltfTprFileReader() noexcept = default;

        void read(void* ptr, size_t count) override {
            if (auto r = mFs.readFile(mFile, mOffset, count, ptr); r) {
                throw std::runtime_error(format::format(
                    "GltfTprFileReader: Filesystem::readFile on File {} failed: {}",
                    get_basic_handle_index(mFile), to_underlying(r)
                ));
            }
            mOffset += count;
        }

        fastgltf::span<std::byte> read(size_t count, size_t padding) override {
            mData.resize(count + padding);
            if (auto r = mFs.readFile(mFile, mOffset, count, mData.data()); r) {
                throw std::runtime_error(format::format(
                    "GltfTprFileReader: Filesystem::readFile on File {} failed: {}",
                    get_basic_handle_index(mFile), to_underlying(r)
                ));
            }
            std::memset(mData.data() + count, 0, padding);
            mOffset += count;
            return fastgltf::span<std::byte>{mData.data(), mData.size()};
        }

        void reset() override { mOffset = 0; }

        size_t bytesRead() override { return mOffset; }

        size_t totalSize() override {
            auto sizeExp = mFs.fileSize(mFile);
            if (!sizeExp.has_value()) {
                throw std::runtime_error(format::format(
                    "GltfTprFileReader: Filesystem::fileSize on File {} failed: {}",
                    get_basic_handle_index(mFile), to_underlying(sizeExp.get_error())
                ));
            }
            return sizeExp.get_value();
        }
};



class AssetStore {
    public:
        AssetStore(Logger logger, Filesystem& rFileSys, std::atomic<TprResult>& rRunResult);
        ~AssetStore() noexcept;

        expected<TprMesh, TprResult> createMesh(const TprMeshCreateInfo& info) noexcept;
        expected<TprMesh, TprResult> cloneMeshCapability(TprMesh mesh) noexcept;
        expected<TprMesh, TprResult> attenuateMeshCapability(TprMesh mesh, TprMeshCapabilityFlags mask) noexcept;
        expected<TprMesh, TprResult> cloneMesh(TprMesh mesh) noexcept;
        void destroyMesh(TprMesh mesh) noexcept;

        expected<MeshWrapper, TprResult> getMeshWrapper(TprMesh mesh);

    private:
        struct MeshEntry {
            std::shared_ptr<MeshData> data;
        };

        struct MeshHandle {
            std::shared_ptr<MeshEntry> entry;
            TprMeshCapabilityFlags capability = std::numeric_limits<TprMeshCapabilityFlags>::max();
        };

        Logger mLogger;
        Filesystem& mrFileSys;
        std::atomic<TprResult>& mrRunResult;

        std::mutex mMutex;
        bool mInitialised = false;

        std::unordered_map<uint32_t, MeshHandle> mMeshes;
        uint32_t mMeshHandleCounter = 0;
        uint32_t mMeshEntryCounter = 0;
};

REGISTER_TYPE_NAME_S(AssetStore, "AStr");


#endif  // ASSET_STORE_ASSET_STORE_HPP_
