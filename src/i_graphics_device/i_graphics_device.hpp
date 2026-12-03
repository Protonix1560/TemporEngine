
#ifndef I_GRAPHICS_DEVICE_I_GRAPHICS_DEVICE_HPP_
#define I_GRAPHICS_DEVICE_I_GRAPHICS_DEVICE_HPP_


#include "core.hpp"
#include "graphics_common.hpp"
#include "tempor.h"
#include "asset_store/asset_store_common.hpp"

#include <glm/glm.hpp>

#include <memory>
#include <string_view>
#include <functional>
#include <cstdint>
#include <atomic>


// from "window_manager.hpp"
class Windowing;

// from "file_registry.hpp"
class Filesystem;

// from "logger.hpp"
class Logger;

// from "settings.hpp"
class Settings;

// from "scene_graph.hpp"
class SceneGraph;

// from "scheduler.hpp"
class Scheduler;

// from "asset_store.hpp"
class AssetStore;


class IGraphicsDevice {
    public:
        IGraphicsDevice() = default;
        virtual ~IGraphicsDevice() noexcept = default;
        virtual TprResult init() = 0;

        virtual expected<TprDepthDomain, TprResult> createDepthDomain(const TprDepthDomainCreateInfo& info) noexcept = 0;
        virtual expected<TprDepthDomain, TprResult> createDepthDomainCapability(TprDepthDomain domain, TprDepthDomainCapabilityFlags mask) noexcept = 0;
        virtual void destroyDepthDomain(TprDepthDomain domain) noexcept = 0;
        virtual expected<TprRenderTarget, TprResult> createRenderTarget(const TprRenderTargetCreateInfo& info) noexcept = 0;
        virtual expected<TprRenderTarget, TprResult> createRenderTargetCapability(TprRenderTarget target, TprRenderTargetCapabilityFlags mask) noexcept = 0;
        virtual void destroyRenderTarget(TprRenderTarget target) noexcept = 0;
        virtual expected<TprRenderTargetSet, TprResult> createRenderTargetSet(const TprRenderTargetSetCreateInfo& info) noexcept = 0;
        virtual expected<TprRenderTargetSet, TprResult> createRenderTargetSetCapability(TprRenderTargetSet set, TprRenderTargetSetCapabilityFlags mask) noexcept = 0;
        virtual void destroyRenderTargetSet(TprRenderTargetSet set) noexcept = 0;
        virtual expected<TprEntityImage, TprResult> createEntityImage(const TprEntityImageCreateInfo& info) noexcept = 0;
        virtual expected<TprEntityImage, TprResult> createEntityImageCapability(TprEntityImage image, TprEntityImageCapabilityFlags mask) noexcept = 0;
        virtual void destroyEntityImage(TprEntityImage image) noexcept = 0;
        virtual TprJob getRenderJob() noexcept = 0;
        virtual TprJob getRenderSignalJob() noexcept = 0;
        virtual TprComponent getComponentRenderable() noexcept = 0;

        virtual TprResult registerWindow(TprWindow window) noexcept = 0;
        virtual void unregisterWindow(TprWindow window) noexcept = 0;
};

REGISTER_TYPE_NAME_S(IGraphicsDevice, "GDev");
REGISTER_TYPE_NAME_S(std::unique_ptr<IGraphicsDevice>, "GDev");


struct GraphicsDeviceArgs {
    const Logger& logger;
    Filesystem& rFileSys;
    Windowing& rWin;
    Settings& rSet;
    SceneGraph& rScGr;
    Scheduler& rSched;
    AssetStore& rAstr;
    std::atomic<TprResult>& rRunResult;
    uint32_t packedEngineVersion;
};

struct GraphicsDeviceBackendInfo {
    std::function<std::unique_ptr<IGraphicsDevice>(GraphicsDeviceArgs& args)> factory;
    std::string_view name;
    GraphicsAPI graphics;
};


#endif  // I_GRAPHICS_DEVICE_I_GRAPHICS_DEVICE_HPP_
