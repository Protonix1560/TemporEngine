
#include "tempor.h"
#include "tempor.hpp"

#include <cassert>
#include <cstdint>


namespace {
    TemporEngine* gEngine = nullptr;
}


namespace api {
    namespace log {
        void log(TprLogLevel logLevel, const char* message) noexcept { assert(gEngine); gEngine->out_log(logLevel, message); }
        void info(const char* message) noexcept { assert(gEngine); gEngine->out_info(message); }
        void warn(const char* message) noexcept { assert(gEngine); gEngine->out_warn(message); }
        void error(const char* message) noexcept { assert(gEngine); gEngine->out_error(message); }
        void debug(const char* message) noexcept { assert(gEngine); gEngine->out_debug(message); }
        void trace(const char* message) noexcept { assert(gEngine); gEngine->out_trace(message); }

        void logStyled(TprLogLevel logLevel, TprLogStyle logStyle, const char* message) noexcept { assert(gEngine); gEngine->out_logStyled(logLevel, logStyle, message); }
        void infoStyled(TprLogStyle logStyle, const char* message) noexcept { assert(gEngine); gEngine->out_infoStyled(logStyle, message); }
        void warnStyled(TprLogStyle logStyle, const char* message) noexcept { assert(gEngine); gEngine->out_warnStyled(logStyle, message); }
        void errorStyled(TprLogStyle logStyle, const char* message) noexcept { assert(gEngine); gEngine->out_errorStyled(logStyle, message); }
        void debugStyled(TprLogStyle logStyle, const char* message) noexcept { assert(gEngine); gEngine->out_debugStyled(logStyle, message); }
        void traceStyled(TprLogStyle logStyle, const char* message) noexcept { assert(gEngine); gEngine->out_traceStyled(logStyle, message); }

        void writeTokenSequence(TprLogLevel level, TprLogStyle style, const TprToken* pTokens, uint32_t count) noexcept {
            assert(gEngine); gEngine->out_writeTokenSequence(level, style, pTokens, count);
        }

        TprResult writeMachineData(const char* pData, uint32_t size) noexcept { assert(gEngine); return gEngine->out_writeMachineData(pData, size); }
    }
    
    namespace scene {
        TprResult createComponent(uint32_t componentSize, TprComponent* pComponent) noexcept {
            assert(gEngine); return gEngine->scene_createComponent(componentSize, pComponent);
        }
        void destroyComponent(TprComponent component) noexcept {
            assert(gEngine); gEngine->scene_destroyComponent(component);
        }
        TprResult spawnEntity(const TprComponent* pComponents, uint32_t componentCount, TprEntity* pEntity) noexcept {
            assert(gEngine); return gEngine->scene_spawnEntity(pComponents, componentCount, pEntity);
        }
        void killEntity(TprEntity entity) noexcept {
            assert(gEngine); gEngine->scene_killEntity(entity);
        }
        TprResult modifyEntityComponentSet(TprEntity entity, const TprComponent* pComponents, uint32_t componentCount) noexcept {
            assert(gEngine); return gEngine->scene_modifyEntityComponentSet(entity, pComponents, componentCount);
        }
        TprResult copyEntityComponentData(TprEntity entity, TprComponent component, uint32_t start, uint32_t n, char* componentData) noexcept {
            assert(gEngine); return gEngine->scene_copyEntityComponentData(entity, component, start, n, componentData);
        }
        TprResult writeEntityComponentData(TprEntity entity, TprComponent component, const char* componentData, uint32_t start, uint32_t n) noexcept {
            assert(gEngine); return gEngine->scene_writeEntityComponentData(entity, component, componentData, start, n);
        }
        TprResult getComponentChunkHandles(TprComponent component, TprFile resource) noexcept {
            assert(gEngine); return gEngine->scene_getComponentChunkHandles(component, resource);
        }
        uint32_t getComponentChunkMaxElementCount() noexcept {
            assert(gEngine); return gEngine->scene_getComponentChunkMaxElementCount();
        }
        TprResult getComponentChunkElementCount(TprComponentChunk chunk, uint32_t* pCount) noexcept {
            assert(gEngine); return gEngine->scene_getComponentChunkElementCount(chunk, pCount);
        }
        TprResult getComponentChunkVersion(TprComponentChunk chunk, uint32_t* pVersion) noexcept {
            assert(gEngine); return gEngine->scene_getComponentChunkVersion(chunk, pVersion);
        }
        TprResult copyComponentChunkData(TprComponentChunk chunk, uint32_t offset, uint32_t n, char* pData) noexcept {
            assert(gEngine); return gEngine->scene_copyComponentChunkData(chunk, offset, n, pData);
        }
        TprResult writeComponentChunkData(TprComponentChunk chunk, uint32_t version, const char* pData, uint32_t offset, uint32_t n) noexcept {
            assert(gEngine); return gEngine->scene_writeComponentChunkData(chunk, version, pData, offset, n);
        }
    }

