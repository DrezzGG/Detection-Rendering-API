
#include "api_detector.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <dlfcn.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <vulkan/vulkan.h>

#include <string>
#include <cstdio>
#include <sys/stat.h>
#include <cerrno>

static std::string gLog;

static const char* LOG_PATH =
    "/sdcard/Android/data/com.rockstargames.gtasa/api.log";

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

    AddLog(
        IsLibraryLoaded("libGTASA.so")
        ? "libGTASA.so: LOADED"
        : "libGTASA.so: NOT FOUND"
    );

    AddLog(
        IsLibraryLoaded("libEGL.so")
        ? "libEGL.so: LOADED"
        : "libEGL.so: NOT FOUND"
    );

    AddLog(
        IsLibraryLoaded("libvulkan.so")
        ? "libvulkan.so: LOADED"
        : "libvulkan.so: NOT FOUND"
    );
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

void WriteDetectionLog()
{
    AddLog("[STATUS] Initial detection completed.");

    mkdir(
        "/sdcard/Android/data/com.rockstargames.gtasa",
        0777
    );

    FILE* file = fopen(LOG_PATH, "w");

    if (!file)
    {
        logger->Info(
            "Failed to create api.log. errno=%d",
            errno
        );
        return;
    }

    fwrite(gLog.c_str(), 1, gLog.size(), file);

    fflush(file);
    fclose(file);

    logger->Info("api.log successfully written.");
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
