
#include <mod/amlmod.h>
#include <mod/logger.h>
#include "api_detector.h"

MYMOD(
    DetectionRenderingAPI,
    Detection Rendering API,
    1.3,
    DrezzGG
)


#include <mod/amlmod.h>
#include <mod/logger.h>
#include "api_detector.h"

MYMOD(
    DetectionRenderingAPI,
    Detection Rendering API,
    1.3,
    DrezzGG
)

static int gTitleOverlay = 0;
static int gInfoOverlay = 0;

void UpdateAPIOverlay(const char* text)
{
    if (gInfoOverlay != 0 && text != nullptr)
    {
        aml->SetOverlayText(gInfoOverlay, text);
        logger->Info("API overlay updated");
    }
}

void OnModLoad()
{
    logger->Info("Detection Rendering API v1.3 loaded");

    DialogStyle titleStyle;
    titleStyle.textSize = 20.0f;
    titleStyle.text = 0xFFFFFFFF;
    titleStyle.background = 0xDD101820;
    titleStyle.cornerRadius = 8.0f;
    titleStyle.width = 0.90f;
    titleStyle.gravity = 3;

    DialogStyle infoStyle;
    infoStyle.textSize = 15.0f;
    infoStyle.text = 0xFFFFFFFF;
    infoStyle.background = 0xDD101820;
    infoStyle.cornerRadius = 8.0f;
    infoStyle.width = 0.90f;
    infoStyle.gravity = 3;

    gTitleOverlay = aml->AddOverlayText(
        "DETECTION RENDERING API",
        0.03f, 0.05f, &titleStyle
    );

    gInfoOverlay = aml->AddOverlayText(
        "Rendering API: DETECTING...\n"
        "OpenGL ES: WAITING...\n"
        "Renderer: WAITING...\n"
        "Vendor: WAITING...\n"
        "Vulkan: NOT CONFIRMED\n"
        "Status: WAITING FOR EGL",
        0.03f, 0.13f, &infoStyle
    );

    if (gTitleOverlay != 0)
        aml->ShowOverlay(gTitleOverlay);

    if (gInfoOverlay != 0)
        aml->ShowOverlay(gInfoOverlay);

    if (gTitleOverlay == 0 || gInfoOverlay == 0)
    {
        logger->Error("OVERLAY CREATION FAILED");
        return;
    }

    logger->Info("PERMANENT OVERLAY READY");
    StartAPIDetection();
}

    infoStyle.width = 0.90f;
    infoStyle.gravity = 3;

    gTitleOverlay = aml->AddOverlayText(
        "DETECTION RENDERING API",
        0.03f, 0.05f, &titleStyle
    );

    gInfoOverlay = aml->AddOverlayText(
        "Rendering API: DETECTING...\n"
        "OpenGL ES: WAITING...\n"
        "Renderer: WAITING...\n"
        "Vendor: WAITING...\n"
        "Vulkan: NOT CONFIRMED\n"
        "Status: WAITING FOR EGL",
        0.03f, 0.13f, &infoStyle
    );

    if (gTitleOverlay != 0)
        aml->ShowOverlay(gTitleOverlay);

    if (gInfoOverlay != 0)
        aml->ShowOverlay(gInfoOverlay);

    if (gTitleOverlay == 0 || gInfoOverlay == 0)
    {
        logger->Error("OVERLAY CREATION FAILED");
        return;
    }

    logger->Info("PERMANENT OVERLAY READY");

    StartAPIDetection();
}
   else
        logger->Info("PERSISTENT API OVERLAY READY");

    StartAPIDetection();
}
