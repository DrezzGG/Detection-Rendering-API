
#include <mod/amlmod.h>
#include <mod/logger.h>
#include "api_detector.h"

MYMOD(
    DetectionRenderingAPI,
    Detection Rendering API,
    1.2,
    DrezzGG
)

static int gTitleOverlay = 0;
static int gInfoOverlay = 0;

void OnModLoad()
{
    logger->Info("Detection Rendering API v1.2 loaded");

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
        "OpenGL ES: WAITING FOR CONTEXT\n"
        "Renderer: WAITING FOR CONTEXT\n"
        "Vendor: WAITING FOR CONTEXT\n"
        "Vulkan: NOT CONFIRMED\n"
        "Status: INITIALIZING",
        0.03f, 0.13f, &infoStyle
    );

    logger->Info("Title overlay ID: %d", gTitleOverlay);
    logger->Info("Info overlay ID: %d", gInfoOverlay);

    if (gTitleOverlay != 0)
        aml->ShowOverlay(gTitleOverlay);

    if (gInfoOverlay != 0)
        aml->ShowOverlay(gInfoOverlay);

    if (gTitleOverlay == 0 || gInfoOverlay == 0)
        logger->Error("OVERLAY CREATION FAILED");
    else
        logger->Info("PERSISTENT API OVERLAY READY");

    StartAPIDetection();
}
