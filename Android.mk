LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)

LOCAL_MODULE := DetectionRenderingAPI

LOCAL_SRC_FILES := \
    main.cpp \
    api_detector.cpp \
    mod/logger.cpp \
    mod/config.cpp

LOCAL_CPPFLAGS := -std=c++17 -O2 -DNDEBUG -fvisibility=hidden

LOCAL_C_INCLUDES += \
    $(LOCAL_PATH) \
    $(LOCAL_PATH)/.deps/AndroidModLoader/template_of_mod

LOCAL_LDLIBS := -llog -ldl -landroid -lEGL -lGLESv2 -lvulkan

include $(BUILD_SHARED_LIBRARY)
