/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

// Gerado por tools/gen-radio-delegates.py. Nao edite.

#pragma once

#include <android/hardware/radio/1.5/IRadio.h>
#include <android/hardware/radio/1.5/IRadioIndication.h>
#include <android/hardware/radio/1.5/IRadioResponse.h>

#include <utility>

// clang-format off
namespace android::hardware::radio::a01q {

class RadioDelegate : public V1_5::IRadio {
  public:
    explicit RadioDelegate(::android::sp<V1_4::IRadio> next) : mNext(std::move(next)) {}

    ::android::hardware::Return<void> setResponseFunctions(const ::android::sp<::android::hardware::radio::V1_0::IRadioResponse>& radioResponse, const ::android::sp<::android::hardware::radio::V1_0::IRadioIndication>& radioIndication) override {
        return mNext->setResponseFunctions(radioResponse, radioIndication);
    }
    ::android::hardware::Return<void> getIccCardStatus(int32_t serial) override {
        return mNext->getIccCardStatus(serial);
    }
    ::android::hardware::Return<void> supplyIccPinForApp(int32_t serial, const ::android::hardware::hidl_string& pin, const ::android::hardware::hidl_string& aid) override {
        return mNext->supplyIccPinForApp(serial, pin, aid);
    }
    ::android::hardware::Return<void> supplyIccPukForApp(int32_t serial, const ::android::hardware::hidl_string& puk, const ::android::hardware::hidl_string& pin, const ::android::hardware::hidl_string& aid) override {
        return mNext->supplyIccPukForApp(serial, puk, pin, aid);
    }
    ::android::hardware::Return<void> supplyIccPin2ForApp(int32_t serial, const ::android::hardware::hidl_string& pin2, const ::android::hardware::hidl_string& aid) override {
        return mNext->supplyIccPin2ForApp(serial, pin2, aid);
    }
    ::android::hardware::Return<void> supplyIccPuk2ForApp(int32_t serial, const ::android::hardware::hidl_string& puk2, const ::android::hardware::hidl_string& pin2, const ::android::hardware::hidl_string& aid) override {
        return mNext->supplyIccPuk2ForApp(serial, puk2, pin2, aid);
    }
    ::android::hardware::Return<void> changeIccPinForApp(int32_t serial, const ::android::hardware::hidl_string& oldPin, const ::android::hardware::hidl_string& newPin, const ::android::hardware::hidl_string& aid) override {
        return mNext->changeIccPinForApp(serial, oldPin, newPin, aid);
    }
    ::android::hardware::Return<void> changeIccPin2ForApp(int32_t serial, const ::android::hardware::hidl_string& oldPin2, const ::android::hardware::hidl_string& newPin2, const ::android::hardware::hidl_string& aid) override {
        return mNext->changeIccPin2ForApp(serial, oldPin2, newPin2, aid);
    }
    ::android::hardware::Return<void> supplyNetworkDepersonalization(int32_t serial, const ::android::hardware::hidl_string& netPin) override {
        return mNext->supplyNetworkDepersonalization(serial, netPin);
    }
    ::android::hardware::Return<void> getCurrentCalls(int32_t serial) override {
        return mNext->getCurrentCalls(serial);
    }
    ::android::hardware::Return<void> dial(int32_t serial, const ::android::hardware::radio::V1_0::Dial& dialInfo) override {
        return mNext->dial(serial, dialInfo);
    }
    ::android::hardware::Return<void> getImsiForApp(int32_t serial, const ::android::hardware::hidl_string& aid) override {
        return mNext->getImsiForApp(serial, aid);
    }
    ::android::hardware::Return<void> hangup(int32_t serial, int32_t gsmIndex) override {
        return mNext->hangup(serial, gsmIndex);
    }
    ::android::hardware::Return<void> hangupWaitingOrBackground(int32_t serial) override {
        return mNext->hangupWaitingOrBackground(serial);
    }
    ::android::hardware::Return<void> hangupForegroundResumeBackground(int32_t serial) override {
        return mNext->hangupForegroundResumeBackground(serial);
    }
    ::android::hardware::Return<void> switchWaitingOrHoldingAndActive(int32_t serial) override {
        return mNext->switchWaitingOrHoldingAndActive(serial);
    }
    ::android::hardware::Return<void> conference(int32_t serial) override {
        return mNext->conference(serial);
    }
    ::android::hardware::Return<void> rejectCall(int32_t serial) override {
        return mNext->rejectCall(serial);
    }
    ::android::hardware::Return<void> getLastCallFailCause(int32_t serial) override {
        return mNext->getLastCallFailCause(serial);
    }
    ::android::hardware::Return<void> getSignalStrength(int32_t serial) override {
        return mNext->getSignalStrength(serial);
    }
    ::android::hardware::Return<void> getVoiceRegistrationState(int32_t serial) override {
        return mNext->getVoiceRegistrationState(serial);
    }
    ::android::hardware::Return<void> getDataRegistrationState(int32_t serial) override {
        return mNext->getDataRegistrationState(serial);
    }
    ::android::hardware::Return<void> getOperator(int32_t serial) override {
        return mNext->getOperator(serial);
    }
    ::android::hardware::Return<void> setRadioPower(int32_t serial, bool on) override {
        return mNext->setRadioPower(serial, on);
    }
    ::android::hardware::Return<void> sendDtmf(int32_t serial, const ::android::hardware::hidl_string& s) override {
        return mNext->sendDtmf(serial, s);
    }
    ::android::hardware::Return<void> sendSms(int32_t serial, const ::android::hardware::radio::V1_0::GsmSmsMessage& message) override {
        return mNext->sendSms(serial, message);
    }
    ::android::hardware::Return<void> sendSMSExpectMore(int32_t serial, const ::android::hardware::radio::V1_0::GsmSmsMessage& message) override {
        return mNext->sendSMSExpectMore(serial, message);
    }
    ::android::hardware::Return<void> setupDataCall(int32_t serial, ::android::hardware::radio::V1_0::RadioTechnology radioTechnology, const ::android::hardware::radio::V1_0::DataProfileInfo& dataProfileInfo, bool modemCognitive, bool roamingAllowed, bool isRoaming) override {
        return mNext->setupDataCall(serial, radioTechnology, dataProfileInfo, modemCognitive, roamingAllowed, isRoaming);
    }
    ::android::hardware::Return<void> iccIOForApp(int32_t serial, const ::android::hardware::radio::V1_0::IccIo& iccIo) override {
        return mNext->iccIOForApp(serial, iccIo);
    }
    ::android::hardware::Return<void> sendUssd(int32_t serial, const ::android::hardware::hidl_string& ussd) override {
        return mNext->sendUssd(serial, ussd);
    }
    ::android::hardware::Return<void> cancelPendingUssd(int32_t serial) override {
        return mNext->cancelPendingUssd(serial);
    }
    ::android::hardware::Return<void> getClir(int32_t serial) override {
        return mNext->getClir(serial);
    }
    ::android::hardware::Return<void> setClir(int32_t serial, int32_t status) override {
        return mNext->setClir(serial, status);
    }
    ::android::hardware::Return<void> getCallForwardStatus(int32_t serial, const ::android::hardware::radio::V1_0::CallForwardInfo& callInfo) override {
        return mNext->getCallForwardStatus(serial, callInfo);
    }
    ::android::hardware::Return<void> setCallForward(int32_t serial, const ::android::hardware::radio::V1_0::CallForwardInfo& callInfo) override {
        return mNext->setCallForward(serial, callInfo);
    }
    ::android::hardware::Return<void> getCallWaiting(int32_t serial, int32_t serviceClass) override {
        return mNext->getCallWaiting(serial, serviceClass);
    }
    ::android::hardware::Return<void> setCallWaiting(int32_t serial, bool enable, int32_t serviceClass) override {
        return mNext->setCallWaiting(serial, enable, serviceClass);
    }
    ::android::hardware::Return<void> acknowledgeLastIncomingGsmSms(int32_t serial, bool success, ::android::hardware::radio::V1_0::SmsAcknowledgeFailCause cause) override {
        return mNext->acknowledgeLastIncomingGsmSms(serial, success, cause);
    }
    ::android::hardware::Return<void> acceptCall(int32_t serial) override {
        return mNext->acceptCall(serial);
    }
    ::android::hardware::Return<void> deactivateDataCall(int32_t serial, int32_t cid, bool reasonRadioShutDown) override {
        return mNext->deactivateDataCall(serial, cid, reasonRadioShutDown);
    }
    ::android::hardware::Return<void> getFacilityLockForApp(int32_t serial, const ::android::hardware::hidl_string& facility, const ::android::hardware::hidl_string& password, int32_t serviceClass, const ::android::hardware::hidl_string& appId) override {
        return mNext->getFacilityLockForApp(serial, facility, password, serviceClass, appId);
    }
    ::android::hardware::Return<void> setFacilityLockForApp(int32_t serial, const ::android::hardware::hidl_string& facility, bool lockState, const ::android::hardware::hidl_string& password, int32_t serviceClass, const ::android::hardware::hidl_string& appId) override {
        return mNext->setFacilityLockForApp(serial, facility, lockState, password, serviceClass, appId);
    }
    ::android::hardware::Return<void> setBarringPassword(int32_t serial, const ::android::hardware::hidl_string& facility, const ::android::hardware::hidl_string& oldPassword, const ::android::hardware::hidl_string& newPassword) override {
        return mNext->setBarringPassword(serial, facility, oldPassword, newPassword);
    }
    ::android::hardware::Return<void> getNetworkSelectionMode(int32_t serial) override {
        return mNext->getNetworkSelectionMode(serial);
    }
    ::android::hardware::Return<void> setNetworkSelectionModeAutomatic(int32_t serial) override {
        return mNext->setNetworkSelectionModeAutomatic(serial);
    }
    ::android::hardware::Return<void> setNetworkSelectionModeManual(int32_t serial, const ::android::hardware::hidl_string& operatorNumeric) override {
        return mNext->setNetworkSelectionModeManual(serial, operatorNumeric);
    }
    ::android::hardware::Return<void> getAvailableNetworks(int32_t serial) override {
        return mNext->getAvailableNetworks(serial);
    }
    ::android::hardware::Return<void> startDtmf(int32_t serial, const ::android::hardware::hidl_string& s) override {
        return mNext->startDtmf(serial, s);
    }
    ::android::hardware::Return<void> stopDtmf(int32_t serial) override {
        return mNext->stopDtmf(serial);
    }
    ::android::hardware::Return<void> getBasebandVersion(int32_t serial) override {
        return mNext->getBasebandVersion(serial);
    }
    ::android::hardware::Return<void> separateConnection(int32_t serial, int32_t gsmIndex) override {
        return mNext->separateConnection(serial, gsmIndex);
    }
    ::android::hardware::Return<void> setMute(int32_t serial, bool enable) override {
        return mNext->setMute(serial, enable);
    }
    ::android::hardware::Return<void> getMute(int32_t serial) override {
        return mNext->getMute(serial);
    }
    ::android::hardware::Return<void> getClip(int32_t serial) override {
        return mNext->getClip(serial);
    }
    ::android::hardware::Return<void> getDataCallList(int32_t serial) override {
        return mNext->getDataCallList(serial);
    }
    ::android::hardware::Return<void> setSuppServiceNotifications(int32_t serial, bool enable) override {
        return mNext->setSuppServiceNotifications(serial, enable);
    }
    ::android::hardware::Return<void> writeSmsToSim(int32_t serial, const ::android::hardware::radio::V1_0::SmsWriteArgs& smsWriteArgs) override {
        return mNext->writeSmsToSim(serial, smsWriteArgs);
    }
    ::android::hardware::Return<void> deleteSmsOnSim(int32_t serial, int32_t index) override {
        return mNext->deleteSmsOnSim(serial, index);
    }
    ::android::hardware::Return<void> setBandMode(int32_t serial, ::android::hardware::radio::V1_0::RadioBandMode mode) override {
        return mNext->setBandMode(serial, mode);
    }
    ::android::hardware::Return<void> getAvailableBandModes(int32_t serial) override {
        return mNext->getAvailableBandModes(serial);
    }
    ::android::hardware::Return<void> sendEnvelope(int32_t serial, const ::android::hardware::hidl_string& command) override {
        return mNext->sendEnvelope(serial, command);
    }
    ::android::hardware::Return<void> sendTerminalResponseToSim(int32_t serial, const ::android::hardware::hidl_string& commandResponse) override {
        return mNext->sendTerminalResponseToSim(serial, commandResponse);
    }
    ::android::hardware::Return<void> handleStkCallSetupRequestFromSim(int32_t serial, bool accept) override {
        return mNext->handleStkCallSetupRequestFromSim(serial, accept);
    }
    ::android::hardware::Return<void> explicitCallTransfer(int32_t serial) override {
        return mNext->explicitCallTransfer(serial);
    }
    ::android::hardware::Return<void> setPreferredNetworkType(int32_t serial, ::android::hardware::radio::V1_0::PreferredNetworkType nwType) override {
        return mNext->setPreferredNetworkType(serial, nwType);
    }
    ::android::hardware::Return<void> getPreferredNetworkType(int32_t serial) override {
        return mNext->getPreferredNetworkType(serial);
    }
    ::android::hardware::Return<void> getNeighboringCids(int32_t serial) override {
        return mNext->getNeighboringCids(serial);
    }
    ::android::hardware::Return<void> setLocationUpdates(int32_t serial, bool enable) override {
        return mNext->setLocationUpdates(serial, enable);
    }
    ::android::hardware::Return<void> setCdmaSubscriptionSource(int32_t serial, ::android::hardware::radio::V1_0::CdmaSubscriptionSource cdmaSub) override {
        return mNext->setCdmaSubscriptionSource(serial, cdmaSub);
    }
    ::android::hardware::Return<void> setCdmaRoamingPreference(int32_t serial, ::android::hardware::radio::V1_0::CdmaRoamingType type) override {
        return mNext->setCdmaRoamingPreference(serial, type);
    }
    ::android::hardware::Return<void> getCdmaRoamingPreference(int32_t serial) override {
        return mNext->getCdmaRoamingPreference(serial);
    }
    ::android::hardware::Return<void> setTTYMode(int32_t serial, ::android::hardware::radio::V1_0::TtyMode mode) override {
        return mNext->setTTYMode(serial, mode);
    }
    ::android::hardware::Return<void> getTTYMode(int32_t serial) override {
        return mNext->getTTYMode(serial);
    }
    ::android::hardware::Return<void> setPreferredVoicePrivacy(int32_t serial, bool enable) override {
        return mNext->setPreferredVoicePrivacy(serial, enable);
    }
    ::android::hardware::Return<void> getPreferredVoicePrivacy(int32_t serial) override {
        return mNext->getPreferredVoicePrivacy(serial);
    }
    ::android::hardware::Return<void> sendCDMAFeatureCode(int32_t serial, const ::android::hardware::hidl_string& featureCode) override {
        return mNext->sendCDMAFeatureCode(serial, featureCode);
    }
    ::android::hardware::Return<void> sendBurstDtmf(int32_t serial, const ::android::hardware::hidl_string& dtmf, int32_t on, int32_t off) override {
        return mNext->sendBurstDtmf(serial, dtmf, on, off);
    }
    ::android::hardware::Return<void> sendCdmaSms(int32_t serial, const ::android::hardware::radio::V1_0::CdmaSmsMessage& sms) override {
        return mNext->sendCdmaSms(serial, sms);
    }
    ::android::hardware::Return<void> acknowledgeLastIncomingCdmaSms(int32_t serial, const ::android::hardware::radio::V1_0::CdmaSmsAck& smsAck) override {
        return mNext->acknowledgeLastIncomingCdmaSms(serial, smsAck);
    }
    ::android::hardware::Return<void> getGsmBroadcastConfig(int32_t serial) override {
        return mNext->getGsmBroadcastConfig(serial);
    }
    ::android::hardware::Return<void> setGsmBroadcastConfig(int32_t serial, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::GsmBroadcastSmsConfigInfo>& configInfo) override {
        return mNext->setGsmBroadcastConfig(serial, configInfo);
    }
    ::android::hardware::Return<void> setGsmBroadcastActivation(int32_t serial, bool activate) override {
        return mNext->setGsmBroadcastActivation(serial, activate);
    }
    ::android::hardware::Return<void> getCdmaBroadcastConfig(int32_t serial) override {
        return mNext->getCdmaBroadcastConfig(serial);
    }
    ::android::hardware::Return<void> setCdmaBroadcastConfig(int32_t serial, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::CdmaBroadcastSmsConfigInfo>& configInfo) override {
        return mNext->setCdmaBroadcastConfig(serial, configInfo);
    }
    ::android::hardware::Return<void> setCdmaBroadcastActivation(int32_t serial, bool activate) override {
        return mNext->setCdmaBroadcastActivation(serial, activate);
    }
    ::android::hardware::Return<void> getCDMASubscription(int32_t serial) override {
        return mNext->getCDMASubscription(serial);
    }
    ::android::hardware::Return<void> writeSmsToRuim(int32_t serial, const ::android::hardware::radio::V1_0::CdmaSmsWriteArgs& cdmaSms) override {
        return mNext->writeSmsToRuim(serial, cdmaSms);
    }
    ::android::hardware::Return<void> deleteSmsOnRuim(int32_t serial, int32_t index) override {
        return mNext->deleteSmsOnRuim(serial, index);
    }
    ::android::hardware::Return<void> getDeviceIdentity(int32_t serial) override {
        return mNext->getDeviceIdentity(serial);
    }
    ::android::hardware::Return<void> exitEmergencyCallbackMode(int32_t serial) override {
        return mNext->exitEmergencyCallbackMode(serial);
    }
    ::android::hardware::Return<void> getSmscAddress(int32_t serial) override {
        return mNext->getSmscAddress(serial);
    }
    ::android::hardware::Return<void> setSmscAddress(int32_t serial, const ::android::hardware::hidl_string& smsc) override {
        return mNext->setSmscAddress(serial, smsc);
    }
    ::android::hardware::Return<void> reportSmsMemoryStatus(int32_t serial, bool available) override {
        return mNext->reportSmsMemoryStatus(serial, available);
    }
    ::android::hardware::Return<void> reportStkServiceIsRunning(int32_t serial) override {
        return mNext->reportStkServiceIsRunning(serial);
    }
    ::android::hardware::Return<void> getCdmaSubscriptionSource(int32_t serial) override {
        return mNext->getCdmaSubscriptionSource(serial);
    }
    ::android::hardware::Return<void> requestIsimAuthentication(int32_t serial, const ::android::hardware::hidl_string& challenge) override {
        return mNext->requestIsimAuthentication(serial, challenge);
    }
    ::android::hardware::Return<void> acknowledgeIncomingGsmSmsWithPdu(int32_t serial, bool success, const ::android::hardware::hidl_string& ackPdu) override {
        return mNext->acknowledgeIncomingGsmSmsWithPdu(serial, success, ackPdu);
    }
    ::android::hardware::Return<void> sendEnvelopeWithStatus(int32_t serial, const ::android::hardware::hidl_string& contents) override {
        return mNext->sendEnvelopeWithStatus(serial, contents);
    }
    ::android::hardware::Return<void> getVoiceRadioTechnology(int32_t serial) override {
        return mNext->getVoiceRadioTechnology(serial);
    }
    ::android::hardware::Return<void> getCellInfoList(int32_t serial) override {
        return mNext->getCellInfoList(serial);
    }
    ::android::hardware::Return<void> setCellInfoListRate(int32_t serial, int32_t rate) override {
        return mNext->setCellInfoListRate(serial, rate);
    }
    ::android::hardware::Return<void> setInitialAttachApn(int32_t serial, const ::android::hardware::radio::V1_0::DataProfileInfo& dataProfileInfo, bool modemCognitive, bool isRoaming) override {
        return mNext->setInitialAttachApn(serial, dataProfileInfo, modemCognitive, isRoaming);
    }
    ::android::hardware::Return<void> getImsRegistrationState(int32_t serial) override {
        return mNext->getImsRegistrationState(serial);
    }
    ::android::hardware::Return<void> sendImsSms(int32_t serial, const ::android::hardware::radio::V1_0::ImsSmsMessage& message) override {
        return mNext->sendImsSms(serial, message);
    }
    ::android::hardware::Return<void> iccTransmitApduBasicChannel(int32_t serial, const ::android::hardware::radio::V1_0::SimApdu& message) override {
        return mNext->iccTransmitApduBasicChannel(serial, message);
    }
    ::android::hardware::Return<void> iccOpenLogicalChannel(int32_t serial, const ::android::hardware::hidl_string& aid, int32_t p2) override {
        return mNext->iccOpenLogicalChannel(serial, aid, p2);
    }
    ::android::hardware::Return<void> iccCloseLogicalChannel(int32_t serial, int32_t channelId) override {
        return mNext->iccCloseLogicalChannel(serial, channelId);
    }
    ::android::hardware::Return<void> iccTransmitApduLogicalChannel(int32_t serial, const ::android::hardware::radio::V1_0::SimApdu& message) override {
        return mNext->iccTransmitApduLogicalChannel(serial, message);
    }
    ::android::hardware::Return<void> nvReadItem(int32_t serial, ::android::hardware::radio::V1_0::NvItem itemId) override {
        return mNext->nvReadItem(serial, itemId);
    }
    ::android::hardware::Return<void> nvWriteItem(int32_t serial, const ::android::hardware::radio::V1_0::NvWriteItem& item) override {
        return mNext->nvWriteItem(serial, item);
    }
    ::android::hardware::Return<void> nvWriteCdmaPrl(int32_t serial, const ::android::hardware::hidl_vec<uint8_t>& prl) override {
        return mNext->nvWriteCdmaPrl(serial, prl);
    }
    ::android::hardware::Return<void> nvResetConfig(int32_t serial, ::android::hardware::radio::V1_0::ResetNvType resetType) override {
        return mNext->nvResetConfig(serial, resetType);
    }
    ::android::hardware::Return<void> setUiccSubscription(int32_t serial, const ::android::hardware::radio::V1_0::SelectUiccSub& uiccSub) override {
        return mNext->setUiccSubscription(serial, uiccSub);
    }
    ::android::hardware::Return<void> setDataAllowed(int32_t serial, bool allow) override {
        return mNext->setDataAllowed(serial, allow);
    }
    ::android::hardware::Return<void> getHardwareConfig(int32_t serial) override {
        return mNext->getHardwareConfig(serial);
    }
    ::android::hardware::Return<void> requestIccSimAuthentication(int32_t serial, int32_t authContext, const ::android::hardware::hidl_string& authData, const ::android::hardware::hidl_string& aid) override {
        return mNext->requestIccSimAuthentication(serial, authContext, authData, aid);
    }
    ::android::hardware::Return<void> setDataProfile(int32_t serial, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::DataProfileInfo>& profiles, bool isRoaming) override {
        return mNext->setDataProfile(serial, profiles, isRoaming);
    }
    ::android::hardware::Return<void> requestShutdown(int32_t serial) override {
        return mNext->requestShutdown(serial);
    }
    ::android::hardware::Return<void> getRadioCapability(int32_t serial) override {
        return mNext->getRadioCapability(serial);
    }
    ::android::hardware::Return<void> setRadioCapability(int32_t serial, const ::android::hardware::radio::V1_0::RadioCapability& rc) override {
        return mNext->setRadioCapability(serial, rc);
    }
    ::android::hardware::Return<void> startLceService(int32_t serial, int32_t reportInterval, bool pullMode) override {
        return mNext->startLceService(serial, reportInterval, pullMode);
    }
    ::android::hardware::Return<void> stopLceService(int32_t serial) override {
        return mNext->stopLceService(serial);
    }
    ::android::hardware::Return<void> pullLceData(int32_t serial) override {
        return mNext->pullLceData(serial);
    }
    ::android::hardware::Return<void> getModemActivityInfo(int32_t serial) override {
        return mNext->getModemActivityInfo(serial);
    }
    ::android::hardware::Return<void> setAllowedCarriers(int32_t serial, bool allAllowed, const ::android::hardware::radio::V1_0::CarrierRestrictions& carriers) override {
        return mNext->setAllowedCarriers(serial, allAllowed, carriers);
    }
    ::android::hardware::Return<void> getAllowedCarriers(int32_t serial) override {
        return mNext->getAllowedCarriers(serial);
    }
    ::android::hardware::Return<void> sendDeviceState(int32_t serial, ::android::hardware::radio::V1_0::DeviceStateType deviceStateType, bool state) override {
        return mNext->sendDeviceState(serial, deviceStateType, state);
    }
    ::android::hardware::Return<void> setIndicationFilter(int32_t serial, ::android::hardware::hidl_bitfield<::android::hardware::radio::V1_0::IndicationFilter> indicationFilter) override {
        return mNext->setIndicationFilter(serial, indicationFilter);
    }
    ::android::hardware::Return<void> setSimCardPower(int32_t serial, bool powerUp) override {
        return mNext->setSimCardPower(serial, powerUp);
    }
    ::android::hardware::Return<void> responseAcknowledgement() override {
        return mNext->responseAcknowledgement();
    }
    ::android::hardware::Return<void> setCarrierInfoForImsiEncryption(int32_t serial, const ::android::hardware::radio::V1_1::ImsiEncryptionInfo& imsiEncryptionInfo) override {
        return mNext->setCarrierInfoForImsiEncryption(serial, imsiEncryptionInfo);
    }
    ::android::hardware::Return<void> setSimCardPower_1_1(int32_t serial, ::android::hardware::radio::V1_1::CardPowerState powerUp) override {
        return mNext->setSimCardPower_1_1(serial, powerUp);
    }
    ::android::hardware::Return<void> startNetworkScan(int32_t serial, const ::android::hardware::radio::V1_1::NetworkScanRequest& request) override {
        return mNext->startNetworkScan(serial, request);
    }
    ::android::hardware::Return<void> stopNetworkScan(int32_t serial) override {
        return mNext->stopNetworkScan(serial);
    }
    ::android::hardware::Return<void> startKeepalive(int32_t serial, const ::android::hardware::radio::V1_1::KeepaliveRequest& keepalive) override {
        return mNext->startKeepalive(serial, keepalive);
    }
    ::android::hardware::Return<void> stopKeepalive(int32_t serial, int32_t sessionHandle) override {
        return mNext->stopKeepalive(serial, sessionHandle);
    }
    ::android::hardware::Return<void> startNetworkScan_1_2(int32_t serial, const ::android::hardware::radio::V1_2::NetworkScanRequest& request) override {
        return mNext->startNetworkScan_1_2(serial, request);
    }
    ::android::hardware::Return<void> setIndicationFilter_1_2(int32_t serial, ::android::hardware::hidl_bitfield<::android::hardware::radio::V1_2::IndicationFilter> indicationFilter) override {
        return mNext->setIndicationFilter_1_2(serial, indicationFilter);
    }
    ::android::hardware::Return<void> setSignalStrengthReportingCriteria(int32_t serial, int32_t hysteresisMs, int32_t hysteresisDb, const ::android::hardware::hidl_vec<int32_t>& thresholdsDbm, ::android::hardware::radio::V1_2::AccessNetwork accessNetwork) override {
        return mNext->setSignalStrengthReportingCriteria(serial, hysteresisMs, hysteresisDb, thresholdsDbm, accessNetwork);
    }
    ::android::hardware::Return<void> setLinkCapacityReportingCriteria(int32_t serial, int32_t hysteresisMs, int32_t hysteresisDlKbps, int32_t hysteresisUlKbps, const ::android::hardware::hidl_vec<int32_t>& thresholdsDownlinkKbps, const ::android::hardware::hidl_vec<int32_t>& thresholdsUplinkKbps, ::android::hardware::radio::V1_2::AccessNetwork accessNetwork) override {
        return mNext->setLinkCapacityReportingCriteria(serial, hysteresisMs, hysteresisDlKbps, hysteresisUlKbps, thresholdsDownlinkKbps, thresholdsUplinkKbps, accessNetwork);
    }
    ::android::hardware::Return<void> setupDataCall_1_2(int32_t serial, ::android::hardware::radio::V1_2::AccessNetwork accessNetwork, const ::android::hardware::radio::V1_0::DataProfileInfo& dataProfileInfo, bool modemCognitive, bool roamingAllowed, bool isRoaming, ::android::hardware::radio::V1_2::DataRequestReason reason, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& addresses, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& dnses) override {
        return mNext->setupDataCall_1_2(serial, accessNetwork, dataProfileInfo, modemCognitive, roamingAllowed, isRoaming, reason, addresses, dnses);
    }
    ::android::hardware::Return<void> deactivateDataCall_1_2(int32_t serial, int32_t cid, ::android::hardware::radio::V1_2::DataRequestReason reason) override {
        return mNext->deactivateDataCall_1_2(serial, cid, reason);
    }
    ::android::hardware::Return<void> setSystemSelectionChannels(int32_t serial, bool specifyChannels, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_1::RadioAccessSpecifier>& specifiers) override {
        return mNext->setSystemSelectionChannels(serial, specifyChannels, specifiers);
    }
    ::android::hardware::Return<void> enableModem(int32_t serial, bool on) override {
        return mNext->enableModem(serial, on);
    }
    ::android::hardware::Return<void> getModemStackStatus(int32_t serial) override {
        return mNext->getModemStackStatus(serial);
    }
    ::android::hardware::Return<void> setupDataCall_1_4(int32_t serial, ::android::hardware::radio::V1_4::AccessNetwork accessNetwork, const ::android::hardware::radio::V1_4::DataProfileInfo& dataProfileInfo, bool roamingAllowed, ::android::hardware::radio::V1_2::DataRequestReason reason, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& addresses, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& dnses) override {
        return mNext->setupDataCall_1_4(serial, accessNetwork, dataProfileInfo, roamingAllowed, reason, addresses, dnses);
    }
    ::android::hardware::Return<void> setInitialAttachApn_1_4(int32_t serial, const ::android::hardware::radio::V1_4::DataProfileInfo& dataProfileInfo) override {
        return mNext->setInitialAttachApn_1_4(serial, dataProfileInfo);
    }
    ::android::hardware::Return<void> setDataProfile_1_4(int32_t serial, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_4::DataProfileInfo>& profiles) override {
        return mNext->setDataProfile_1_4(serial, profiles);
    }
    ::android::hardware::Return<void> emergencyDial(int32_t serial, const ::android::hardware::radio::V1_0::Dial& dialInfo, ::android::hardware::hidl_bitfield<::android::hardware::radio::V1_4::EmergencyServiceCategory> categories, const ::android::hardware::hidl_vec<::android::hardware::hidl_string>& urns, ::android::hardware::radio::V1_4::EmergencyCallRouting routing, bool hasKnownUserIntentEmergency, bool isTesting) override {
        return mNext->emergencyDial(serial, dialInfo, categories, urns, routing, hasKnownUserIntentEmergency, isTesting);
    }
    ::android::hardware::Return<void> startNetworkScan_1_4(int32_t serial, const ::android::hardware::radio::V1_2::NetworkScanRequest& request) override {
        return mNext->startNetworkScan_1_4(serial, request);
    }
    ::android::hardware::Return<void> getPreferredNetworkTypeBitmap(int32_t serial) override {
        return mNext->getPreferredNetworkTypeBitmap(serial);
    }
    ::android::hardware::Return<void> setPreferredNetworkTypeBitmap(int32_t serial, ::android::hardware::hidl_bitfield<::android::hardware::radio::V1_4::RadioAccessFamily> networkTypeBitmap) override {
        return mNext->setPreferredNetworkTypeBitmap(serial, networkTypeBitmap);
    }
    ::android::hardware::Return<void> setAllowedCarriers_1_4(int32_t serial, const ::android::hardware::radio::V1_4::CarrierRestrictionsWithPriority& carriers, ::android::hardware::radio::V1_4::SimLockMultiSimPolicy multiSimPolicy) override {
        return mNext->setAllowedCarriers_1_4(serial, carriers, multiSimPolicy);
    }
    ::android::hardware::Return<void> getAllowedCarriers_1_4(int32_t serial) override {
        return mNext->getAllowedCarriers_1_4(serial);
    }
    ::android::hardware::Return<void> getSignalStrength_1_4(int32_t serial) override {
        return mNext->getSignalStrength_1_4(serial);
    }

