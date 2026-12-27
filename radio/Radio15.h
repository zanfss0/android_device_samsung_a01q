/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include "Delegates.h"

#include <mutex>

namespace android::hardware::radio::a01q {

/**
 * Apresenta o IRadio 1.4 do rild da Samsung como um IRadio 1.5.
 *
 * O libradiocompat (ponte HIDL -> AIDL do Android) exige IRadio 1.5 e descarta as respostas 1.4 de
 * registro na rede, celulas, sinal e dados. O RIL do A01 para em 1.4. Este objeto vive dentro do
 * processo da ponte: traduz os pedidos 1.5 para 1.4 e as respostas 1.4 para 1.5.
 */
class Radio15 : public RadioDelegate {
  public:
    explicit Radio15(sp<V1_4::IRadio> hal) : RadioDelegate(std::move(hal)) {}

    Return<void> setResponseFunctions(const sp<V1_0::IRadioResponse>& response,
                                      const sp<V1_0::IRadioIndication>& indication) override;

    Return<void> setSignalStrengthReportingCriteria_1_5(
            int32_t serial, const V1_5::SignalThresholdInfo& info,
            V1_5::AccessNetwork accessNetwork) override;
    Return<void> setLinkCapacityReportingCriteria_1_5(
            int32_t serial, int32_t hysteresisMs, int32_t hysteresisDlKbps,
            int32_t hysteresisUlKbps, const hidl_vec<int32_t>& thresholdsDownlinkKbps,
            const hidl_vec<int32_t>& thresholdsUplinkKbps,
            V1_5::AccessNetwork accessNetwork) override;
    Return<void> enableUiccApplications(int32_t serial, bool enable) override;
    Return<void> areUiccApplicationsEnabled(int32_t serial) override;
    Return<void> setSystemSelectionChannels_1_5(
            int32_t serial, bool specifyChannels,
            const hidl_vec<V1_5::RadioAccessSpecifier>& specifiers) override;
    Return<void> startNetworkScan_1_5(int32_t serial,
                                      const V1_5::NetworkScanRequest& request) override;
    Return<void> setupDataCall_1_5(int32_t serial, V1_5::AccessNetwork accessNetwork,
                                   const V1_5::DataProfileInfo& dataProfileInfo,
                                   bool roamingAllowed, V1_2::DataRequestReason reason,
                                   const hidl_vec<V1_5::LinkAddress>& addresses,
                                   const hidl_vec<hidl_string>& dnses) override;
    Return<void> setInitialAttachApn_1_5(int32_t serial,
                                         const V1_5::DataProfileInfo& dataProfileInfo) override;
    Return<void> setDataProfile_1_5(int32_t serial,
                                    const hidl_vec<V1_5::DataProfileInfo>& profiles) override;
    Return<void> setRadioPower_1_5(int32_t serial, bool powerOn, bool forEmergencyCall,
                                   bool preferredForEmergencyCall) override;
    Return<void> setIndicationFilter_1_5(
            int32_t serial, hidl_bitfield<V1_5::IndicationFilter> indicationFilter) override;
    Return<void> getBarringInfo(int32_t serial) override;
    Return<void> getVoiceRegistrationState_1_5(int32_t serial) override;
    Return<void> getDataRegistrationState_1_5(int32_t serial) override;
    Return<void> setNetworkSelectionModeManual_1_5(int32_t serial,
                                                   const hidl_string& operatorNumeric,
                                                   V1_5::RadioAccessNetworks ran) override;
    Return<void> sendCdmaSmsExpectMore(int32_t serial, const V1_0::CdmaSmsMessage& sms) override;
    Return<void> supplySimDepersonalization(int32_t serial, V1_5::PersoSubstate persoType,
                                            const hidl_string& controlKey) override;

  private:
    sp<V1_5::IRadioResponse> response();

    std::mutex mLock;
    sp<V1_5::IRadioResponse> mResponse;
};

}  // namespace android::hardware::radio::a01q
