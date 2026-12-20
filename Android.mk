LOCAL_PATH := $(call my-dir)

include $(CLEAR_VARS)
LOCAL_CPP_EXTENSION := .cpp .cc

ifeq ($(TARGET_ARCH_ABI), armeabi-v7a)
    LOCAL_MODULE := DrezzRadioWheel
else
    LOCAL_MODULE := DrezzRadioWheel64
endif

LOCAL_SRC_FILES := \
    src/platform/aml/PluginEntry.cpp \
    src/platform/aml/RadioWheelAmlAdapter.cpp \
    src/core/RadioWheelState.cpp \
    src/core/RadioWheelButton.cpp \
    src/core/RadioWheelInputController.cpp \\
    src/core/RadioWheelConfig.cpp

LOCAL_C_INCLUDES += \
    $(LOCAL_PATH)/deps/aml-psdk \
    $(LOCAL_PATH)/deps/AndroidModLoader

LOCAL_CPPFLAGS += -std=c++17 -O2 -DNDEBUG -fexceptions
LOCAL_CFLAGS += -O2 -DNDEBUG
LOCAL_LDLIBS += -llog -landroid

include $(BUILD_SHARED_LIBRARY)
