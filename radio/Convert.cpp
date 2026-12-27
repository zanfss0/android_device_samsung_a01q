/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include "Convert.h"

#include <utils/SystemClock.h>

#include <cstdint>

namespace android::hardware::radio::a01q {

namespace {

// LinkAddress.LIFETIME_UNKNOWN no framework. Zero marcaria o endereco IP como ja vencido.
constexpr uint64_t kLifetimeUnknown = UINT64_MAX;

V1_5::CellIdentityGsm wrap(const V1_2::CellIdentityGsm& in) {
    V1_5::CellIdentityGsm out{};
    out.base = in;
    return out;
}

V1_5::CellIdentityWcdma wrap(const V1_2::CellIdentityWcdma& in) {
    V1_5::CellIdentityWcdma out{};
    out.base = in;
    return out;
}

V1_5::CellIdentityTdscdma wrap(const V1_2::CellIdentityTdscdma& in) {
    V1_5::CellIdentityTdscdma out{};
    out.base = in;
    return out;
}

V1_5::CellIdentityLte wrap(const V1_2::CellIdentityLte& in) {
    V1_5::CellIdentityLte out{};
    out.base = in;
    return out;
}

V1_5::CellIdentityNr wrap(const V1_4::CellIdentityNr& in) {
    V1_5::CellIdentityNr out{};
    out.base = in;
    return out;
}

}  // namespace

V1_4::DataProfileInfo to14(const V1_5::DataProfileInfo& in) {
    V1_4::DataProfileInfo out{};
    out.profileId = in.profileId;
    out.apn = in.apn;
    out.protocol = in.protocol;
    out.roamingProtocol = in.roamingProtocol;
    out.authType = in.authType;
    out.user = in.user;
    out.password = in.password;
    out.type = in.type;
    out.maxConnsTime = in.maxConnsTime;
    out.maxConns = in.maxConns;
    out.waitTime = in.waitTime;
    out.enabled = in.enabled;
    out.supportedApnTypesBitmap = in.supportedApnTypesBitmap;
    out.bearerBitmap = in.bearerBitmap;
    // 1.4 tem um MTU so: usa o de IPv4, ou o de IPv6 se for o unico definido
    out.mtu = in.mtuV4 > 0 ? in.mtuV4 : in.mtuV6;
    out.preferred = in.preferred;
    out.persistent = in.persistent;
    return out;
}

V1_1::RadioAccessSpecifier to14(const V1_5::RadioAccessSpecifier& in) {
    using Bands = V1_5::RadioAccessSpecifier::Bands::hidl_discriminator;

    V1_1::RadioAccessSpecifier out{};
    out.radioAccessNetwork = static_cast<V1_1::RadioAccessNetworks>(in.radioAccessNetwork);
    out.channels = in.channels;
    switch (in.bands.getDiscriminator()) {
        case Bands::geranBands:
            out.geranBands = in.bands.geranBands();
            break;
        case Bands::utranBands:
            out.utranBands = mapVec<V1_1::UtranBands>(in.bands.utranBands(), [](auto band) {
                return static_cast<V1_1::UtranBands>(band);
            });
            break;
        case Bands::eutranBands:
            out.eutranBands = mapVec<V1_1::EutranBands>(in.bands.eutranBands(), [](auto band) {
                return static_cast<V1_1::EutranBands>(band);
            });
            break;
        case Bands::ngranBands:  // O SDM439 nao tem 5G
            break;
    }
    return out;
}

V1_2::NetworkScanRequest to14(const V1_5::NetworkScanRequest& in) {
    V1_2::NetworkScanRequest out{};
    out.type = in.type;
    out.interval = in.interval;
    out.specifiers = mapVec<V1_1::RadioAccessSpecifier>(
            in.specifiers, [](const auto& specifier) { return to14(specifier); });
    out.maxSearchTime = in.maxSearchTime;
    out.incrementalResults = in.incrementalResults;
    out.incrementalResultsPeriodicity = in.incrementalResultsPeriodicity;
    out.mccMncs = in.mccMncs;
    return out;
}

V1_5::SetupDataCallResult to15(const V1_4::SetupDataCallResult& in) {
    V1_5::SetupDataCallResult out{};
    out.cause = in.cause;
    out.suggestedRetryTime = in.suggestedRetryTime;
    out.cid = in.cid;
    out.active = in.active;
    out.type = in.type;
    out.ifname = in.ifname;
    out.addresses = mapVec<V1_5::LinkAddress>(in.addresses, [](const hidl_string& address) {
        V1_5::LinkAddress link{};
        link.address = address;
        link.deprecationTime = kLifetimeUnknown;
        link.expirationTime = kLifetimeUnknown;
        return link;
    });
    out.dnses = in.dnses;
    out.gateways = in.gateways;
    out.pcscf = in.pcscf;
    out.mtuV4 = in.mtu;
    out.mtuV6 = in.mtu;
    return out;
}

V1_5::CellInfo to15(const V1_4::CellInfo& in) {
    using Info = V1_4::CellInfo::Info::hidl_discriminator;

    V1_5::CellInfo out{};
    out.registered = in.isRegistered;
    out.timeStampType = V1_0::TimeStampType::JAVA_RIL;
    out.timeStamp = static_cast<uint64_t>(elapsedRealtimeNano());
    out.connectionStatus = in.connectionStatus;
    switch (in.info.getDiscriminator()) {
        case Info::gsm: {
            V1_5::CellInfoGsm cell{};
            cell.cellIdentityGsm = wrap(in.info.gsm().cellIdentityGsm);
            cell.signalStrengthGsm = in.info.gsm().signalStrengthGsm;
            out.ratSpecificInfo.gsm(cell);
            break;
        }
        case Info::cdma:
            out.ratSpecificInfo.cdma(in.info.cdma());
            break;
        case Info::wcdma: {
            V1_5::CellInfoWcdma cell{};
            cell.cellIdentityWcdma = wrap(in.info.wcdma().cellIdentityWcdma);
            cell.signalStrengthWcdma = in.info.wcdma().signalStrengthWcdma;
            out.ratSpecificInfo.wcdma(cell);
            break;
        }
        case Info::tdscdma: {
            V1_5::CellInfoTdscdma cell{};
            cell.cellIdentityTdscdma = wrap(in.info.tdscdma().cellIdentityTdscdma);
            cell.signalStrengthTdscdma = in.info.tdscdma().signalStrengthTdscdma;
            out.ratSpecificInfo.tdscdma(cell);
            break;
        }
        case Info::lte: {
            V1_5::CellInfoLte cell{};
            cell.cellIdentityLte = wrap(in.info.lte().base.cellIdentityLte);
            cell.signalStrengthLte = in.info.lte().base.signalStrengthLte;
            out.ratSpecificInfo.lte(cell);
            break;
        }
        case Info::nr: {
            V1_5::CellInfoNr cell{};
            cell.cellIdentityNr = wrap(in.info.nr().cellidentity);
            cell.signalStrengthNr = in.info.nr().signalStrength;
            out.ratSpecificInfo.nr(cell);
            break;
        }
    }
    return out;
}

V1_5::CellIdentity to15(const V1_2::CellIdentity& in) {
    V1_5::CellIdentity out;  // noinit
    if (in.cellIdentityLte.size() > 0) {
        out.lte(wrap(in.cellIdentityLte[0]));
    } else if (in.cellIdentityWcdma.size() > 0) {
        out.wcdma(wrap(in.cellIdentityWcdma[0]));
    } else if (in.cellIdentityGsm.size() > 0) {
        out.gsm(wrap(in.cellIdentityGsm[0]));
    } else if (in.cellIdentityTdscdma.size() > 0) {
        out.tdscdma(wrap(in.cellIdentityTdscdma[0]));
    } else if (in.cellIdentityCdma.size() > 0) {
        out.cdma(in.cellIdentityCdma[0]);
    }
    return out;
}

V1_5::RegStateResult to15(const V1_2::VoiceRegStateResult& in) {
    V1_5::RegStateResult out{};
    out.regState = in.regState;
    out.rat = static_cast<V1_4::RadioTechnology>(in.rat);
    out.reasonForDenial = static_cast<V1_5::RegistrationFailCause>(in.reasonForDenial);
    out.cellIdentity = to15(in.cellIdentity);
    // Os campos CDMA so valem em rede CDMA. Em GSM/WCDMA/LTE o framework espera "noinit".
    if (in.cellIdentity.cellIdentityCdma.size() > 0) {
        V1_5::RegStateResult::AccessTechnologySpecificInfo::Cdma2000RegistrationInfo cdma{};
        cdma.cssSupported = in.cssSupported;
        cdma.roamingIndicator = in.roamingIndicator;
        cdma.systemIsInPrl = static_cast<V1_5::PrlIndicator>(in.systemIsInPrl);
        cdma.defaultRoamingIndicator = in.defaultRoamingIndicator;
        out.accessTechnologySpecificInfo.cdmaInfo(cdma);
    }
    return out;
}

V1_5::RegStateResult to15(const V1_4::DataRegStateResult& in) {
    V1_5::RegStateResult out{};
    out.regState = in.base.regState;
    out.rat = static_cast<V1_4::RadioTechnology>(in.base.rat);
    out.reasonForDenial = static_cast<V1_5::RegistrationFailCause>(in.base.reasonDataDenied);
    out.cellIdentity = to15(in.base.cellIdentity);
    if (in.vopsInfo.getDiscriminator() ==
        V1_4::DataRegStateResult::VopsInfo::hidl_discriminator::lteVopsInfo) {
        V1_5::RegStateResult::AccessTechnologySpecificInfo::EutranRegistrationInfo eutran{};
        eutran.lteVopsInfo = in.vopsInfo.lteVopsInfo();
        eutran.nrIndicators = in.nrIndicators;
        out.accessTechnologySpecificInfo.eutranInfo(eutran);
    }
    return out;
}

V1_5::NetworkScanResult to15(const V1_4::NetworkScanResult& in) {
    V1_5::NetworkScanResult out{};
    out.status = in.status;
    out.error = in.error;
    out.networkInfos =
            mapVec<V1_5::CellInfo>(in.networkInfos, [](const auto& cell) { return to15(cell); });
    return out;
}

}  // namespace android::hardware::radio::a01q
