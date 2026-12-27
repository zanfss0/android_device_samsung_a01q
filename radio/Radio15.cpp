/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "Radio15.h"

#include "Convert.h"

#include <android-base/logging.h>

namespace android::hardware::radio::a01q {

using V1_0::RadioError;
using V1_0::RadioIndicationType;
using V1_0::RadioResponseInfo;
using V1_0::RadioResponseType;

namespace {

RadioResponseInfo makeInfo(int32_t serial, RadioError error) {
    RadioResponseInfo info{};
    info.type = RadioResponseType::SOLICITED;
    info.serial = serial;
    info.error = error;
    return info;
}

RadioResponseInfo notSupported(int32_t serial) {
    return makeInfo(serial, RadioError::REQUEST_NOT_SUPPORTED);
}

/** Converte as respostas 1.4 que o libradiocompat descartaria. As outras passam direto. */
class Response : public RadioResponseDelegate {
  public:
    using RadioResponseDelegate::RadioResponseDelegate;

    Return<void> setupDataCallResponse_1_4(const RadioResponseInfo& info,
                                           const V1_4::SetupDataCallResult& result) override {
        return mNext->setupDataCallResponse_1_5(info, to15(result));
    }

    Return<void> getDataCallListResponse_1_4(
            const RadioResponseInfo& info,
            const hidl_vec<V1_4::SetupDataCallResult>& results) override {
        return mNext->getDataCallListResponse_1_5(
                info, mapVec<V1_5::SetupDataCallResult>(
                              results, [](const auto& result) { return to15(result); }));
    }

    Return<void> getCellInfoListResponse_1_4(const RadioResponseInfo& info,
                                             const hidl_vec<V1_4::CellInfo>& cells) override {
        return mNext->getCellInfoListResponse_1_5(
                info,
                mapVec<V1_5::CellInfo>(cells, [](const auto& cell) { return to15(cell); }));
    }

    Return<void> getVoiceRegistrationStateResponse_1_2(
            const RadioResponseInfo& info, const V1_2::VoiceRegStateResult& result) override {
        return mNext->getVoiceRegistrationStateResponse_1_5(info, to15(result));
    }

    Return<void> getDataRegistrationStateResponse_1_4(
            const RadioResponseInfo& info, const V1_4::DataRegStateResult& result) override {
        return mNext->getDataRegistrationStateResponse_1_5(info, to15(result));
    }

    Return<void> getDataRegistrationStateResponse_1_2(
            const RadioResponseInfo& info, const V1_2::DataRegStateResult& result) override {
        V1_4::DataRegStateResult result14{};
        result14.base = result;
        return mNext->getDataRegistrationStateResponse_1_5(info, to15(result14));
    }
};

class Indication : public RadioIndicationDelegate {
  public:
    using RadioIndicationDelegate::RadioIndicationDelegate;

    Return<void> dataCallListChanged_1_4(
            RadioIndicationType type,
            const hidl_vec<V1_4::SetupDataCallResult>& results) override {
        return mNext->dataCallListChanged_1_5(
                type, mapVec<V1_5::SetupDataCallResult>(
                              results, [](const auto& result) { return to15(result); }));
    }

    Return<void> cellInfoList_1_4(RadioIndicationType type,
                                  const hidl_vec<V1_4::CellInfo>& cells) override {
        return mNext->cellInfoList_1_5(
                type,
                mapVec<V1_5::CellInfo>(cells, [](const auto& cell) { return to15(cell); }));
    }