    namespace fs {
        TprResult openPathFile(const char* path, TprOpenFileFlags flags, TprFile* pFile) noexcept {
            assert(gEngine); return gEngine->fs_openPathFile(path, flags, pFile);
        }
        TprResult createMemoryFile(TprCreateMemoryFileFlags flags, TprFile* pFile) noexcept {
            assert(gEngine); return gEngine->fs_createMemoryFile(flags, pFile);
        }
        TprResult cloneFileCapability(TprFile file, TprFile* pFile) noexcept {
            assert(gEngine); return gEngine->fs_cloneFileCapability(file, pFile);
        }
        TprResult attenuateFileCapability(TprFile file, TprFileCapabilityFlags mask) noexcept {
            assert(gEngine); return gEngine->fs_attenuateFileCapability(file, mask);
        }
        void destroyFile(TprFile file) noexcept {
            assert(gEngine); return gEngine->fs_destroyFile(file);
        }
        TprResult cloneFile(TprFile file, TprCloneFileFlags flags, TprFile* pFile) noexcept {
            assert(gEngine); return gEngine->fs_cloneFile(file, flags, pFile);
        }
        TprResult snapshotCommitable(TprFile snapshot, TprBool8* pValue) noexcept {
            assert(gEngine); return gEngine->fs_snapshotCommitable(snapshot, pValue);
        }
        TprResult commitSnapshot(TprFile snapshot) noexcept {
            assert(gEngine); return gEngine->fs_commitSnapshot(snapshot);
        }
        TprResult resetSnapshot(TprFile file, uint64_t pos, uint64_t n) noexcept {
            assert(gEngine); return gEngine->fs_resetSnapshot(file, pos, n);
        }
        TprResult resizeFile(TprFile file, uint64_t newSize) noexcept {
            assert(gEngine); return gEngine->fs_resizeFile(file, newSize);
        }
        TprResult readFile(TprFile file, uint64_t pos, uint64_t n, void* pData) noexcept {
            assert(gEngine); return gEngine->fs_readFile(file, pos, n, pData);
        }
        TprResult writeFile(TprFile file, uint64_t pos, uint64_t n, const void* pData) noexcept {
            assert(gEngine); return gEngine->fs_writeFile(file, pos, n, pData);
        }
        TprResult fileSize(TprFile file, uint64_t* pSize) noexcept {
            assert(gEngine); return gEngine->fs_fileSize(file, pSize);
        }
        TprResult pathType(const char* path, TprPathType* pType) noexcept {
            assert(gEngine); return gEngine->fs_pathType(path, pType);
        }
        TprResult createDirectory(const char* path, TprCreateDirectoryFlags flags) noexcept {
            assert(gEngine); return gEngine->fs_createDirectory(path, flags);
        }
        TprResult touchFile(const char* path, TprTouchFileFlags flags) noexcept {
            assert(gEngine); return gEngine->fs_touchFile(path, flags);
        }
        TprResult remove(const char* path) noexcept {
            assert(gEngine); return gEngine->fs_remove(path);
        }
        TprResult move(const char* path, const char* newPath) noexcept {
            assert(gEngine); return gEngine->fs_move(path, newPath);
        }
    }

