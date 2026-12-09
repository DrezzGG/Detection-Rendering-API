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
    Log("================================");
    Log("Detection Rendering API v1.0");
    Log("Plugin loaded successfully");
    Log("Starting rendering API detection...");
    Log("================================");

    StartAPIDetection();
}
