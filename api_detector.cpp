
#include "api_detector.h"

#include <mod/amlmod.h>
#include <mod/logger.h>

#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <atomic>

extern void UpdateAPIOverlay(const char*)
    __attribute__((weak));

static std::atomic<bool> gDetected(false);

DECL_HOOK(
    EGLBoolean,
    eglMakeCurrent,
    EGLDisplay display,
    EGLSurface draw,
    EGLSurface read,
    EGLContext context
)
{
    EGLBoolean result =
        eglMakeCurrent(display, draw, read, context);

    if (result == EGL_TRUE &&
        context != EGL_NO_CONTEXT &&
        !gDetected.exchange(true))
    {
        const char* version =
            (const char*)glGetString(GL_VERSION);

        const char* renderer =
            (const char*)glGetString(GL_RENDERER);

        const char* vendor =
            (const char*)glGetString(GL_VENDOR);

        char info[1024];

        snprintf(
            info,
            sizeof(info),
            "Rendering API: OPENGL ES\n"
            "OpenGL ES: %s\n"
            "Renderer: %s\n"
            "Vendor: %s\n"
            "Vulkan: NOT CONFIRMED\n"
            "Status: DETECTED",
            version ? version : "UNKNOWN",
            renderer ? renderer : "UNKNOWN",
            vendor ? vendor : "UNKNOWN"
        );

        logger->Info("%s", info);

        if (UpdateAPIOverlay)
            UpdateAPIOverlay(info);
    }

    return result;
}

void StartAPIDetection()
{
    void* eglHandle =
        aml->GetLibHandle("libEGL.so");

    if (!eglHandle)
    {
        logger->Error("libEGL.so handle not found");
        return;
    }

    HOOKSYM(
        eglMakeCurrent,
        eglHandle,
        "eglMakeCurrent"
    );

    logger->Info("EGL detection hook installed");
}
