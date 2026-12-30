/*
 * SPDX-FileCopyrightText: 2021 The Android Open Source Project
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

// Mesmo papel de hardware/interfaces/radio/aidl/compat/service, mas conversa com o IRadio 1.4 do
// rild da Samsung atraves do Radio15.

#include "Radio15.h"

#include <android-base/logging.h>
#include <android-base/properties.h>
#include <android/binder_manager.h>
#include <android/binder_process.h>
#include <libradiocompat/CallbackManager.h>
#include <libradiocompat/RadioConfig.h>
#include <libradiocompat/RadioData.h>
#include <libradiocompat/RadioMessaging.h>
#include <libradiocompat/RadioModem.h>
#include <libradiocompat/RadioNetwork.h>
#include <libradiocompat/RadioSim.h>
#include <libradiocompat/RadioVoice.h>

#include <memory>
#include <string>
#include <vector>

namespace android::hardware::radio::a01q {

namespace {

std::vector<std::shared_ptr<ndk::ICInterface>> gPublishedHals;

class HalDeathRecipient : public hidl_death_recipient {
    void serviceDied(uint64_t /* cookie */,
                     const wp<hidl::base::V1_0::IBase>& /* who */) override {
        LOG(FATAL) << "O rild morreu, reiniciando a ponte";
    }
};

const sp<HalDeathRecipient> gDeathRecipient = sp<HalDeathRecipient>::make();

void exitWithHal(const sp<hidl::base::V1_0::IBase>& hal) {
    CHECK(hal->linkToDeath(gDeathRecipient, 0).withDefault(false)) << "linkToDeath falhou";
}

void publish(const std::shared_ptr<ndk::ICInterface>& hal, const std::string& instance) {
    gPublishedHals.push_back(hal);
    CHECK_EQ(AServiceManager_addService(hal->asBinder().get(), instance.c_str()), STATUS_OK)
            << instance;
}

template <typename T>
void publishRadioHal(const std::shared_ptr<compat::DriverContext>& context,
                     const sp<V1_5::IRadio>& radio,
                     const std::shared_ptr<compat::CallbackManager>& callbacks,
                     const std::string& slot) {
    const auto instance = std::string(T::descriptor) + "/" + slot;
    if (!AServiceManager_isDeclared(instance.c_str())) {
        LOG(WARNING) << instance << " nao esta no manifesto";
        return;
    }
    publish(ndk::SharedRefBase::make<T>(context, radio, callbacks), instance);
}

void publishRadio(const std::string& slot) {
    // getService() espera o rild registrar o servico
    const sp<V1_4::IRadio> hal = V1_4::IRadio::getService(slot);
    CHECK(hal != nullptr) << "IRadio 1.4/" << slot << " nao esta no manifesto";
    exitWithHal(hal);

    const sp<V1_5::IRadio> radio = sp<Radio15>::make(hal);
    const auto context = std::make_shared<compat::DriverContext>();
    const auto callbacks = std::make_shared<compat::CallbackManager>(context, radio);

    publishRadioHal<compat::RadioData>(context, radio, callbacks, slot);
    publishRadioHal<compat::RadioMessaging>(context, radio, callbacks, slot);
    publishRadioHal<compat::RadioModem>(context, radio, callbacks, slot);
    publishRadioHal<compat::RadioNetwork>(context, radio, callbacks, slot);
    publishRadioHal<compat::RadioSim>(context, radio, callbacks, slot);
    publishRadioHal<compat::RadioVoice>(context, radio, callbacks, slot);
}

void publishRadioConfig() {
    const auto hal = config::V1_1::IRadioConfig::getService();
    CHECK(hal != nullptr) << "IRadioConfig 1.1 nao esta no manifesto";
    exitWithHal(hal);
    publish(ndk::SharedRefBase::make<compat::RadioConfig>(hal),
            std::string(compat::RadioConfig::descriptor) + "/default");
}

}  // namespace

}  // namespace android::hardware::radio::a01q

int main() {
    using namespace android::hardware::radio::a01q;

    android::base::InitLogging(nullptr, android::base::LogdLogger(android::base::RADIO));
    android::base::SetDefaultTag("radio-a01q");

    publishRadioConfig();
    publishRadio("slot1");
    // Num modelo de um chip o segundo rild fica parado, e esperar por ele
    // impediria o primeiro de funcionar
    if (android::base::GetIntProperty("ro.vendor.multisim.simslotcount", 2) > 1) {
        publishRadio("slot2");
    }

    ABinderProcess_joinThreadPool();
    LOG(FATAL) << "A ponte de radio parou";
    return EXIT_FAILURE;
}
