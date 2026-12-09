#include <mod/amlmod.h>
#include <mod/logger.h>
#include "api_detector.h"

MYMOD(
    DetectionRenderingAPI,
    Detection Rendering API,
    1.0,
    DrezzGG
)

void OnModLoad()
{
    logger->Info("================================");
    logger->Info("Detection Rendering API v1.0");
    logger->Info("Plugin loaded successfully");
    logger->Info("Starting rendering API detection...");
    logger->Info("================================");

    StartAPIDetection();
}