    Return<void> networkScanResult_1_4(RadioIndicationType type,
                                       const V1_4::NetworkScanResult& result) override {
        return mNext->networkScanResult_1_5(type, to15(result));
    }
};

}  // namespace

sp<V1_5::IRadioResponse> Radio15::response() {
    std::lock_guard lock(mLock);
    CHECK(mResponse != nullptr) << "Pedido recebido antes de setResponseFunctions";
    return mResponse;
}

Return<void> Radio15::setResponseFunctions(const sp<V1_0::IRadioResponse>& response,
                                           const sp<V1_0::IRadioIndication>& indication) {
    sp<V1_5::IRadioResponse> response15 = V1_5::IRadioResponse::castFrom(response);
    sp<V1_5::IRadioIndication> indication15 = V1_5::IRadioIndication::castFrom(indication);
    CHECK(response15 != nullptr && indication15 != nullptr) << "Callbacks anteriores a 1.5";
    {
        std::lock_guard lock(mLock);
        mResponse = response15;
    }
    return mNext->setResponseFunctions(sp<Response>::make(response15),
                                       sp<Indication>::make(indication15));
}

Return<void> Radio15::setSignalStrengthReportingCriteria_1_5(
        int32_t serial, const V1_5::SignalThresholdInfo& info, V1_5::AccessNetwork accessNetwork) {
    // 1.2 aceita um unico conjunto de limites, em dBm: RSSI, RSCP ou RSRP conforme a rede
    const bool isDbm = info.signalMeasurement == V1_5::SignalMeasurementType::RSSI ||
                       info.signalMeasurement == V1_5::SignalMeasurementType::RSCP ||
                       info.signalMeasurement == V1_5::SignalMeasurementType::RSRP;
    if (!isDbm || accessNetwork == V1_5::AccessNetwork::NGRAN) {
        return response()->setSignalStrengthReportingCriteriaResponse_1_5(notSupported(serial));
    }
    return mNext->setSignalStrengthReportingCriteria(
            serial, info.hysteresisMs, info.hysteresisDb,
            info.isEnabled ? info.thresholds : hidl_vec<int32_t>{},
            static_cast<V1_2::AccessNetwork>(accessNetwork));
}

Return<void> Radio15::setLinkCapacityReportingCriteria_1_5(
        int32_t serial, int32_t hysteresisMs, int32_t hysteresisDlKbps, int32_t hysteresisUlKbps,
        const hidl_vec<int32_t>& thresholdsDownlinkKbps,
        const hidl_vec<int32_t>& thresholdsUplinkKbps, V1_5::AccessNetwork accessNetwork) {
    if (accessNetwork == V1_5::AccessNetwork::NGRAN) {
        return response()->setLinkCapacityReportingCriteriaResponse_1_5(notSupported(serial));
    }
    return mNext->setLinkCapacityReportingCriteria(
            serial, hysteresisMs, hysteresisDlKbps, hysteresisUlKbps, thresholdsDownlinkKbps,
            thresholdsUplinkKbps, static_cast<V1_2::AccessNetwork>(accessNetwork));
}

Return<void> Radio15::enableUiccApplications(int32_t serial, bool /* enable */) {
    return response()->enableUiccApplicationsResponse(notSupported(serial));
}

Return<void> Radio15::areUiccApplicationsEnabled(int32_t serial) {
    return response()->areUiccApplicationsEnabledResponse(notSupported(serial), true);
}

Return<void> Radio15::setSystemSelectionChannels_1_5(
        int32_t serial, bool specifyChannels,
        const hidl_vec<V1_5::RadioAccessSpecifier>& specifiers) {
    return mNext->setSystemSelectionChannels(
            serial, specifyChannels,
            mapVec<V1_1::RadioAccessSpecifier>(
                    specifiers, [](const auto& specifier) { return to14(specifier); }));
}

Return<void> Radio15::startNetworkScan_1_5(int32_t serial,
                                           const V1_5::NetworkScanRequest& request) {
    return mNext->startNetworkScan_1_4(serial, to14(request));
}

Return<void> Radio15::setupDataCall_1_5(int32_t serial, V1_5::AccessNetwork accessNetwork,
                                        const V1_5::DataProfileInfo& dataProfileInfo,
                                        bool roamingAllowed, V1_2::DataRequestReason reason,
                                        const hidl_vec<V1_5::LinkAddress>& addresses,
                                        const hidl_vec<hidl_string>& dnses) {
    return mNext->setupDataCall_1_4(
            serial, static_cast<V1_4::AccessNetwork>(accessNetwork), to14(dataProfileInfo),
            roamingAllowed, reason,
            mapVec<hidl_string>(addresses, [](const auto& link) { return link.address; }), dnses);
}

Return<void> Radio15::setInitialAttachApn_1_5(int32_t serial,
                                              const V1_5::DataProfileInfo& dataProfileInfo) {
    return mNext->setInitialAttachApn_1_4(serial, to14(dataProfileInfo));
}

Return<void> Radio15::setDataProfile_1_5(int32_t serial,
                                         const hidl_vec<V1_5::DataProfileInfo>& profiles) {
    return mNext->setDataProfile_1_4(
            serial, mapVec<V1_4::DataProfileInfo>(
                            profiles, [](const auto& profile) { return to14(profile); }));
}

Return<void> Radio15::setRadioPower_1_5(int32_t serial, bool powerOn, bool /* forEmergencyCall */,
                                        bool /* preferredForEmergencyCall */) {
    return mNext->setRadioPower(serial, powerOn);
}

Return<void> Radio15::setIndicationFilter_1_5(
        int32_t serial, hidl_bitfield<V1_5::IndicationFilter> indicationFilter) {
    constexpr auto kNew = static_cast<int32_t>(V1_5::IndicationFilter::REGISTRATION_FAILURE) |
                          static_cast<int32_t>(V1_5::IndicationFilter::BARRING_INFO);
    constexpr auto kAll = static_cast<int32_t>(V1_5::IndicationFilter::ALL);
    const auto filter = static_cast<int32_t>(indicationFilter);
    return mNext->setIndicationFilter_1_2(serial, filter == kAll ? kAll : filter & ~kNew);
}

Return<void> Radio15::getBarringInfo(int32_t serial) {
    return response()->getBarringInfoResponse(notSupported(serial), V1_5::CellIdentity{}, {});
}

Return<void> Radio15::getVoiceRegistrationState_1_5(int32_t serial) {
    return mNext->getVoiceRegistrationState(serial);
}

Return<void> Radio15::getDataRegistrationState_1_5(int32_t serial) {
    return mNext->getDataRegistrationState(serial);
}

Return<void> Radio15::setNetworkSelectionModeManual_1_5(int32_t serial,
                                                        const hidl_string& operatorNumeric,
                                                        V1_5::RadioAccessNetworks /* ran */) {
    return mNext->setNetworkSelectionModeManual(serial, operatorNumeric);
}

Return<void> Radio15::sendCdmaSmsExpectMore(int32_t serial, const V1_0::CdmaSmsMessage& sms) {
    return mNext->sendCdmaSms(serial, sms);
}

Return<void> Radio15::supplySimDepersonalization(int32_t serial, V1_5::PersoSubstate persoType,
                                                 const hidl_string& controlKey) {
    if (persoType == V1_5::PersoSubstate::SIM_NETWORK) {
        return mNext->supplyNetworkDepersonalization(serial, controlKey);
    }
    return response()->supplySimDepersonalizationResponse(notSupported(serial), persoType, -1);
}

}  // namespace android::hardware::radio::a01q
