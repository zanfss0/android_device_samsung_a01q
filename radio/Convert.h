/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <android/hardware/radio/1.5/types.h>

namespace android::hardware::radio::a01q {

// Pedidos: 1.5 -> 1.4
V1_4::DataProfileInfo to14(const V1_5::DataProfileInfo& in);
V1_1::RadioAccessSpecifier to14(const V1_5::RadioAccessSpecifier& in);
V1_2::NetworkScanRequest to14(const V1_5::NetworkScanRequest& in);

// Respostas: 1.4 -> 1.5
V1_5::SetupDataCallResult to15(const V1_4::SetupDataCallResult& in);
V1_5::CellInfo to15(const V1_4::CellInfo& in);
V1_5::CellIdentity to15(const V1_2::CellIdentity& in);
V1_5::RegStateResult to15(const V1_2::VoiceRegStateResult& in);
V1_5::RegStateResult to15(const V1_4::DataRegStateResult& in);
V1_5::NetworkScanResult to15(const V1_4::NetworkScanResult& in);

template <typename Out, typename In, typename Fn>
hidl_vec<Out> mapVec(const hidl_vec<In>& in, Fn fn) {
    hidl_vec<Out> out(in.size());
    for (size_t i = 0; i < in.size(); i++) out[i] = fn(in[i]);
    return out;
}

}  // namespace android::hardware::radio::a01q
