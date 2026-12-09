#include "api_detector.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <dlfcn.h>
#include <cstdio>
#include <cstring>
#include <cerrno>
#include <string>

static std::string gLog;

static void AddLog(const std::string& line)
{
    gLog += line + "\n";
    logger->Info("%s", line.c_str());
}

static bool IsLibraryLoaded(const char* name)
{
    void* handle = dlopen(name, RTLD_NOW | RTLD_NOLOAD);
    if (!handle) return false;
    dlclose(handle);
    return true;
}

static bool SaveTo(const char* directory)
{
    if (!directory || !directory[0])
        return false;

    char path[1024];

    int n = snprintf(path, sizeof(path),
        "%s%sapi.log",
        directory,
        directory[strlen(directory) - 1] == '/' ? "" : "/");

    if (n <= 0 || n >= (int)sizeof(path))
        return false;

    aml->CreateDirRecursive(directory);

    FILE* file = fopen(path, "wb");

    if (!file)
    {
        logger->Error("SAVE FAILED: %s | errno=%d | %s",
            path, errno, strerror(errno));
        return false;
    }

    size_t written = fwrite(gLog.data(), 1, gLog.size(), file);
    fflush(file);
    bool ok = written == gLog.size() && !ferror(file);
    fclose(file);

    if (ok && aml->FileExists(path))
    {
        logger->Info("API LOG VERIFIED: %s | size=%zu",
            path, aml->FileSize(path));
        return true;
    }

    logger->Error("FILE VERIFY FAILED: %s", path);
    return false;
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
    AddLog("EGL context detection: NOT IMPLEMENTED");
}

void DetectVulkan()
{
    AddLog("[VULKAN]");
    AddLog("Vulkan instance detection: NOT IMPLEMENTED");
}

void WriteDetectionLog()
{
    AddLog("[SAVE DIAGNOSTIC]");
    AddLog("Trying all available AML directories.");

    bool a = SaveTo(aml->GetAndroidDataRootPath());
    bool b = SaveTo(aml->GetAndroidDataPath());
    bool c = SaveTo(aml->GetInternalModsPath());
    bool d = SaveTo(aml->GetDataPath());

    if (a || b || c || d)
        logger->Info("At least one API log was saved.");
    else
        logger->Error("ALL API LOG LOCATIONS FAILED.");
}

void StartAPIDetection()
{
    gLog.clear();

    AddLog("================================");
    AddLog("Detection Rendering API v1.1");
    AddLog("================================");

    AddLog("Detection started.");

    DetectLoadedLibraries();
    DetectOpenGLES();
    DetectVulkan();
    WriteDetectionLog();
}
