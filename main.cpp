#include <mod/amlmod.h>
#include <mod/logger.h>
#include "api_detector.h"

#include <cstdio>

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
    titleStyle.width = 0.78f;
    titleStyle.gravity = 3;

    DialogStyle infoStyle;
    infoStyle.textSize = 14.0f;
    infoStyle.text = 0xFFFFFFFF;
    infoStyle.background = 0xDD101820;
    infoStyle.cornerRadius = 8.0f;
    infoStyle.width = 0.78f;
    infoStyle.gravity = 3;

    gTitleOverlay = aml->AddOverlayText(
        "DETECTION RENDERING API",
        0.03f, 0.06f, &titleStyle
    );

    gInfoOverlay = aml->AddOverlayText(
        "OpenGL ES: UNKNOWN\n"
        "Vulkan: UNKNOWN\n"
        "Renderer: WAITING FOR CONTEXT\n"
        "Status: OVERLAY ACTIVE",
        0.03f, 0.13f, &infoStyle
    );

    if (gTitleOverlay)
        aml->ShowOverlay(gTitleOverlay);

    if (gInfoOverlay)
        aml->ShowOverlay(gInfoOverlay);

    StartAPIDetection();

    logger->Info("Persistent API overlay initialized");
}