    namespace win {
        TprResult createWindow(const TprWindowCreateInfo* pInfo, TprWindow* pWindow) noexcept {
            assert(gEngine); return gEngine->win_createWindow(pInfo, pWindow);
        }
        TprResult createWindowCapability(TprWindow window, TprWindowCapabilityFlags mask, TprWindow* pWindow) noexcept {
            assert(gEngine); return gEngine->win_createWindowCapability(window, mask, pWindow);
        }
        void destroyWindow(TprWindow window) noexcept {
            assert(gEngine); gEngine->win_destroyWindow(window);
        }
        TprResult createAction(const TprActionCreateInfo* pInfo, TprAction* pAction) noexcept {
            assert(gEngine); return gEngine->win_createAction(pInfo, pAction);
        }
        TprResult bindActionWindow(TprAction action, TprWindow window) noexcept {
            assert(gEngine); return gEngine->win_bindActionWindow(action, window);
        }
        TprResult unbindActionWindow(TprAction action, TprWindow window) noexcept {
            assert(gEngine); return gEngine->win_unbindActionWindow(action, window);
        }
        TprResult setActionProfile(TprAction action, const TprActionProfile* pProfile) noexcept {
            assert(gEngine); return gEngine->win_setActionProfile(action, pProfile);
        }
        TprResult forkAction(TprAction action, TprAction* pAction) noexcept {
            assert(gEngine); return gEngine->win_forkAction(action, pAction);
        }
        TprResult createActionCapability(TprAction action, TprActionCapabilityFlags mask, TprAction* pAction) noexcept {
            assert(gEngine); return gEngine->win_createActionCapability(action, mask, pAction);
        }
        void destroyAction(TprAction action) noexcept {
            assert(gEngine); gEngine->win_destroyAction(action);
        }
        TprResult getActionsHistorySize(uint32_t filterCount, const TprAction* pFilters, uint32_t* pSize) noexcept {
            assert(gEngine); return gEngine->win_getActionsHistorySize(filterCount, pFilters, pSize);
        }
        TprResult copyActionsHistory(TprActionHistoryEntry* pEntries, uint32_t filterCount, const TprAction* pFilters) noexcept {
            assert(gEngine); return gEngine->win_copyActionsHistory(pEntries, filterCount, pFilters);
        }
        TprResult getActionState(TprAction action, TprActionState* pState) noexcept {
            assert(gEngine); return gEngine->win_getActionState(action, pState);
        }
        TprJob getInputUpdateJob() noexcept {
            assert(gEngine); return gEngine->win_getInputUpdateJob();
        }
    }

    namespace geo {
        TprResult createMesh(const TprMeshCreateInfo* pInfo, TprMesh* pMesh) noexcept {
            assert(gEngine); return gEngine->geo_createMesh(pInfo, pMesh);
        }
        TprResult createMeshCapability(TprMesh mesh, TprMeshCapabilityFlags mask, TprMesh* pMesh) noexcept {
            assert(gEngine); return gEngine->geo_createMeshCapability(mesh, mask, pMesh);
        }
        void destroyMesh(TprMesh mesh) noexcept {
            assert(gEngine); gEngine->geo_destroyMesh(mesh);
        }
        TprResult requireMeshLoaded(TprMesh mesh) noexcept {
            assert(gEngine); return gEngine->geo_requireMeshLoaded(mesh);
        }
        TprResult unrequireMeshLoaded(TprMesh mesh) noexcept {
            assert(gEngine); return gEngine->geo_unrequireMeshLoaded(mesh);
        }
    }

