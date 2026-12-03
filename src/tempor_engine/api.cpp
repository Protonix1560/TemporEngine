
#include "core.hpp"
#include "logger.hpp"
#include "tempor.h"
#include "plugin_loader.hpp"
#include "tempor.hpp"
#include "thread_info.hpp"

#include <span>
#include <cstdint>
#include <cstddef>

#pragma region log
    void TemporEngine::out_log(TprLogLevel logLevel, const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), logLevel);
    }
    void TemporEngine::out_error(const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_ERROR, TPR_LOG_STYLE_ERROR1);
    }
    void TemporEngine::out_warn(const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_WARN, TPR_LOG_STYLE_WARN1);
    }
    void TemporEngine::out_info(const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_INFO);
    }
    void TemporEngine::out_debug(const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_DEBUG);
    }
    void TemporEngine::out_trace(const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_TRACE);
    }
    void TemporEngine::out_logStyled(TprLogLevel logLevel, TprLogStyle logStyle, const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), logLevel, logStyle);
    }
    void TemporEngine::out_errorStyled(TprLogStyle logStyle, const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_ERROR, logStyle);
    }
    void TemporEngine::out_warnStyled(TprLogStyle logStyle, const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_WARN, logStyle);
    }
    void TemporEngine::out_infoStyled(TprLogStyle logStyle, const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_INFO, logStyle);
    }
    void TemporEngine::out_debugStyled(TprLogStyle logStyle, const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_DEBUG, logStyle);
    }
    void TemporEngine::out_traceStyled(TprLogStyle logStyle, const char* message) noexcept {
        mpOutSink->writeLog(basic_format_sequence(message), TPR_LOG_LEVEL_TRACE, logStyle);
    }
    void TemporEngine::out_writeTokenSequence(TprLogLevel level, TprLogStyle style, const TprToken* pTokens, uint32_t count) noexcept {
        if (!pTokens) return;
        format_sequence seq;
        for (auto it = pTokens; it != pTokens + count; it++) {
            auto token = *it;
            switch (token.type) {
                case TPR_TOKEN_TYPE_STRING: seq << token.str; break;
                case TPR_TOKEN_TYPE_RESET: seq << marker_reset; break;
                case TPR_TOKEN_TYPE_FOREGROUND0_DARK: seq << marker_foreground0_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND1_DARK: seq << marker_foreground1_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND2_DARK: seq << marker_foreground2_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND3_DARK: seq << marker_foreground3_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND4_DARK: seq << marker_foreground4_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND5_DARK: seq << marker_foreground5_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND6_DARK: seq << marker_foreground6_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND7_DARK: seq << marker_foreground7_dark; break;
                case TPR_TOKEN_TYPE_FOREGROUND0_BRIGHT: seq << marker_foreground0_bright; break;
                case TPR_TOKEN_TYPE_FOREGROUND1_BRIGHT: seq << marker_foreground1_bright; break;
                case TPR_TOKEN_TYPE_FOREGROUND2_BRIGHT: seq << marker_foreground2_bright; break;
                case TPR_TOKEN_TYPE_FOREGROUND3_BRIGHT: seq << marker_foreground3_bright; break;
                case TPR_TOKEN_TYPE_FOREGROUND4_BRIGHT: seq << marker_foreground4_bright; break;
                case TPR_TOKEN_TYPE_FOREGROUND5_BRIGHT: seq << marker_foreground5_bright; break;
                case TPR_TOKEN_TYPE_FOREGROUND6_BRIGHT: seq << marker_foreground6_bright; break;
                case TPR_TOKEN_TYPE_FOREGROUND7_BRIGHT: seq << marker_foreground7_bright; break;
                case TPR_TOKEN_TYPE_NO_FOREGROUND: seq << marker_no_foreground; break;
                case TPR_TOKEN_TYPE_BACKGROUND0_DARK: seq << marker_background0_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND1_DARK: seq << marker_background1_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND2_DARK: seq << marker_background2_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND3_DARK: seq << marker_background3_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND4_DARK: seq << marker_background4_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND5_DARK: seq << marker_background5_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND6_DARK: seq << marker_background6_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND7_DARK: seq << marker_background7_dark; break;
                case TPR_TOKEN_TYPE_BACKGROUND0_BRIGHT: seq << marker_background0_bright; break;
                case TPR_TOKEN_TYPE_BACKGROUND1_BRIGHT: seq << marker_background1_bright; break;
                case TPR_TOKEN_TYPE_BACKGROUND2_BRIGHT: seq << marker_background2_bright; break;
                case TPR_TOKEN_TYPE_BACKGROUND3_BRIGHT: seq << marker_background3_bright; break;
                case TPR_TOKEN_TYPE_BACKGROUND4_BRIGHT: seq << marker_background4_bright; break;
                case TPR_TOKEN_TYPE_BACKGROUND5_BRIGHT: seq << marker_background5_bright; break;
                case TPR_TOKEN_TYPE_BACKGROUND6_BRIGHT: seq << marker_background6_bright; break;
                case TPR_TOKEN_TYPE_BACKGROUND7_BRIGHT: seq << marker_background7_bright; break;
                case TPR_TOKEN_TYPE_NO_BACKGROUND: seq << marker_no_background; break;
                case TPR_TOKEN_TYPE_BOLD: seq << marker_bold; break;
                case TPR_TOKEN_TYPE_DIM: seq << marker_dim; break;
                case TPR_TOKEN_TYPE_NORMAL: seq << marker_normal; break;
                case TPR_TOKEN_TYPE_ITALIC: seq << marker_italic; break;
                case TPR_TOKEN_TYPE_NO_ITALIC: seq << marker_no_italic; break;
                case TPR_TOKEN_TYPE_UNDERLINE: seq << marker_underline; break;
                case TPR_TOKEN_TYPE_DOUBLE_UNDERLINE: seq << marker_double_underline; break;
                case TPR_TOKEN_TYPE_NO_UNDERLINE: seq << marker_no_underline; break;
                case TPR_TOKEN_TYPE_BLINK: seq << marker_blink; break;
                case TPR_TOKEN_TYPE_NO_BLINK: seq << marker_no_blink; break;
                case TPR_TOKEN_TYPE_INVERSE: seq << marker_inverse; break;
                case TPR_TOKEN_TYPE_NO_INVERSE: seq << marker_no_inverse; break;
                case TPR_TOKEN_TYPE_STRIKETHROUGH: seq << marker_strikethrough; break;
                case TPR_TOKEN_TYPE_NO_STRIKETHROUGH: seq << marker_no_strikethrough; break;
                default: continue;
            }
        }
        mpOutSink->writeLog(seq, level, style);
    }
    TprResult TemporEngine::out_writeMachineData(const char* pData, uint32_t size) noexcept {
        return mpOutSink->writeData(std::span(reinterpret_cast<const std::byte*>(pData), size));
    }
