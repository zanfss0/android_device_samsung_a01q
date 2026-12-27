/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#define LOG_TAG "android.hardware.light-service.a01q"

#include <aidl/android/hardware/light/BnLights.h>
#include <android-base/file.h>
#include <android-base/logging.h>
#include <android-base/parseint.h>
#include <android-base/strings.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>

#include <string>
#include <vector>

using aidl::android::hardware::light::BnLights;
using aidl::android::hardware::light::HwLight;
using aidl::android::hardware::light::HwLightState;
using aidl::android::hardware::light::LightType;
using android::base::ParseUint;
using android::base::ReadFileToString;
using android::base::Trim;
using android::base::WriteStringToFile;

namespace {

// O mdss_fb registra o painel como o LED "lcd-backlight". O A01 nao tem LED de
// notificacao nem botoes iluminados: a tela e a unica luz do aparelho.
constexpr char kBrightness[] = "/sys/class/leds/lcd-backlight/brightness";
constexpr char kMaxBrightness[] = "/sys/class/leds/lcd-backlight/max_brightness";
constexpr uint32_t kMaxInput = 255;

class Lights : public BnLights {
  public:
    Lights() {
        std::string value;
        if (!ReadFileToString(kMaxBrightness, &value) || !ParseUint(Trim(value), &mMax) ||
            mMax == 0) {
            LOG(WARNING) << "max_brightness ilegivel, usando " << kMaxInput;
            mMax = kMaxInput;
        }
    }

    ndk::ScopedAStatus getLights(std::vector<HwLight>* lights) override {
        HwLight light;
        light.id = static_cast<int32_t>(LightType::BACKLIGHT);
        light.ordinal = 0;
        light.type = LightType::BACKLIGHT;
        lights->push_back(light);
        return ndk::ScopedAStatus::ok();
    }

    ndk::ScopedAStatus setLightState(int32_t id, const HwLightState& state) override {
        if (id != static_cast<int32_t>(LightType::BACKLIGHT)) {
            return ndk::ScopedAStatus::fromExceptionCode(EX_UNSUPPORTED_OPERATION);
        }

        const uint32_t color = static_cast<uint32_t>(state.color);
        const uint32_t r = (color >> 16) & 0xff, g = (color >> 8) & 0xff, b = color & 0xff;
        const uint32_t input = (77 * r + 150 * g + 29 * b) >> 8;
        uint32_t output = input * mMax / kMaxInput;
        // Brilho minimo nao pode virar tela apagada por arredondamento
        if (input > 0 && output == 0) output = 1;

        if (!WriteStringToFile(std::to_string(output), kBrightness)) {
            PLOG(ERROR) << "falha ao escrever " << kBrightness;
            return ndk::ScopedAStatus::fromServiceSpecificError(errno);
        }
        return ndk::ScopedAStatus::ok();
    }

  private:
    uint32_t mMax = kMaxInput;
};

}  // namespace

int main() {
    ABinderProcess_setThreadPoolMaxThreadCount(0);

    auto lights = ndk::SharedRefBase::make<Lights>();
    const std::string instance = std::string(Lights::descriptor) + "/default";
    CHECK_EQ(AServiceManager_addService(lights->asBinder().get(), instance.c_str()), STATUS_OK);

    ABinderProcess_joinThreadPool();
    return EXIT_FAILURE;
}