    namespace conf {
        TprResult getRootSetting(TprSetting* pSetting) noexcept {
            assert(gEngine); return gEngine->conf_getRootSetting(pSetting);
        }
        TprResult createSetting(TprSetting baseSetting, const char* name, TprSetting* pSetting) noexcept {
            assert(gEngine); return gEngine->conf_createSetting(baseSetting, name, pSetting);
        }
        TprResult readSetting(TprSetting baseSetting, const char* name, TprSetting* pSetting) noexcept {
            assert(gEngine); return gEngine->conf_readSetting(baseSetting, name, pSetting);
        }
        void destroySetting(TprSetting pSetting) noexcept {
            assert(gEngine); gEngine->conf_destroySetting(pSetting);
        }
        TprResult getSettingType(TprSetting setting, TprSettingType* pType) noexcept {
            assert(gEngine); return gEngine->conf_getSettingType(setting, pType);
        }
        TprResult getSettingDouble(TprSetting setting, double* pData) noexcept {
            assert(gEngine); return gEngine->conf_getSettingDouble(setting, pData);
        }
        TprResult getSettingInteger(TprSetting setting, int64_t* pData) noexcept {
            assert(gEngine); return gEngine->conf_getSettingInteger(setting, pData);
        }
        TprResult getSettingBool(TprSetting setting, TprBool8* pData) noexcept {
            assert(gEngine); return gEngine->conf_getSettingBool(setting, pData);
        }
        double getSettingDoubleOr(TprSetting setting, double fallback) noexcept {
            assert(gEngine); return gEngine->conf_getSettingDoubleOr(setting, fallback);
        }
        int64_t getSettingIntegerOr(TprSetting setting, int64_t fallback) noexcept {
            assert(gEngine); return gEngine->conf_getSettingIntegerOr(setting, fallback);
        }
        TprBool8 getSettingBoolOr(TprSetting setting, TprBool8 fallback) noexcept {
            assert(gEngine); return gEngine->conf_getSettingBoolOr(setting, fallback);
        }
        TprResult getSettingStringSize(TprSetting setting, uint32_t* pSize) noexcept {
            assert(gEngine); return gEngine->conf_getSettingStringSize(setting, pSize);
        }
        TprResult copySettingString(TprSetting setting, char* pData) noexcept {
            assert(gEngine); return gEngine->conf_copySettingString(setting, pData);
        }
        TprResult setSettingDouble(TprSetting setting, double data) noexcept {
            assert(gEngine); return gEngine->conf_setSettingDouble(setting, data);
        }
        TprResult setSettingInteger(TprSetting setting, int64_t data) noexcept {
            assert(gEngine); return gEngine->conf_setSettingInteger(setting, data);
        }
        TprResult setSettingBool(TprSetting setting, TprBool8 data) noexcept {
            assert(gEngine); return gEngine->conf_setSettingBool(setting, data);
        }
        TprResult setSettingString(TprSetting setting, const char* pData) noexcept {
            assert(gEngine); return gEngine->conf_setSettingString(setting, pData);
        }
        TprResult setSettingNull(TprSetting setting) noexcept {
            assert(gEngine); return gEngine->conf_setSettingNull(setting);
        }
        TprResult unsetSetting(TprSetting setting) noexcept {
            assert(gEngine); return gEngine->conf_unsetSetting(setting);
        }
        TprResult setSettingStruct(TprSetting setting) noexcept {
            assert(gEngine); return gEngine->conf_setSettingStruct(setting);
        }
        TprResult setSettingArray(TprSetting setting) noexcept {
            assert(gEngine); return gEngine->conf_setSettingArray(setting);
        }
        TprResult getSettingArraySize(TprSetting setting, uint32_t* pSize) noexcept {
            assert(gEngine); return gEngine->conf_getSettingArraySize(setting, pSize);
        }
        TprResult getSettingArrayElement(TprSetting setting, uint32_t index, TprSetting* pElement) noexcept {
            assert(gEngine); return gEngine->conf_getSettingArrayElement(setting, index, pElement);
        }
        TprResult resizeSettingArray(TprSetting setting, uint32_t size) noexcept {
            assert(gEngine); return gEngine->conf_resizeSettingArray(setting, size);
        }
    }

