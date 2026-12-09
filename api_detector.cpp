#include "api_detector.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <dlfcn.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <vulkan/vulkan.h>

#include <string>
#include <sstream>

static std::string gLog;

static void AddLog(const std::string& line)
{
    gLog += line + "\n";
    logger->Info("%s", line.c_str());
}

void DetectLoadedLibraries()
{
    AddLog("[LIBRARY DETECTION]");

    AddLog(
        dlopen("libGTASA.so", RTLD_NOLOAD)
        ? "libGTASA.so: LOADED"
        : "libGTASA.so: NOT FOUND"
    );

    AddLog(
        dlopen("libEGL.so", RTLD_NOLOAD)
        ? "libEGL.so: LOADED"
        : "libEGL.so: NOT FOUND"
    );

    AddLog(
        dlopen("libvulkan.so", RTLD_NOLOAD)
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