#pragma endregion  // log

#pragma region fs
TprResult TemporEngine::fs_openPathFile(const char* path, TprOpenFileFlags flags, TprFile* pFile) noexcept {
    if (!pFile) return TPR_ERROR_INVALID_VALUE;
    if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
    auto exp = mpFileSys->openPathFile(path, flags);
    if (!exp.has_value()) return exp.get_error();
    *pFile = exp.get_value();
    return TPR_SUCCESS;
}
    TprResult TemporEngine::fs_createMemoryFile(TprCreateMemoryFileFlags flags, TprFile* pFile) noexcept {
        if (!pFile) return TPR_ERROR_INVALID_VALUE;
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        auto exp = mpFileSys->createMemoryFile(flags);
        if (!exp.has_value()) return exp.get_error();
        *pFile = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::fs_cloneFileCapability(TprFile file, TprFile* pFile) noexcept {
        if (!pFile) return TPR_ERROR_INVALID_VALUE;
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        auto exp = mpFileSys->cloneFileCapability(file);
        if (!exp.has_value()) return exp.get_error();
        *pFile = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::fs_attenuateFileCapability(TprFile file, TprFileCapabilityFlags mask) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->attenuateFileCapability(file, mask);
    }
    void TemporEngine::fs_destroyFile(TprFile file) noexcept {
        if (!mpFileSys) return;
        mpFileSys->destroyFile(file);
    }
    TprResult TemporEngine::fs_cloneFile(TprFile file, TprCloneFileFlags flags, TprFile* pFile) noexcept {
        if (!pFile) return TPR_ERROR_INVALID_VALUE;
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        auto exp = mpFileSys->cloneFile(file, flags);
        if (!exp.has_value()) return exp.get_error();
        *pFile = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::fs_snapshotCommitable(TprFile snapshot, TprBool8* pValue) noexcept {
        if (!pValue) return TPR_ERROR_INVALID_VALUE;
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        auto exp = mpFileSys->snapshotCommitable(snapshot);
        if (!exp.has_value()) return exp.get_error();
        *pValue = exp.get_value() ? TPR_TRUE : TPR_FALSE;
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::fs_commitSnapshot(TprFile snapshot) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->commitSnapshot(snapshot);
    }
    TprResult TemporEngine::fs_resetSnapshot(TprFile file, uint64_t pos, uint64_t n) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->resetSnapshot(file, pos, n);
    }
    TprResult TemporEngine::fs_resizeFile(TprFile file, uint64_t newSize) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->resizeFile(file, newSize);
    }
    TprResult TemporEngine::fs_readFile(TprFile file, uint64_t pos, uint64_t n, void* pData) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->readFile(file, pos, n, pData);
    }
    TprResult TemporEngine::fs_writeFile(TprFile file, uint64_t pos, uint64_t n, const void* pData) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->writeFile(file, pos, n, pData);
    }
    TprResult TemporEngine::fs_fileSize(TprFile file, uint64_t* pSize) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        auto exp = mpFileSys->fileSize(file);
         if (!exp.has_value()) return exp.get_error();
        *pSize = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::fs_pathType(const char* path, TprPathType* pType) noexcept {
        if (!pType) return TPR_ERROR_INVALID_VALUE;
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        auto exp = mpFileSys->pathType(path);
        if (!exp.has_value()) return exp.get_error();
        *pType = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::fs_createDirectory(const char* path, TprCreateDirectoryFlags flags) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->createDirectory(path, flags);
    }
    TprResult TemporEngine::fs_touchFile(const char* path, TprTouchFileFlags flags) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->touchFile(path, flags);
    }
    TprResult TemporEngine::fs_remove(const char* path) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->remove(path);
    }
    TprResult TemporEngine::fs_move(const char* path, const char* newPath) noexcept {
        if (!mpFileSys) return TPR_ERROR_NOT_LOADED;
        return mpFileSys->move(path, newPath);
    }