    namespace render {
        TprResult createDepthDomain(const TprDepthDomainCreateInfo* pInfo, TprDepthDomain* pDomain) noexcept {
            assert(gEngine); return gEngine->render_createDepthDomain(pInfo, pDomain);
        }
        TprResult createDepthDomainCapability(TprDepthDomain domain, TprDepthDomainCapabilityFlags mask, TprDepthDomain* pDomain) noexcept {
            assert(gEngine); return gEngine->render_createDepthDomainCapability(domain, mask, pDomain);
        }
        void destroyDepthDomain(TprDepthDomain domain) noexcept {
            assert(gEngine); gEngine->render_destroyDepthDomain(domain);
        }
        TprResult createRenderTarget(const TprRenderTargetCreateInfo* pInfo, TprRenderTarget* pTarget) noexcept {
            assert(gEngine); return gEngine->render_createRenderTarget(pInfo, pTarget);
        }
        TprResult createRenderTargetCapability(TprRenderTarget target, TprRenderTargetCapabilityFlags mask, TprRenderTarget* pTarget) noexcept {
            assert(gEngine); return gEngine->render_createRenderTargetCapability(target, mask, pTarget);
        }
        void destroyRenderTarget(TprRenderTarget target) noexcept {
            assert(gEngine); gEngine->render_destroyRenderTarget(target);
        }
        TprResult createRenderTargetSet(const TprRenderTargetSetCreateInfo* pInfo, TprRenderTargetSet* pSet) noexcept {
            assert(gEngine); return gEngine->render_createRenderTargetSet(pInfo, pSet);
        }
        TprResult createRenderTargetSetCapability(TprRenderTargetSet set, TprRenderTargetSetCapabilityFlags mask, TprRenderTargetSet* pSet) noexcept {
            assert(gEngine); return gEngine->render_createRenderTargetSetCapability(set, mask, pSet);
        }
        void destroyRenderTargetSet(TprRenderTargetSet set) noexcept {
            assert(gEngine); gEngine->render_destroyRenderTargetSet(set);
        }
        TprResult createEntityImage(const TprEntityImageCreateInfo* pInfo, TprEntityImage* pImage) noexcept {
            assert(gEngine); return gEngine->render_createEntityImage(pInfo, pImage);
        }
        TprResult createEntityImageCapability(TprEntityImage image, TprEntityImageCapabilityFlags mask, TprEntityImage* pImage) noexcept {
            assert(gEngine); return gEngine->render_createEntityImageCapability(image, mask, pImage);
        }
        void destroyEntityImage(TprEntityImage image) noexcept {
            assert(gEngine); gEngine->render_destroyEntityImage(image);
        }
        TprJob getRenderJob() noexcept {
            assert(gEngine); return gEngine->render_getRenderJob();
        }
        TprJob getRenderSignalJob() noexcept {
            assert(gEngine); return gEngine->render_getRenderSignalJob();
        }
        TprComponent getComponentRenderable() noexcept {
            assert(gEngine); return gEngine->render_getComponentRenderable();
        }
    }

    namespace sched {
        TprResult createJob(const TprJobCreateInfo* pInfo, TprJob* pJob) noexcept {
            assert(gEngine); return gEngine->sched_createJob(pInfo, pJob);
        }
        TprResult createJobCapability(TprJob job, TprJobCapabilityFlags mask, TprJob* pJob) noexcept {
            assert(gEngine); return gEngine->sched_createJobCapability(job, mask, pJob);
        }
        TprResult scheduleJob(TprJob job, uint64_t timepoint) noexcept {
            assert(gEngine); return gEngine->sched_scheduleJob(job, timepoint);
        }
        void invalidateJob(TprJob job) noexcept {
            assert(gEngine); return gEngine->sched_invalidateJob(job);
        }
        void destroyJob(TprJob job) noexcept {
            assert(gEngine); return gEngine->sched_destroyJob(job);
        }
        uint64_t now() noexcept {
            assert(gEngine); return gEngine->sched_now();
        }
    }

    namespace life {
        TprJob getShutdownJob() noexcept {
            assert(gEngine); return gEngine->life_getShutdownJob();
        }
        void shutdownReady() noexcept {
            assert(gEngine); return gEngine->life_shutdownReady();
        }
    }
}


