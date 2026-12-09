
#include "api_detector.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <dlfcn.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <vulkan/vulkan.h>

#include <string>
#include <cstdio>
#include <cstring>

static std::string gLog;

static void AddLog(const std::string& line)
{
    gLog += line + "\n";
    logger->Info("%s", line.c_str());
}

static bool IsLibraryLoaded(const char* name)
{
    void* handle = dlopen(name, RTLD_NOW | RTLD_NOLOAD);

    if (!handle)
        return false;

    dlclose(handle);
    return true;
}

void DetectLoadedLibraries()
{
    AddLog("[LIBRARY DETECTION]");

    AddLog(IsLibraryLoaded("libGTASA.so")
        ? "libGTASA.so: LOADED"
        : "libGTASA.so: NOT FOUND");

    AddLog(IsLibraryLoaded("libEGL.so")
        ? "libEGL.so: LOADED"
        : "libEGL.so: NOT FOUND");

    AddLog(IsLibraryLoaded("libvulkan.so")
        ? "libvulkan.so: LOADED"
        : "libvulkan.so: NOT FOUND");
}

void DetectOpenGLES()
{
    AddLog("[OPENGL ES]");
    AddLog("Detection pending EGL context inspection.");
}

void DetectVulkan()
{
    AddLog("[VULKAN]");
    AddLog("Detection pending Vulkan instance inspection.");
}

static bool SaveLog(const char* basePath)
{
    if (!basePath || !basePath[0])
        return false;

    char path[512];

    size_t len = strlen(basePath);
    const char* separator =
        (len > 0 && basePath[len - 1] == '/') ? "" : "/";

    snprintf(path, sizeof(path), "%s%sapi.log",
             basePath, separator);

    bool result = aml->WriteBufferToFile(
        path,
        gLog.c_str(),
        gLog.size()
    );

    if (result)
        logger->Info("API log saved: %s", path);
    else
        logger->Error("Failed to save: %s", path);

    return result;
}

void WriteDetectionLog()
{
    AddLog("[STATUS] Initial detection completed.");

    AddLog("[LOG OUTPUT] Trying game data directory...");

    if (SaveLog(aml->GetAndroidDataRootPath()))
        return;

    AddLog("[LOG OUTPUT] Trying files directory...");

    if (SaveLog(aml->GetAndroidDataPath()))
        return;

    logger->Error("ALL LOG OUTPUT PATHS FAILED!");
}

void StartAPIDetection()
{
    gLog.clear();

    AddLog("================================");
    AddLog("Detection Rendering API v1.0");
    AddLog("================================");

    DetectLoadedLibraries();
    DetectOpenGLES();
    DetectVulkan();
    WriteDetectionLog();
}