#pragma endregion  // fs

#pragma region win
    TprResult TemporEngine::win_createWindow(const TprWindowCreateInfo* pInfo, TprWindow* pWindow) noexcept {
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!pWindow) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        auto exp = mpWindowing->openWindow(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        if (auto r = mpGDev->registerWindow(exp.value()); r) {
            mpWindowing->destroyWindow(exp.value());
            return r;
        }
        *pWindow = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::win_createWindowCapability(TprWindow window, TprWindowCapabilityFlags mask, TprWindow* pWindow) noexcept {
        if (!pWindow) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        auto exp = mpWindowing->createWindowCapability(window, mask);
        if (!exp.has_value()) return exp.get_error();
        if (auto r = mpGDev->registerWindow(exp.value()); r) {
            mpWindowing->destroyWindow(exp.value());
            return r;
        }
        *pWindow = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::win_destroyWindow(TprWindow window) noexcept {
        if (!mpWindowing) return;
        mpWindowing->destroyWindow(window);
        mpGDev->unregisterWindow(window);
    }
    TprResult TemporEngine::win_createAction(const TprActionCreateInfo* pInfo, TprAction* pAction) noexcept {
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!pAction) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        auto exp = mpWindowing->createAction(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        *pAction = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::win_bindActionWindow(TprAction action, TprWindow window) noexcept {
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        return mpWindowing->bindActionWindow(action, window);
    }
    TprResult TemporEngine::win_unbindActionWindow(TprAction action, TprWindow window) noexcept {
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        return mpWindowing->bindActionWindow(action, window);
    }
    TprResult TemporEngine::win_setActionProfile(TprAction action, const TprActionProfile* pProfile) noexcept {
        if (!pProfile) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        return mpWindowing->setActionProfile(action, *pProfile);
    }
    TprResult TemporEngine::win_forkAction(TprAction action, TprAction* pAction) noexcept {
        if (!pAction) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        auto exp = mpWindowing->forkAction(action);
        if (!exp.has_value()) return exp.get_error();
        *pAction = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::win_createActionCapability(TprAction action, TprActionCapabilityFlags mask, TprAction* pAction) noexcept {
        if (!pAction) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        auto exp = mpWindowing->createActionCapability(action, mask);
        if (!exp.has_value()) return exp.get_error();
        *pAction = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::win_destroyAction(TprAction action) noexcept {
        if (!mpWindowing) return;
        mpWindowing->destroyAction(action);
    }
    TprResult TemporEngine::win_getActionsHistorySize(uint32_t filterCount, const TprAction* pFilters, uint32_t* pSize) noexcept {
        if (!pSize) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        auto exp = mpWindowing->getActionsHistorySize(filterCount, pFilters);
        if (!exp.has_value()) return exp.get_error();
        *pSize = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::win_copyActionsHistory(TprActionHistoryEntry* pEntries, uint32_t filterCount, const TprAction* pFilters) noexcept {
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        return mpWindowing->copyActionsHistory(pEntries, filterCount, pFilters);
    }
    TprResult TemporEngine::win_getActionState(TprAction action, TprActionState* pState) noexcept {
        if (!pState) return TPR_ERROR_INVALID_VALUE;
        if (!mpWindowing) return TPR_ERROR_NOT_LOADED;
        auto exp = mpWindowing->getActionState(action);
        if (!exp.has_value()) return exp.get_error();
        *pState = exp.get_value();
        return TPR_SUCCESS;
    }
    TprJob TemporEngine::win_getInputUpdateJob() noexcept {
        return mpWindowing->getInputUpdateJob();
    }
#pragma endregion  // win

#pragma region scene
    TprResult TemporEngine::scene_createComponent(uint32_t componentSize, TprComponent* pComponent) noexcept {
        if (!pComponent) return TPR_ERROR_INVALID_VALUE;
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSceneGraph->createComponent(componentSize);
        if (!exp.has_value()) return exp.get_error();
        *pComponent = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::scene_destroyComponent(TprComponent component) noexcept {
        if (!mpSceneGraph) return;
        mpSceneGraph->destroyComponent(component);
    }
    TprResult TemporEngine::scene_spawnEntity(const TprComponent* pComponents, uint32_t componentCount, TprEntity* pEntity) noexcept {
        if (!pEntity) return TPR_ERROR_INVALID_VALUE;
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSceneGraph->spawnEntity(pComponents, componentCount);
        if (!exp.has_value()) return exp.get_error();
        *pEntity = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::scene_killEntity(TprEntity entity) noexcept {
        if (!mpSceneGraph) return;
        mpSceneGraph->killEntity(entity);
    }
    TprResult TemporEngine::scene_modifyEntityComponentSet(TprEntity entity, const TprComponent* pComponents, uint32_t componentCount) noexcept {
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        return mpSceneGraph->modifyEntityComponentSet(entity, pComponents, componentCount);
    }
    TprResult TemporEngine::scene_copyEntityComponentData(TprEntity entity, TprComponent component, uint32_t offset, uint32_t n, char* pData) noexcept {
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        return mpSceneGraph->copyEntityComponentData(entity, component, offset, n, pData);
    }
    TprResult TemporEngine::scene_writeEntityComponentData(TprEntity entity, TprComponent component, const char* pData, uint32_t offset, uint32_t n) noexcept {
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        return mpSceneGraph->writeEntityComponentData(entity, component, pData, offset, n);
    }
    TprResult TemporEngine::scene_getComponentChunkHandles(TprComponent component, TprFile resource) noexcept {
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        return mpSceneGraph->getComponentChunkHandles(component, resource);
    }
    uint32_t TemporEngine::scene_getComponentChunkMaxElementCount() noexcept {
        if (!mpSceneGraph) return 0;
        return mpSceneGraph->getComponentChunkMaxElementCount();
    }
    TprResult TemporEngine::scene_getComponentChunkElementCount(TprComponentChunk chunk, uint32_t* pCount) noexcept {
        if (!pCount) return TPR_ERROR_INVALID_VALUE;
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSceneGraph->getComponentChunkElementCount(chunk);
        if (!exp.has_value()) return exp.get_error();
        *pCount = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::scene_getComponentChunkVersion(TprComponentChunk chunk, uint32_t* pVersion) noexcept {
        if (!pVersion) return TPR_ERROR_INVALID_VALUE;
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSceneGraph->getComponentChunkVersion(chunk);
        if (!exp.has_value()) return exp.get_error();
        *pVersion = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::scene_copyComponentChunkData(TprComponentChunk chunk, uint32_t offset, uint32_t n, char* pData) noexcept {
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        return mpSceneGraph->copyComponentChunkData(chunk, offset, n, pData);
    }
    TprResult TemporEngine::scene_writeComponentChunkData(TprComponentChunk chunk, uint32_t version, const char* pData, uint32_t offset, uint32_t n) noexcept {
        if (!mpSceneGraph) return TPR_ERROR_NOT_LOADED;
        return mpSceneGraph->writeComponentChunkData(chunk, version, pData, offset, n);
    }
#pragma endregion  // scene

#pragma region geo
    TprResult TemporEngine::geo_createMesh(const TprMeshCreateInfo* pInfo, TprMesh* pMesh) noexcept {
        if (!pMesh) return TPR_ERROR_INVALID_VALUE;
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!mpAssetStore) return TPR_ERROR_NOT_LOADED;
        auto exp = mpAssetStore->createMesh(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        *pMesh = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::geo_createMeshCapability(TprMesh mesh, TprMeshCapabilityFlags mask, TprMesh* pMesh) noexcept {
        if (!pMesh) return TPR_ERROR_INVALID_VALUE;
        if (!mpAssetStore) return TPR_ERROR_NOT_LOADED;
        auto exp = mpAssetStore->createMeshCapability(mesh, mask);
        if (!exp.has_value()) return exp.get_error();
        *pMesh = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::geo_destroyMesh(TprMesh mesh) noexcept {
        if (!mpAssetStore) return;
        mpAssetStore->destroyMesh(mesh);
    }
    TprResult TemporEngine::geo_requireMeshLoaded(TprMesh mesh) noexcept {
        if (!mpAssetStore) return TPR_ERROR_NOT_LOADED;
        return mpAssetStore->requireMeshLoaded(mesh);
    }
    TprResult TemporEngine::geo_unrequireMeshLoaded(TprMesh mesh) noexcept {
        if (!mpAssetStore) return TPR_ERROR_NOT_LOADED;
        return mpAssetStore->unrequireMeshLoaded(mesh);
    }
#pragma endregion  // geo

#pragma region conf
    TprResult TemporEngine::conf_getRootSetting(TprSetting* pSetting) noexcept {
        if (!pSetting) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        if (!mpPlugLd) return TPR_ERROR_NOT_LOADED;
        if (!threadInfo.currentPlugin) return TPR_ERROR_INVALID_OPERATION;
        auto exp = mpSettings->createSetting(mpSettings->getRoot(), threadInfo.currentPlugin->name);
        if (!exp.has_value()) return exp.get_error();
        TprSetting value = exp.get_value();
        if (auto r = mpSettings->setSettingStruct(value); r != TPR_SUCCESS) return r;
        *pSetting = value;
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_createSetting(TprSetting baseSetting, const char* name, TprSetting* pSetting) noexcept {
        if (!pSetting) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        if (!mpPlugLd) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->createSetting(baseSetting, name);
        if (!exp.has_value()) return exp.get_error();
        *pSetting = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_readSetting(TprSetting baseSetting, const char* name, TprSetting* pSetting) noexcept {
        if (!pSetting) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        if (!mpPlugLd) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->readSetting(baseSetting, name);
        if (!exp.has_value()) return exp.get_error();
        *pSetting = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::conf_destroySetting(TprSetting setting) noexcept {
        if (!mpSettings) return;
        mpSettings->destroySetting(setting);
    }
    TprResult TemporEngine::conf_getSettingType(TprSetting setting, TprSettingType* pType) noexcept {
        if (!pType) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->getSettingType(setting);
        if (!exp.has_value()) return exp.get_error();
        *pType = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_getSettingDouble(TprSetting setting, double* pData) noexcept {
        if (!pData) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->getSettingDouble(setting);
        if (!exp.has_value()) return exp.get_error();
        *pData = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_getSettingInteger(TprSetting setting, int64_t* pData) noexcept {
        if (!pData) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->getSettingInteger(setting);
        if (!exp.has_value()) return exp.get_error();
        *pData = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_getSettingBool(TprSetting setting, TprBool8* pData) noexcept {
        if (!pData) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->getSettingBool(setting);
        if (!exp.has_value()) return exp.get_error();
        *pData = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_getSettingStringSize(TprSetting setting, uint32_t* pSize) noexcept {
        if (!pSize) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->getSettingStringSize(setting);
        if (!exp.has_value()) return exp.get_error();
        *pSize = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_copySettingString(TprSetting setting, char* pData) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->copySettingString(setting, pData);
    }
    TprResult TemporEngine::conf_setSettingDouble(TprSetting setting, double data) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->setSettingDouble(setting, data);
    }
    TprResult TemporEngine::conf_setSettingInteger(TprSetting setting, int64_t data) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->setSettingInteger(setting, data);
    }
    TprResult TemporEngine::conf_setSettingBool(TprSetting setting, TprBool8 data) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->setSettingBool(setting, data);
    }
    TprResult TemporEngine::conf_setSettingString(TprSetting setting, const char* pData) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->setSettingString(setting, pData);
    }
    TprResult TemporEngine::conf_setSettingNull(TprSetting setting) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->setSettingNull(setting);
    }
    TprResult TemporEngine::conf_unsetSetting(TprSetting setting) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->unsetSetting(setting);
    }
    TprResult TemporEngine::conf_setSettingStruct(TprSetting setting) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->setSettingStruct(setting);
    }
    TprResult TemporEngine::conf_setSettingArray(TprSetting setting) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->setSettingArray(setting);
    }
    double TemporEngine::conf_getSettingDoubleOr(TprSetting setting, double fallback) noexcept {
        if (!mpSettings) return fallback;
        return mpSettings->getSettingDoubleOr(setting, fallback);
    }
    int64_t TemporEngine::conf_getSettingIntegerOr(TprSetting setting, int64_t fallback) noexcept {
        if (!mpSettings) return fallback;
        return mpSettings->getSettingIntegerOr(setting, fallback);
    }
    TprBool8 TemporEngine::conf_getSettingBoolOr(TprSetting setting, TprBool8 fallback) noexcept {
        if (!mpSettings) return fallback;
        return mpSettings->getSettingBoolOr(setting, fallback);
    }
    TprResult TemporEngine::conf_getSettingArraySize(TprSetting setting, uint32_t* pSize) noexcept {
        if (!pSize) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->getSettingArraySize(setting);
        if (!exp.has_value()) return exp.get_error();
        *pSize = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_getSettingArrayElement(TprSetting setting, uint32_t index, TprSetting* pElement) noexcept {
        if (!pElement) return TPR_ERROR_INVALID_VALUE;
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSettings->getSettingArrayElement(setting, index);
        if (!exp.has_value()) return exp.get_error();
        *pElement = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::conf_resizeSettingArray(TprSetting setting, uint32_t size) noexcept {
        if (!mpSettings) return TPR_ERROR_NOT_LOADED;
        return mpSettings->resizeSettingArray(setting, size);
    }
#pragma endregion  // conf

#pragma region render
    TprResult TemporEngine::render_createDepthDomain(const TprDepthDomainCreateInfo* pInfo, TprDepthDomain* pDomain) noexcept {
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!pDomain) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createDepthDomain(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        *pDomain = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::render_createDepthDomainCapability(TprDepthDomain domain, TprDepthDomainCapabilityFlags mask, TprDepthDomain* pDomain) noexcept {
        if (!pDomain) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createDepthDomainCapability(domain, mask);
        if (!exp.has_value()) return exp.get_error();
        *pDomain = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::render_destroyDepthDomain(TprDepthDomain domain) noexcept {
        if (!mpGDev) return;
        mpGDev->destroyDepthDomain(domain);
    }
    TprResult TemporEngine::render_createRenderTarget(const TprRenderTargetCreateInfo* pInfo, TprRenderTarget* pTarget) noexcept {
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!pTarget) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createRenderTarget(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        *pTarget = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::render_createRenderTargetCapability(TprRenderTarget target, TprRenderTargetCapabilityFlags mask, TprRenderTarget* pTarget) noexcept {
        if (!pTarget) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createRenderTargetCapability(target, mask);
        if (!exp.has_value()) return exp.get_error();
        *pTarget = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::render_destroyRenderTarget(TprRenderTarget target) noexcept {
        if (!mpGDev) return;
        mpGDev->destroyRenderTarget(target);
    }
    TprResult TemporEngine::render_createRenderTargetSet(const TprRenderTargetSetCreateInfo* pInfo, TprRenderTargetSet* pSet) noexcept {
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!pSet) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createRenderTargetSet(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        *pSet = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::render_createRenderTargetSetCapability(TprRenderTargetSet set, TprRenderTargetSetCapabilityFlags mask, TprRenderTargetSet* pSet) noexcept {
        if (!pSet) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createRenderTargetSetCapability(set, mask);
        if (!exp.has_value()) return exp.get_error();
        *pSet = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::render_destroyRenderTargetSet(TprRenderTargetSet set) noexcept {
        if (!mpGDev) return;
        mpGDev->destroyRenderTargetSet(set);
    }
    TprResult TemporEngine::render_createEntityImage(const TprEntityImageCreateInfo* pInfo, TprEntityImage* pImage) noexcept {
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!pImage) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createEntityImage(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        *pImage = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::render_createEntityImageCapability(TprEntityImage image, TprEntityImageCapabilityFlags mask, TprEntityImage* pImage) noexcept {
        if (!pImage) return TPR_ERROR_INVALID_VALUE;
        if (!mpGDev) return TPR_ERROR_NOT_LOADED;
        auto exp = mpGDev->createEntityImageCapability(image, mask);
        if (!exp.has_value()) return exp.get_error();
        *pImage = exp.get_value();
        return TPR_SUCCESS;
    }
    void TemporEngine::render_destroyEntityImage(TprEntityImage image) noexcept {
        if (!mpGDev) return;
        mpGDev->destroyEntityImage(image);
    }
    TprJob TemporEngine::render_getRenderJob() noexcept {
        return mpGDev->getRenderJob();
    }
    TprJob TemporEngine::render_getRenderSignalJob() noexcept {
        return mpGDev->getRenderSignalJob();
    }
    TprComponent TemporEngine::render_getComponentRenderable() noexcept {
        return mpGDev->getComponentRenderable();
    }
#pragma endregion  // render

#pragma region sched
    TprResult TemporEngine::sched_createJob(const TprJobCreateInfo* pInfo, TprJob* pJob) noexcept {
        if (!pInfo) return TPR_ERROR_INVALID_VALUE;
        if (!pJob) return TPR_ERROR_INVALID_VALUE;
        if (!mpSched) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSched->createJob(*pInfo);
        if (!exp.has_value()) return exp.get_error();
        *pJob = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::sched_createJobCapability(TprJob job, TprJobCapabilityFlags mask, TprJob* pJob) noexcept {
        if (!pJob) return TPR_ERROR_INVALID_VALUE;
        if (!mpSched) return TPR_ERROR_NOT_LOADED;
        auto exp = mpSched->createJobCapability(job, mask);
        if (!exp.has_value()) return exp.get_error();
        *pJob = exp.get_value();
        return TPR_SUCCESS;
    }
    TprResult TemporEngine::sched_scheduleJob(TprJob job, uint64_t timepoint) noexcept {
        if (!mpSched) return TPR_ERROR_NOT_LOADED;
        return mpSched->scheduleJob(job, timepoint);
    }
    void TemporEngine::sched_invalidateJob(TprJob job) noexcept {
        if (!mpSched) return;
        mpSched->invalidateJob(job);
    }
    void TemporEngine::sched_destroyJob(TprJob job) noexcept {
        if (!mpSched) return;
        mpSched->destroyJob(job);
    }
    uint64_t TemporEngine::sched_now() noexcept {
        if (!mpSched) return 0;
        return mpSched->now();
    }
#pragma endregion  // sched

#pragma region life
    TprJob TemporEngine::life_getShutdownJob() noexcept {
        return mpPlugLd->getShutdownJob();
    }
    void TemporEngine::life_shutdownReady() noexcept {
        return mpPlugLd->shutdownReady();
    }
#pragma endregion  // life
