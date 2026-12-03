
#ifndef I_GRAPHICS_COMMON_HPP_
#define I_GRAPHICS_COMMON_HPP_

#include "tempor.h"
#include "core.hpp"

#include <glm/glm.hpp>

#include <ostream>
#include <compare>
#include <cstdint>
#include <functional>
#include <cstddef>

#include <vulkan/vulkan_core.h>


enum class GraphicsAPI : uint8_t {
    None = 0,
    Unknown = 1,
    Vulkan = 2
};

constexpr const char* kGraphicsBackendName[] = {
    "None",
    "Unknown",
    "Vulkan"
};


class Windowing;

class SDL_Window;


struct WindowWrapper {
    private:
        Windowing& wndw;
        SDL_Window* ptr;
        friend class Windowing;
        friend class std::hash<WindowWrapper>;
    
    public:
        WindowWrapper(Windowing& windowing, TprWindow window) noexcept;
        std::strong_ordering operator<=>(const WindowWrapper& other) const noexcept { return ptr <=> other.ptr; }
        bool operator==(const WindowWrapper& other) const noexcept { return ptr == other.ptr; }
        friend std::ostream& operator<<(std::ostream& stream, const WindowWrapper& id) { stream << id.ptr; return stream; }

        expected<VkSurfaceKHR, TprResult> createVkSurfaceKHR(VkInstance instance);
        void destroyVkSurfaceKHR(VkSurfaceKHR surface);
};

template <>
class std::hash<WindowWrapper> {
    public:
        size_t operator()(const WindowWrapper& id) const noexcept {
            return std::hash<SDL_Window*>{}(id.ptr);
        }
};


/* struct WindowIdentity {
    private:
        SDL_Window* ptr;
        WindowIdentity(SDL_Window* ptr) noexcept : ptr(ptr) {}
        friend class Windowing;
        friend class std::hash<WindowIdentity>;

    public:
        WindowIdentity() noexcept : ptr(nullptr) {}

        std::strong_ordering operator<=>(const WindowIdentity& other) const noexcept {
            return ptr <=> other.ptr;
        }
        bool operator==(const WindowIdentity& other) const noexcept = default;

        friend std::ostream& operator<<(std::ostream& stream, const WindowIdentity& id) {
            stream << id.ptr;
            return stream;
        }
};

template <>
class std::hash<WindowIdentity> {
    public:
        size_t operator()(const WindowIdentity& id) const noexcept {
            return std::hash<SDL_Window*>{}(id.ptr);
        }
}; */


#endif  // I_GRAPHICS_COMMON_HPP_