  protected:
    const ::android::sp<V1_4::IRadio> mNext;
};

class RadioResponseDelegate : public V1_5::IRadioResponse {
  public:
    explicit RadioResponseDelegate(::android::sp<V1_5::IRadioResponse> next) : mNext(std::move(next)) {}

    ::android::hardware::Return<void> getIccCardStatusResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::CardStatus& cardStatus) override {
        return mNext->getIccCardStatusResponse(info, cardStatus);
    }
    ::android::hardware::Return<void> supplyIccPinForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t remainingRetries) override {
        return mNext->supplyIccPinForAppResponse(info, remainingRetries);
    }
    ::android::hardware::Return<void> supplyIccPukForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t remainingRetries) override {
        return mNext->supplyIccPukForAppResponse(info, remainingRetries);
    }
    ::android::hardware::Return<void> supplyIccPin2ForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t remainingRetries) override {
        return mNext->supplyIccPin2ForAppResponse(info, remainingRetries);
    }
    ::android::hardware::Return<void> supplyIccPuk2ForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t remainingRetries) override {
        return mNext->supplyIccPuk2ForAppResponse(info, remainingRetries);
    }
    ::android::hardware::Return<void> changeIccPinForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t remainingRetries) override {
        return mNext->changeIccPinForAppResponse(info, remainingRetries);
    }
    ::android::hardware::Return<void> changeIccPin2ForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t remainingRetries) override {
        return mNext->changeIccPin2ForAppResponse(info, remainingRetries);
    }
    ::android::hardware::Return<void> supplyNetworkDepersonalizationResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t remainingRetries) override {
        return mNext->supplyNetworkDepersonalizationResponse(info, remainingRetries);
    }
    ::android::hardware::Return<void> getCurrentCallsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::Call>& calls) override {
        return mNext->getCurrentCallsResponse(info, calls);
    }
    ::android::hardware::Return<void> dialResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->dialResponse(info);
    }
    ::android::hardware::Return<void> getIMSIForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& imsi) override {
        return mNext->getIMSIForAppResponse(info, imsi);
    }
    ::android::hardware::Return<void> hangupConnectionResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->hangupConnectionResponse(info);
    }
    ::android::hardware::Return<void> hangupWaitingOrBackgroundResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->hangupWaitingOrBackgroundResponse(info);
    }
    ::android::hardware::Return<void> hangupForegroundResumeBackgroundResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->hangupForegroundResumeBackgroundResponse(info);
    }
    ::android::hardware::Return<void> switchWaitingOrHoldingAndActiveResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->switchWaitingOrHoldingAndActiveResponse(info);
    }
    ::android::hardware::Return<void> conferenceResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->conferenceResponse(info);
    }
    ::android::hardware::Return<void> rejectCallResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->rejectCallResponse(info);
    }
    ::android::hardware::Return<void> getLastCallFailCauseResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::LastCallFailCauseInfo& failCauseinfo) override {
        return mNext->getLastCallFailCauseResponse(info, failCauseinfo);
    }
    ::android::hardware::Return<void> getSignalStrengthResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::SignalStrength& sigStrength) override {
        return mNext->getSignalStrengthResponse(info, sigStrength);
    }
    ::android::hardware::Return<void> getVoiceRegistrationStateResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::VoiceRegStateResult& voiceRegResponse) override {
        return mNext->getVoiceRegistrationStateResponse(info, voiceRegResponse);
    }
    ::android::hardware::Return<void> getDataRegistrationStateResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::DataRegStateResult& dataRegResponse) override {
        return mNext->getDataRegistrationStateResponse(info, dataRegResponse);
    }
    ::android::hardware::Return<void> getOperatorResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& longName, const ::android::hardware::hidl_string& shortName, const ::android::hardware::hidl_string& numeric) override {
        return mNext->getOperatorResponse(info, longName, shortName, numeric);
    }
    ::android::hardware::Return<void> setRadioPowerResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setRadioPowerResponse(info);
    }
    ::android::hardware::Return<void> sendDtmfResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->sendDtmfResponse(info);
    }
    ::android::hardware::Return<void> sendSmsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::SendSmsResult& sms) override {
        return mNext->sendSmsResponse(info, sms);
    }
    ::android::hardware::Return<void> sendSMSExpectMoreResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::SendSmsResult& sms) override {
        return mNext->sendSMSExpectMoreResponse(info, sms);
    }
    ::android::hardware::Return<void> setupDataCallResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::SetupDataCallResult& dcResponse) override {
        return mNext->setupDataCallResponse(info, dcResponse);
    }
    ::android::hardware::Return<void> iccIOForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::IccIoResult& iccIo) override {
        return mNext->iccIOForAppResponse(info, iccIo);
    }
    ::android::hardware::Return<void> sendUssdResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->sendUssdResponse(info);
    }
    ::android::hardware::Return<void> cancelPendingUssdResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->cancelPendingUssdResponse(info);
    }
    ::android::hardware::Return<void> getClirResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t n, int32_t m) override {
        return mNext->getClirResponse(info, n, m);
    }
    ::android::hardware::Return<void> setClirResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setClirResponse(info);
    }
    ::android::hardware::Return<void> getCallForwardStatusResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::CallForwardInfo>& callForwardInfos) override {
        return mNext->getCallForwardStatusResponse(info, callForwardInfos);
    }
    ::android::hardware::Return<void> setCallForwardResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCallForwardResponse(info);
    }
    ::android::hardware::Return<void> getCallWaitingResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool enable, int32_t serviceClass) override {
        return mNext->getCallWaitingResponse(info, enable, serviceClass);
    }
    ::android::hardware::Return<void> setCallWaitingResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCallWaitingResponse(info);
    }
    ::android::hardware::Return<void> acknowledgeLastIncomingGsmSmsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->acknowledgeLastIncomingGsmSmsResponse(info);
    }
    ::android::hardware::Return<void> acceptCallResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->acceptCallResponse(info);
    }
    ::android::hardware::Return<void> deactivateDataCallResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->deactivateDataCallResponse(info);
    }
    ::android::hardware::Return<void> getFacilityLockForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t response) override {
        return mNext->getFacilityLockForAppResponse(info, response);
    }
    ::android::hardware::Return<void> setFacilityLockForAppResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t retry) override {
        return mNext->setFacilityLockForAppResponse(info, retry);
    }
    ::android::hardware::Return<void> setBarringPasswordResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setBarringPasswordResponse(info);
    }
    ::android::hardware::Return<void> getNetworkSelectionModeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool manual) override {
        return mNext->getNetworkSelectionModeResponse(info, manual);
    }
    ::android::hardware::Return<void> setNetworkSelectionModeAutomaticResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setNetworkSelectionModeAutomaticResponse(info);
    }
    ::android::hardware::Return<void> setNetworkSelectionModeManualResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setNetworkSelectionModeManualResponse(info);
    }
    ::android::hardware::Return<void> getAvailableNetworksResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::OperatorInfo>& networkInfos) override {
        return mNext->getAvailableNetworksResponse(info, networkInfos);
    }
    ::android::hardware::Return<void> startDtmfResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->startDtmfResponse(info);
    }
    ::android::hardware::Return<void> stopDtmfResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->stopDtmfResponse(info);
    }
    ::android::hardware::Return<void> getBasebandVersionResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& version) override {
        return mNext->getBasebandVersionResponse(info, version);
    }
    ::android::hardware::Return<void> separateConnectionResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->separateConnectionResponse(info);
    }
    ::android::hardware::Return<void> setMuteResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setMuteResponse(info);
    }
    ::android::hardware::Return<void> getMuteResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool enable) override {
        return mNext->getMuteResponse(info, enable);
    }
    ::android::hardware::Return<void> getClipResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::radio::V1_0::ClipStatus status) override {
        return mNext->getClipResponse(info, status);
    }
    ::android::hardware::Return<void> getDataCallListResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::SetupDataCallResult>& dcResponse) override {
        return mNext->getDataCallListResponse(info, dcResponse);
    }
    ::android::hardware::Return<void> setSuppServiceNotificationsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSuppServiceNotificationsResponse(info);
    }
    ::android::hardware::Return<void> writeSmsToSimResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t index) override {
        return mNext->writeSmsToSimResponse(info, index);
    }
    ::android::hardware::Return<void> deleteSmsOnSimResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->deleteSmsOnSimResponse(info);
    }
    ::android::hardware::Return<void> setBandModeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setBandModeResponse(info);
    }
    ::android::hardware::Return<void> getAvailableBandModesResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::RadioBandMode>& bandModes) override {
        return mNext->getAvailableBandModesResponse(info, bandModes);
    }
    ::android::hardware::Return<void> sendEnvelopeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& commandResponse) override {
        return mNext->sendEnvelopeResponse(info, commandResponse);
    }
    ::android::hardware::Return<void> sendTerminalResponseToSimResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->sendTerminalResponseToSimResponse(info);
    }
    ::android::hardware::Return<void> handleStkCallSetupRequestFromSimResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->handleStkCallSetupRequestFromSimResponse(info);
    }
    ::android::hardware::Return<void> explicitCallTransferResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->explicitCallTransferResponse(info);
    }
    ::android::hardware::Return<void> setPreferredNetworkTypeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setPreferredNetworkTypeResponse(info);
    }
    ::android::hardware::Return<void> getPreferredNetworkTypeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::radio::V1_0::PreferredNetworkType nwType) override {
        return mNext->getPreferredNetworkTypeResponse(info, nwType);
    }
    ::android::hardware::Return<void> getNeighboringCidsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::NeighboringCell>& cells) override {
        return mNext->getNeighboringCidsResponse(info, cells);
    }
    ::android::hardware::Return<void> setLocationUpdatesResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setLocationUpdatesResponse(info);
    }
    ::android::hardware::Return<void> setCdmaSubscriptionSourceResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCdmaSubscriptionSourceResponse(info);
    }
    ::android::hardware::Return<void> setCdmaRoamingPreferenceResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCdmaRoamingPreferenceResponse(info);
    }
    ::android::hardware::Return<void> getCdmaRoamingPreferenceResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::radio::V1_0::CdmaRoamingType type) override {
        return mNext->getCdmaRoamingPreferenceResponse(info, type);
    }
    ::android::hardware::Return<void> setTTYModeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setTTYModeResponse(info);
    }
    ::android::hardware::Return<void> getTTYModeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::radio::V1_0::TtyMode mode) override {
        return mNext->getTTYModeResponse(info, mode);
    }
    ::android::hardware::Return<void> setPreferredVoicePrivacyResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setPreferredVoicePrivacyResponse(info);
    }
    ::android::hardware::Return<void> getPreferredVoicePrivacyResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool enable) override {
        return mNext->getPreferredVoicePrivacyResponse(info, enable);
    }
    ::android::hardware::Return<void> sendCDMAFeatureCodeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->sendCDMAFeatureCodeResponse(info);
    }
    ::android::hardware::Return<void> sendBurstDtmfResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->sendBurstDtmfResponse(info);
    }
    ::android::hardware::Return<void> sendCdmaSmsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::SendSmsResult& sms) override {
        return mNext->sendCdmaSmsResponse(info, sms);
    }
    ::android::hardware::Return<void> acknowledgeLastIncomingCdmaSmsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->acknowledgeLastIncomingCdmaSmsResponse(info);
    }
    ::android::hardware::Return<void> getGsmBroadcastConfigResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::GsmBroadcastSmsConfigInfo>& configs) override {
        return mNext->getGsmBroadcastConfigResponse(info, configs);
    }
    ::android::hardware::Return<void> setGsmBroadcastConfigResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setGsmBroadcastConfigResponse(info);
    }
    ::android::hardware::Return<void> setGsmBroadcastActivationResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setGsmBroadcastActivationResponse(info);
    }
    ::android::hardware::Return<void> getCdmaBroadcastConfigResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::CdmaBroadcastSmsConfigInfo>& configs) override {
        return mNext->getCdmaBroadcastConfigResponse(info, configs);
    }
    ::android::hardware::Return<void> setCdmaBroadcastConfigResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCdmaBroadcastConfigResponse(info);
    }
    ::android::hardware::Return<void> setCdmaBroadcastActivationResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCdmaBroadcastActivationResponse(info);
    }
    ::android::hardware::Return<void> getCDMASubscriptionResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& mdn, const ::android::hardware::hidl_string& hSid, const ::android::hardware::hidl_string& hNid, const ::android::hardware::hidl_string& min, const ::android::hardware::hidl_string& prl) override {
        return mNext->getCDMASubscriptionResponse(info, mdn, hSid, hNid, min, prl);
    }
    ::android::hardware::Return<void> writeSmsToRuimResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, uint32_t index) override {
        return mNext->writeSmsToRuimResponse(info, index);
    }
    ::android::hardware::Return<void> deleteSmsOnRuimResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->deleteSmsOnRuimResponse(info);
    }
    ::android::hardware::Return<void> getDeviceIdentityResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& imei, const ::android::hardware::hidl_string& imeisv, const ::android::hardware::hidl_string& esn, const ::android::hardware::hidl_string& meid) override {
        return mNext->getDeviceIdentityResponse(info, imei, imeisv, esn, meid);
    }
    ::android::hardware::Return<void> exitEmergencyCallbackModeResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->exitEmergencyCallbackModeResponse(info);
    }
    ::android::hardware::Return<void> getSmscAddressResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& smsc) override {
        return mNext->getSmscAddressResponse(info, smsc);
    }
    ::android::hardware::Return<void> setSmscAddressResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSmscAddressResponse(info);
    }
    ::android::hardware::Return<void> reportSmsMemoryStatusResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->reportSmsMemoryStatusResponse(info);
    }
    ::android::hardware::Return<void> reportStkServiceIsRunningResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->reportStkServiceIsRunningResponse(info);
    }
    ::android::hardware::Return<void> getCdmaSubscriptionSourceResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::radio::V1_0::CdmaSubscriptionSource source) override {
        return mNext->getCdmaSubscriptionSourceResponse(info, source);
    }
    ::android::hardware::Return<void> requestIsimAuthenticationResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& response) override {
        return mNext->requestIsimAuthenticationResponse(info, response);
    }
    ::android::hardware::Return<void> acknowledgeIncomingGsmSmsWithPduResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->acknowledgeIncomingGsmSmsWithPduResponse(info);
    }
    ::android::hardware::Return<void> sendEnvelopeWithStatusResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::IccIoResult& iccIo) override {
        return mNext->sendEnvelopeWithStatusResponse(info, iccIo);
    }
    ::android::hardware::Return<void> getVoiceRadioTechnologyResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::radio::V1_0::RadioTechnology rat) override {
        return mNext->getVoiceRadioTechnologyResponse(info, rat);
    }
    ::android::hardware::Return<void> getCellInfoListResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::CellInfo>& cellInfo) override {
        return mNext->getCellInfoListResponse(info, cellInfo);
    }
    ::android::hardware::Return<void> setCellInfoListRateResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCellInfoListRateResponse(info);
    }
    ::android::hardware::Return<void> setInitialAttachApnResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setInitialAttachApnResponse(info);
    }
    ::android::hardware::Return<void> getImsRegistrationStateResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool isRegistered, ::android::hardware::radio::V1_0::RadioTechnologyFamily ratFamily) override {
        return mNext->getImsRegistrationStateResponse(info, isRegistered, ratFamily);
    }
    ::android::hardware::Return<void> sendImsSmsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::SendSmsResult& sms) override {
        return mNext->sendImsSmsResponse(info, sms);
    }
    ::android::hardware::Return<void> iccTransmitApduBasicChannelResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::IccIoResult& result) override {
        return mNext->iccTransmitApduBasicChannelResponse(info, result);
    }
    ::android::hardware::Return<void> iccOpenLogicalChannelResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t channelId, const ::android::hardware::hidl_vec<int8_t>& selectResponse) override {
        return mNext->iccOpenLogicalChannelResponse(info, channelId, selectResponse);
    }
    ::android::hardware::Return<void> iccCloseLogicalChannelResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->iccCloseLogicalChannelResponse(info);
    }
    ::android::hardware::Return<void> iccTransmitApduLogicalChannelResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::IccIoResult& result) override {
        return mNext->iccTransmitApduLogicalChannelResponse(info, result);
    }
    ::android::hardware::Return<void> nvReadItemResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_string& result) override {
        return mNext->nvReadItemResponse(info, result);
    }
    ::android::hardware::Return<void> nvWriteItemResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->nvWriteItemResponse(info);
    }
    ::android::hardware::Return<void> nvWriteCdmaPrlResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->nvWriteCdmaPrlResponse(info);
    }
    ::android::hardware::Return<void> nvResetConfigResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->nvResetConfigResponse(info);
    }
    ::android::hardware::Return<void> setUiccSubscriptionResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setUiccSubscriptionResponse(info);
    }
    ::android::hardware::Return<void> setDataAllowedResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setDataAllowedResponse(info);
    }
    ::android::hardware::Return<void> getHardwareConfigResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::HardwareConfig>& config) override {
        return mNext->getHardwareConfigResponse(info, config);
    }
    ::android::hardware::Return<void> requestIccSimAuthenticationResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::IccIoResult& result) override {
        return mNext->requestIccSimAuthenticationResponse(info, result);
    }
    ::android::hardware::Return<void> setDataProfileResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setDataProfileResponse(info);
    }
    ::android::hardware::Return<void> requestShutdownResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->requestShutdownResponse(info);
    }
    ::android::hardware::Return<void> getRadioCapabilityResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::RadioCapability& rc) override {
        return mNext->getRadioCapabilityResponse(info, rc);
    }
    ::android::hardware::Return<void> setRadioCapabilityResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::RadioCapability& rc) override {
        return mNext->setRadioCapabilityResponse(info, rc);
    }
    ::android::hardware::Return<void> startLceServiceResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::LceStatusInfo& statusInfo) override {
        return mNext->startLceServiceResponse(info, statusInfo);
    }
    ::android::hardware::Return<void> stopLceServiceResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::LceStatusInfo& statusInfo) override {
        return mNext->stopLceServiceResponse(info, statusInfo);
    }
    ::android::hardware::Return<void> pullLceDataResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::LceDataInfo& lceInfo) override {
        return mNext->pullLceDataResponse(info, lceInfo);
    }
    ::android::hardware::Return<void> getModemActivityInfoResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::ActivityStatsInfo& activityInfo) override {
        return mNext->getModemActivityInfoResponse(info, activityInfo);
    }
    ::android::hardware::Return<void> setAllowedCarriersResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, int32_t numAllowed) override {
        return mNext->setAllowedCarriersResponse(info, numAllowed);
    }
    ::android::hardware::Return<void> getAllowedCarriersResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool allAllowed, const ::android::hardware::radio::V1_0::CarrierRestrictions& carriers) override {
        return mNext->getAllowedCarriersResponse(info, allAllowed, carriers);
    }
    ::android::hardware::Return<void> sendDeviceStateResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->sendDeviceStateResponse(info);
    }
    ::android::hardware::Return<void> setIndicationFilterResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setIndicationFilterResponse(info);
    }
    ::android::hardware::Return<void> setSimCardPowerResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSimCardPowerResponse(info);
    }
    ::android::hardware::Return<void> acknowledgeRequest(int32_t serial) override {
        return mNext->acknowledgeRequest(serial);
    }
    ::android::hardware::Return<void> setCarrierInfoForImsiEncryptionResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setCarrierInfoForImsiEncryptionResponse(info);
    }
    ::android::hardware::Return<void> setSimCardPowerResponse_1_1(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSimCardPowerResponse_1_1(info);
    }
    ::android::hardware::Return<void> startNetworkScanResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->startNetworkScanResponse(info);
    }
    ::android::hardware::Return<void> stopNetworkScanResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->stopNetworkScanResponse(info);
    }
    ::android::hardware::Return<void> startKeepaliveResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_1::KeepaliveStatus& status) override {
        return mNext->startKeepaliveResponse(info, status);
    }
    ::android::hardware::Return<void> stopKeepaliveResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->stopKeepaliveResponse(info);
    }
    ::android::hardware::Return<void> getCellInfoListResponse_1_2(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_2::CellInfo>& cellInfo) override {
        return mNext->getCellInfoListResponse_1_2(info, cellInfo);
    }
    ::android::hardware::Return<void> getIccCardStatusResponse_1_2(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_2::CardStatus& cardStatus) override {
        return mNext->getIccCardStatusResponse_1_2(info, cardStatus);
    }
    ::android::hardware::Return<void> setSignalStrengthReportingCriteriaResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSignalStrengthReportingCriteriaResponse(info);
    }
    ::android::hardware::Return<void> setLinkCapacityReportingCriteriaResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setLinkCapacityReportingCriteriaResponse(info);
    }
    ::android::hardware::Return<void> getCurrentCallsResponse_1_2(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_2::Call>& calls) override {
        return mNext->getCurrentCallsResponse_1_2(info, calls);
    }
    ::android::hardware::Return<void> getSignalStrengthResponse_1_2(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_2::SignalStrength& signalStrength) override {
        return mNext->getSignalStrengthResponse_1_2(info, signalStrength);
    }
    ::android::hardware::Return<void> getVoiceRegistrationStateResponse_1_2(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_2::VoiceRegStateResult& voiceRegResponse) override {
        return mNext->getVoiceRegistrationStateResponse_1_2(info, voiceRegResponse);
    }
    ::android::hardware::Return<void> getDataRegistrationStateResponse_1_2(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_2::DataRegStateResult& dataRegResponse) override {
        return mNext->getDataRegistrationStateResponse_1_2(info, dataRegResponse);
    }
    ::android::hardware::Return<void> setSystemSelectionChannelsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSystemSelectionChannelsResponse(info);
    }
    ::android::hardware::Return<void> enableModemResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->enableModemResponse(info);
    }
    ::android::hardware::Return<void> getModemStackStatusResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool isEnabled) override {
        return mNext->getModemStackStatusResponse(info, isEnabled);
    }
    ::android::hardware::Return<void> emergencyDialResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->emergencyDialResponse(info);
    }
    ::android::hardware::Return<void> startNetworkScanResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->startNetworkScanResponse_1_4(info);
    }
    ::android::hardware::Return<void> getCellInfoListResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_4::CellInfo>& cellInfo) override {
        return mNext->getCellInfoListResponse_1_4(info, cellInfo);
    }
    ::android::hardware::Return<void> getDataRegistrationStateResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_4::DataRegStateResult& dataRegResponse) override {
        return mNext->getDataRegistrationStateResponse_1_4(info, dataRegResponse);
    }
    ::android::hardware::Return<void> getIccCardStatusResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_4::CardStatus& cardStatus) override {
        return mNext->getIccCardStatusResponse_1_4(info, cardStatus);
    }
    ::android::hardware::Return<void> getPreferredNetworkTypeBitmapResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::hidl_bitfield<::android::hardware::radio::V1_4::RadioAccessFamily> networkTypeBitmap) override {
        return mNext->getPreferredNetworkTypeBitmapResponse(info, networkTypeBitmap);
    }
    ::android::hardware::Return<void> setPreferredNetworkTypeBitmapResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setPreferredNetworkTypeBitmapResponse(info);
    }
    ::android::hardware::Return<void> getDataCallListResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_4::SetupDataCallResult>& dcResponse) override {
        return mNext->getDataCallListResponse_1_4(info, dcResponse);
    }
    ::android::hardware::Return<void> setupDataCallResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_4::SetupDataCallResult& dcResponse) override {
        return mNext->setupDataCallResponse_1_4(info, dcResponse);
    }
    ::android::hardware::Return<void> setAllowedCarriersResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setAllowedCarriersResponse_1_4(info);
    }
    ::android::hardware::Return<void> getAllowedCarriersResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_4::CarrierRestrictionsWithPriority& carriers, ::android::hardware::radio::V1_4::SimLockMultiSimPolicy multiSimPolicy) override {
        return mNext->getAllowedCarriersResponse_1_4(info, carriers, multiSimPolicy);
    }
    ::android::hardware::Return<void> getSignalStrengthResponse_1_4(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_4::SignalStrength& signalStrength) override {
        return mNext->getSignalStrengthResponse_1_4(info, signalStrength);
    }
    ::android::hardware::Return<void> setSignalStrengthReportingCriteriaResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSignalStrengthReportingCriteriaResponse_1_5(info);
    }
    ::android::hardware::Return<void> setLinkCapacityReportingCriteriaResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setLinkCapacityReportingCriteriaResponse_1_5(info);
    }
    ::android::hardware::Return<void> enableUiccApplicationsResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->enableUiccApplicationsResponse(info);
    }
    ::android::hardware::Return<void> areUiccApplicationsEnabledResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, bool enabled) override {
        return mNext->areUiccApplicationsEnabledResponse(info, enabled);
    }
    ::android::hardware::Return<void> setSystemSelectionChannelsResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setSystemSelectionChannelsResponse_1_5(info);
    }
    ::android::hardware::Return<void> startNetworkScanResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->startNetworkScanResponse_1_5(info);
    }
    ::android::hardware::Return<void> setupDataCallResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_5::SetupDataCallResult& dcResponse) override {
        return mNext->setupDataCallResponse_1_5(info, dcResponse);
    }
    ::android::hardware::Return<void> getDataCallListResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_5::SetupDataCallResult>& dcResponse) override {
        return mNext->getDataCallListResponse_1_5(info, dcResponse);
    }
    ::android::hardware::Return<void> setInitialAttachApnResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setInitialAttachApnResponse_1_5(info);
    }
    ::android::hardware::Return<void> setDataProfileResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setDataProfileResponse_1_5(info);
    }
    ::android::hardware::Return<void> setRadioPowerResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setRadioPowerResponse_1_5(info);
    }
    ::android::hardware::Return<void> setIndicationFilterResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setIndicationFilterResponse_1_5(info);
    }
    ::android::hardware::Return<void> getBarringInfoResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_5::CellIdentity& cellIdentity, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_5::BarringInfo>& barringInfos) override {
        return mNext->getBarringInfoResponse(info, cellIdentity, barringInfos);
    }
    ::android::hardware::Return<void> getVoiceRegistrationStateResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_5::RegStateResult& voiceRegResponse) override {
        return mNext->getVoiceRegistrationStateResponse_1_5(info, voiceRegResponse);
    }
    ::android::hardware::Return<void> getDataRegistrationStateResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_5::RegStateResult& dataRegResponse) override {
        return mNext->getDataRegistrationStateResponse_1_5(info, dataRegResponse);
    }
    ::android::hardware::Return<void> getCellInfoListResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_5::CellInfo>& cellInfo) override {
        return mNext->getCellInfoListResponse_1_5(info, cellInfo);
    }
    ::android::hardware::Return<void> setNetworkSelectionModeManualResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info) override {
        return mNext->setNetworkSelectionModeManualResponse_1_5(info);
    }
    ::android::hardware::Return<void> sendCdmaSmsExpectMoreResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_0::SendSmsResult& sms) override {
        return mNext->sendCdmaSmsExpectMoreResponse(info, sms);
    }
    ::android::hardware::Return<void> supplySimDepersonalizationResponse(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, ::android::hardware::radio::V1_5::PersoSubstate persoType, int32_t remainingRetries) override {
        return mNext->supplySimDepersonalizationResponse(info, persoType, remainingRetries);
    }
    ::android::hardware::Return<void> getIccCardStatusResponse_1_5(const ::android::hardware::radio::V1_0::RadioResponseInfo& info, const ::android::hardware::radio::V1_5::CardStatus& cardStatus) override {
        return mNext->getIccCardStatusResponse_1_5(info, cardStatus);
    }

  protected:
    const ::android::sp<V1_5::IRadioResponse> mNext;
};

