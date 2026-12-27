/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "android.hardware.sensors@1.0-service.a01q"

#include <android/hardware/sensors/1.0/ISensors.h>
#include <hidl/LegacySupport.h>

using android::hardware::defaultPassthroughServiceImplementation;
using android::hardware::sensors::V1_0::ISensors;

int main() {
    // A thread principal fica bloqueada em poll(); a segunda atende o resto.
    return defaultPassthroughServiceImplementation<ISensors>(2);
}