void TemporEngine::registerAPI() {

    gEngine = this;

    // log
    mOutAPI.log = api::log::log;
    mOutAPI.info = api::log::info;
    mOutAPI.warn = api::log::warn;
    mOutAPI.error = api::log::error;
    mOutAPI.debug = api::log::debug;
    mOutAPI.trace = api::log::trace;
    mOutAPI.logStyled = api::log::logStyled;
    mOutAPI.infoStyled = api::log::infoStyled;
    mOutAPI.warnStyled = api::log::warnStyled;
    mOutAPI.errorStyled = api::log::errorStyled;
    mOutAPI.debugStyled = api::log::debugStyled;
    mOutAPI.traceStyled = api::log::traceStyled;
    mOutAPI.writeTokenSequence = api::log::writeTokenSequence;
    mOutAPI.writeMachineData = api::log::writeMachineData;
    // vfs
    mFSAPI.openPathFile = api::fs::openPathFile;
    mFSAPI.createMemoryFile = api::fs::createMemoryFile;
    mFSAPI.cloneFileCapability = api::fs::cloneFileCapability;
    mFSAPI.attenuateFileCapability = api::fs::attenuateFileCapability;
    mFSAPI.destroyFile = api::fs::destroyFile;
    mFSAPI.cloneFile = api::fs::cloneFile;
    mFSAPI.snapshotCommitable = api::fs::snapshotCommitable;
    mFSAPI.commitSnapshot = api::fs::commitSnapshot;
    mFSAPI.resetSnapshot = api::fs::resetSnapshot;
    mFSAPI.resizeFile = api::fs::resizeFile;
    mFSAPI.readFile = api::fs::readFile;
    mFSAPI.writeFile = api::fs::writeFile;
    mFSAPI.fileSize = api::fs::fileSize;
    mFSAPI.pathType = api::fs::pathType;
    mFSAPI.createDirectory = api::fs::createDirectory;
    mFSAPI.touchFile = api::fs::touchFile;
    mFSAPI.remove = api::fs::remove;
    mFSAPI.move = api::fs::move;
    // scene
    mSceneAPI.createComponent = api::scene::createComponent;
    mSceneAPI.destroyComponent = api::scene::destroyComponent;
    mSceneAPI.spawnEntity = api::scene::spawnEntity;
    mSceneAPI.killEntity = api::scene::killEntity;
    mSceneAPI.modifyEntityComponentSet = api::scene::modifyEntityComponentSet;
    mSceneAPI.copyEntityComponentData = api::scene::copyEntityComponentData;
    mSceneAPI.writeEntityComponentData = api::scene::writeEntityComponentData;
    mSceneAPI.getComponentChunkHandles = api::scene::getComponentChunkHandles;
    mSceneAPI.getComponentChunkMaxElementCount = api::scene::getComponentChunkMaxElementCount;
    mSceneAPI.getComponentChunkElementCount = api::scene::getComponentChunkElementCount;
    mSceneAPI.getComponentChunkVersion = api::scene::getComponentChunkVersion;
    mSceneAPI.copyComponentChunkData = api::scene::copyComponentChunkData;
    mSceneAPI.writeComponentChunkData = api::scene::writeComponentChunkData;
    // geo
    mGeoAPI.createMesh = api::geo::createMesh;
    mGeoAPI.createMeshCapability = api::geo::createMeshCapability;
    mGeoAPI.destroyMesh = api::geo::destroyMesh;
    mGeoAPI.requireMeshLoaded = api::geo::requireMeshLoaded;
    mGeoAPI.unrequireMeshLoaded = api::geo::unrequireMeshLoaded;
    // win
    mWinAPI.createWindow = api::win::createWindow;
    mWinAPI.createWindowCapability = api::win::createWindowCapability;
    mWinAPI.destroyWindow = api::win::destroyWindow;
    mWinAPI.createAction = api::win::createAction;
    mWinAPI.bindActionWindow = api::win::bindActionWindow;
    mWinAPI.unbindActionWindow = api::win::unbindActionWindow;
    mWinAPI.setActionProfile = api::win::setActionProfile;
    mWinAPI.forkAction = api::win::forkAction;
    mWinAPI.createActionCapability = api::win::createActionCapability;
    mWinAPI.destroyAction = api::win::destroyAction;
    mWinAPI.getActionsHistorySize = api::win::getActionsHistorySize;
    mWinAPI.copyActionsHistory = api::win::copyActionsHistory;
    mWinAPI.getActionState = api::win::getActionState;
    mWinAPI.getInputUpdateJob = api::win::getInputUpdateJob;
    // conf
    mConfAPI.getRootSetting = api::conf::getRootSetting;
    mConfAPI.createSetting = api::conf::createSetting;
    mConfAPI.readSetting = api::conf::readSetting;
    mConfAPI.destroySetting = api::conf::destroySetting;
    mConfAPI.getSettingType = api::conf::getSettingType;
    mConfAPI.getSettingDouble = api::conf::getSettingDouble;
    mConfAPI.getSettingInteger = api::conf::getSettingInteger;
    mConfAPI.getSettingBool = api::conf::getSettingBool;
    mConfAPI.getSettingStringSize = api::conf::getSettingStringSize;
    mConfAPI.copySettingString = api::conf::copySettingString;
    mConfAPI.setSettingString = api::conf::setSettingString;
    mConfAPI.setSettingBool = api::conf::setSettingBool;
    mConfAPI.setSettingDouble = api::conf::setSettingDouble;
    mConfAPI.setSettingInteger = api::conf::setSettingInteger;
    mConfAPI.setSettingNull = api::conf::setSettingNull;
    mConfAPI.unsetSetting = api::conf::unsetSetting;
    mConfAPI.setSettingStruct = api::conf::setSettingStruct;
    mConfAPI.setSettingArray = api::conf::setSettingArray;
    mConfAPI.getSettingDoubleOr = api::conf::getSettingDoubleOr;
    mConfAPI.getSettingIntegerOr = api::conf::getSettingIntegerOr;
    mConfAPI.getSettingBoolOr = api::conf::getSettingBoolOr;
    mConfAPI.getSettingArraySize = api::conf::getSettingArraySize;
    mConfAPI.getSettingArrayElement = api::conf::getSettingArrayElement;
    mConfAPI.resizeSettingArray = api::conf::resizeSettingArray;
    // render
    mRenderAPI.createDepthDomain = api::render::createDepthDomain;
    mRenderAPI.createDepthDomainCapability = api::render::createDepthDomainCapability;
    mRenderAPI.destroyDepthDomain = api::render::destroyDepthDomain;
    mRenderAPI.createRenderTarget = api::render::createRenderTarget;
    mRenderAPI.createRenderTargetCapability = api::render::createRenderTargetCapability;
    mRenderAPI.destroyRenderTarget = api::render::destroyRenderTarget;
    mRenderAPI.createRenderTargetSet = api::render::createRenderTargetSet;
    mRenderAPI.createRenderTargetSetCapability = api::render::createRenderTargetSetCapability;
    mRenderAPI.destroyRenderTargetSet = api::render::destroyRenderTargetSet;
    mRenderAPI.createEntityImage = api::render::createEntityImage;
    mRenderAPI.createEntityImageCapability = api::render::createEntityImageCapability;
    mRenderAPI.destroyEntityImage = api::render::destroyEntityImage;
    mRenderAPI.getRenderJob = api::render::getRenderJob;
    mRenderAPI.getRenderSignalJob = api::render::getRenderSignalJob;
    mRenderAPI.getComponentRenderable = api::render::getComponentRenderable;
    // sched
    mSchedAPI.createJob = api::sched::createJob;
    mSchedAPI.createJobCapability = api::sched::createJobCapability;
    mSchedAPI.scheduleJob = api::sched::scheduleJob;
    mSchedAPI.invalidateJob = api::sched::invalidateJob;
    mSchedAPI.destroyJob = api::sched::destroyJob;
    mSchedAPI.now = api::sched::now;
    // life
    mLifeAPI.getShutdownJob = api::life::getShutdownJob;
    mLifeAPI.shutdownReady = api::life::shutdownReady;

    mAPI.out = &mOutAPI;
    mAPI.win = &mWinAPI;
    mAPI.fs = &mFSAPI;
    mAPI.scene = &mSceneAPI;
    mAPI.geo = &mGeoAPI;
    mAPI.conf = &mConfAPI;
    mAPI.render = &mRenderAPI;
    mAPI.sched = &mSchedAPI;
    mAPI.life = &mLifeAPI;
}