class RadioIndicationDelegate : public V1_5::IRadioIndication {
  public:
    explicit RadioIndicationDelegate(::android::sp<V1_5::IRadioIndication> next) : mNext(std::move(next)) {}

    ::android::hardware::Return<void> radioStateChanged(::android::hardware::radio::V1_0::RadioIndicationType type, ::android::hardware::radio::V1_0::RadioState radioState) override {
        return mNext->radioStateChanged(type, radioState);
    }
    ::android::hardware::Return<void> callStateChanged(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->callStateChanged(type);
    }
    ::android::hardware::Return<void> networkStateChanged(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->networkStateChanged(type);
    }
    ::android::hardware::Return<void> newSms(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<uint8_t>& pdu) override {
        return mNext->newSms(type, pdu);
    }
    ::android::hardware::Return<void> newSmsStatusReport(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<uint8_t>& pdu) override {
        return mNext->newSmsStatusReport(type, pdu);
    }
    ::android::hardware::Return<void> newSmsOnSim(::android::hardware::radio::V1_0::RadioIndicationType type, int32_t recordNumber) override {
        return mNext->newSmsOnSim(type, recordNumber);
    }
    ::android::hardware::Return<void> onUssd(::android::hardware::radio::V1_0::RadioIndicationType type, ::android::hardware::radio::V1_0::UssdModeType modeType, const ::android::hardware::hidl_string& msg) override {
        return mNext->onUssd(type, modeType, msg);
    }
    ::android::hardware::Return<void> nitzTimeReceived(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_string& nitzTime, uint64_t receivedTime) override {
        return mNext->nitzTimeReceived(type, nitzTime, receivedTime);
    }
    ::android::hardware::Return<void> currentSignalStrength(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::SignalStrength& signalStrength) override {
        return mNext->currentSignalStrength(type, signalStrength);
    }
    ::android::hardware::Return<void> dataCallListChanged(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::SetupDataCallResult>& dcList) override {
        return mNext->dataCallListChanged(type, dcList);
    }
    ::android::hardware::Return<void> suppSvcNotify(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::SuppSvcNotification& suppSvc) override {
        return mNext->suppSvcNotify(type, suppSvc);
    }
    ::android::hardware::Return<void> stkSessionEnd(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->stkSessionEnd(type);
    }
    ::android::hardware::Return<void> stkProactiveCommand(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_string& cmd) override {
        return mNext->stkProactiveCommand(type, cmd);
    }
    ::android::hardware::Return<void> stkEventNotify(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_string& cmd) override {
        return mNext->stkEventNotify(type, cmd);
    }
    ::android::hardware::Return<void> stkCallSetup(::android::hardware::radio::V1_0::RadioIndicationType type, int64_t timeout) override {
        return mNext->stkCallSetup(type, timeout);
    }
    ::android::hardware::Return<void> simSmsStorageFull(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->simSmsStorageFull(type);
    }
    ::android::hardware::Return<void> simRefresh(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::SimRefreshResult& refreshResult) override {
        return mNext->simRefresh(type, refreshResult);
    }
    ::android::hardware::Return<void> callRing(::android::hardware::radio::V1_0::RadioIndicationType type, bool isGsm, const ::android::hardware::radio::V1_0::CdmaSignalInfoRecord& record) override {
        return mNext->callRing(type, isGsm, record);
    }
    ::android::hardware::Return<void> simStatusChanged(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->simStatusChanged(type);
    }
    ::android::hardware::Return<void> cdmaNewSms(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::CdmaSmsMessage& msg) override {
        return mNext->cdmaNewSms(type, msg);
    }
    ::android::hardware::Return<void> newBroadcastSms(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<uint8_t>& data) override {
        return mNext->newBroadcastSms(type, data);
    }
    ::android::hardware::Return<void> cdmaRuimSmsStorageFull(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->cdmaRuimSmsStorageFull(type);
    }
    ::android::hardware::Return<void> restrictedStateChanged(::android::hardware::radio::V1_0::RadioIndicationType type, ::android::hardware::radio::V1_0::PhoneRestrictedState state) override {
        return mNext->restrictedStateChanged(type, state);
    }
    ::android::hardware::Return<void> enterEmergencyCallbackMode(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->enterEmergencyCallbackMode(type);
    }
    ::android::hardware::Return<void> cdmaCallWaiting(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::CdmaCallWaiting& callWaitingRecord) override {
        return mNext->cdmaCallWaiting(type, callWaitingRecord);
    }
    ::android::hardware::Return<void> cdmaOtaProvisionStatus(::android::hardware::radio::V1_0::RadioIndicationType type, ::android::hardware::radio::V1_0::CdmaOtaProvisionStatus status) override {
        return mNext->cdmaOtaProvisionStatus(type, status);
    }
    ::android::hardware::Return<void> cdmaInfoRec(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::CdmaInformationRecords& records) override {
        return mNext->cdmaInfoRec(type, records);
    }
    ::android::hardware::Return<void> indicateRingbackTone(::android::hardware::radio::V1_0::RadioIndicationType type, bool start) override {
        return mNext->indicateRingbackTone(type, start);
    }
    ::android::hardware::Return<void> resendIncallMute(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->resendIncallMute(type);
    }
    ::android::hardware::Return<void> cdmaSubscriptionSourceChanged(::android::hardware::radio::V1_0::RadioIndicationType type, ::android::hardware::radio::V1_0::CdmaSubscriptionSource cdmaSource) override {
        return mNext->cdmaSubscriptionSourceChanged(type, cdmaSource);
    }
    ::android::hardware::Return<void> cdmaPrlChanged(::android::hardware::radio::V1_0::RadioIndicationType type, int32_t version) override {
        return mNext->cdmaPrlChanged(type, version);
    }
    ::android::hardware::Return<void> exitEmergencyCallbackMode(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->exitEmergencyCallbackMode(type);
    }
    ::android::hardware::Return<void> rilConnected(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->rilConnected(type);
    }
    ::android::hardware::Return<void> voiceRadioTechChanged(::android::hardware::radio::V1_0::RadioIndicationType type, ::android::hardware::radio::V1_0::RadioTechnology rat) override {
        return mNext->voiceRadioTechChanged(type, rat);
    }
    ::android::hardware::Return<void> cellInfoList(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::CellInfo>& records) override {
        return mNext->cellInfoList(type, records);
    }
    ::android::hardware::Return<void> imsNetworkStateChanged(::android::hardware::radio::V1_0::RadioIndicationType type) override {
        return mNext->imsNetworkStateChanged(type);
    }
    ::android::hardware::Return<void> subscriptionStatusChanged(::android::hardware::radio::V1_0::RadioIndicationType type, bool activate) override {
        return mNext->subscriptionStatusChanged(type, activate);
    }
    ::android::hardware::Return<void> srvccStateNotify(::android::hardware::radio::V1_0::RadioIndicationType type, ::android::hardware::radio::V1_0::SrvccState state) override {
        return mNext->srvccStateNotify(type, state);
    }
    ::android::hardware::Return<void> hardwareConfigChanged(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_0::HardwareConfig>& configs) override {
        return mNext->hardwareConfigChanged(type, configs);
    }
    ::android::hardware::Return<void> radioCapabilityIndication(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::RadioCapability& rc) override {
        return mNext->radioCapabilityIndication(type, rc);
    }
    ::android::hardware::Return<void> onSupplementaryServiceIndication(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::StkCcUnsolSsResult& ss) override {
        return mNext->onSupplementaryServiceIndication(type, ss);
    }
    ::android::hardware::Return<void> stkCallControlAlphaNotify(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_string& alpha) override {
        return mNext->stkCallControlAlphaNotify(type, alpha);
    }
    ::android::hardware::Return<void> lceData(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::LceDataInfo& lce) override {
        return mNext->lceData(type, lce);
    }
    ::android::hardware::Return<void> pcoData(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_0::PcoDataInfo& pco) override {
        return mNext->pcoData(type, pco);
    }
    ::android::hardware::Return<void> modemReset(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_string& reason) override {
        return mNext->modemReset(type, reason);
    }
    ::android::hardware::Return<void> carrierInfoForImsiEncryption(::android::hardware::radio::V1_0::RadioIndicationType info) override {
        return mNext->carrierInfoForImsiEncryption(info);
    }
    ::android::hardware::Return<void> networkScanResult(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_1::NetworkScanResult& result) override {
        return mNext->networkScanResult(type, result);
    }
    ::android::hardware::Return<void> keepaliveStatus(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_1::KeepaliveStatus& status) override {
        return mNext->keepaliveStatus(type, status);
    }
    ::android::hardware::Return<void> networkScanResult_1_2(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_2::NetworkScanResult& result) override {
        return mNext->networkScanResult_1_2(type, result);
    }
    ::android::hardware::Return<void> cellInfoList_1_2(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_2::CellInfo>& records) override {
        return mNext->cellInfoList_1_2(type, records);
    }
    ::android::hardware::Return<void> currentLinkCapacityEstimate(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_2::LinkCapacityEstimate& lce) override {
        return mNext->currentLinkCapacityEstimate(type, lce);
    }
    ::android::hardware::Return<void> currentPhysicalChannelConfigs(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_2::PhysicalChannelConfig>& configs) override {
        return mNext->currentPhysicalChannelConfigs(type, configs);
    }
    ::android::hardware::Return<void> currentSignalStrength_1_2(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_2::SignalStrength& signalStrength) override {
        return mNext->currentSignalStrength_1_2(type, signalStrength);
    }
    ::android::hardware::Return<void> currentEmergencyNumberList(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_4::EmergencyNumber>& emergencyNumberList) override {
        return mNext->currentEmergencyNumberList(type, emergencyNumberList);
    }
    ::android::hardware::Return<void> cellInfoList_1_4(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_4::CellInfo>& records) override {
        return mNext->cellInfoList_1_4(type, records);
    }
    ::android::hardware::Return<void> networkScanResult_1_4(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_4::NetworkScanResult& result) override {
        return mNext->networkScanResult_1_4(type, result);
    }
    ::android::hardware::Return<void> currentPhysicalChannelConfigs_1_4(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_4::PhysicalChannelConfig>& configs) override {
        return mNext->currentPhysicalChannelConfigs_1_4(type, configs);
    }
    ::android::hardware::Return<void> dataCallListChanged_1_4(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_4::SetupDataCallResult>& dcList) override {
        return mNext->dataCallListChanged_1_4(type, dcList);
    }
    ::android::hardware::Return<void> currentSignalStrength_1_4(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_4::SignalStrength& signalStrength) override {
        return mNext->currentSignalStrength_1_4(type, signalStrength);
    }
    ::android::hardware::Return<void> uiccApplicationsEnablementChanged(::android::hardware::radio::V1_0::RadioIndicationType type, bool enabled) override {
        return mNext->uiccApplicationsEnablementChanged(type, enabled);
    }
    ::android::hardware::Return<void> registrationFailed(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_5::CellIdentity& cellIdentity, const ::android::hardware::hidl_string& chosenPlmn, ::android::hardware::hidl_bitfield<::android::hardware::radio::V1_5::Domain> domain, int32_t causeCode, int32_t additionalCauseCode) override {
        return mNext->registrationFailed(type, cellIdentity, chosenPlmn, domain, causeCode, additionalCauseCode);
    }
    ::android::hardware::Return<void> barringInfoChanged(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_5::CellIdentity& cellIdentity, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_5::BarringInfo>& barringInfos) override {
        return mNext->barringInfoChanged(type, cellIdentity, barringInfos);
    }
    ::android::hardware::Return<void> cellInfoList_1_5(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_5::CellInfo>& records) override {
        return mNext->cellInfoList_1_5(type, records);
    }
    ::android::hardware::Return<void> networkScanResult_1_5(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::radio::V1_5::NetworkScanResult& result) override {
        return mNext->networkScanResult_1_5(type, result);
    }
    ::android::hardware::Return<void> dataCallListChanged_1_5(::android::hardware::radio::V1_0::RadioIndicationType type, const ::android::hardware::hidl_vec<::android::hardware::radio::V1_5::SetupDataCallResult>& dcList) override {
        return mNext->dataCallListChanged_1_5(type, dcList);
    }

  protected:
    const ::android::sp<V1_5::IRadioIndication> mNext;
};

}  // namespace android::hardware::radio::a01q
