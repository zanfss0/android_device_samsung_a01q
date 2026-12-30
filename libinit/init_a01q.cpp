/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

// Galaxy A01 e M01 usam a mesma placa e a mesma ROM. O bootloader informa o
// modelo, e aqui ajustamos as propriedades que mudam de um para o outro.

#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>
#include <sys/sysinfo.h>

#include <android-base/properties.h>

#include <string>

#include "vendor_init.h"

namespace {

struct Variant {
    const char* code;         // como aparece em ro.boot.em.model e ro.boot.bootloader
    const char* model;
    const char* device;
    const char* fingerprint;  // da stock; nullptr: mantem o da compilacao
    const char* description;
};

// So entram aqui fingerprints conferidos num firmware oficial.
constexpr Variant kVariants[] = {
        {"A015M", "SM-A015M", "a01q", nullptr, nullptr},
        {"A015F", "SM-A015F", "a01q",
         "samsung/a01qxx/a01q:12/SP1A.210812.016/A015FXXS6CWG1:user/release-keys",
         "a01qxx-user 12 SP1A.210812.016 A015FXXS6CWG1 release-keys"},
        {"A015G", "SM-A015G", "a01q", nullptr, nullptr},
        {"M015F", "SM-M015F", "m01q", nullptr, nullptr},
        {"M015G", "SM-M015G", "m01q",
         "samsung/m01qins/m01q:11/RP1A.200720.012/M015GXXU4BUJ2:user/release-keys",
         "m01qins-user 11 RP1A.200720.012 M015GXXU4BUJ2 release-keys"},
};

const Variant* findVariant() {
    for (const char* prop : {"ro.boot.em.model", "ro.boot.bootloader"}) {
        const std::string value = android::base::GetProperty(prop, "");
        for (const auto& variant : kVariants) {
            if (value.find(variant.code) != std::string::npos) return &variant;
        }
    }
    return nullptr;
}

// As propriedades ro.* ja foram lidas dos build.prop: so da para trocar por aqui.
// As que nao existem ficam como estao.
void overrideProp(const std::string& name, const std::string& value) {
    auto* pi = const_cast<prop_info*>(__system_property_find(name.c_str()));
    if (pi != nullptr) __system_property_update(pi, value.c_str(), value.length());
}

void setVariant(const Variant& variant) {
    // O init monta ro.product.{device,model} a partir destas, logo em seguida
    for (const char* source : {"", "odm.", "product.", "system.", "system_ext.", "vendor."}) {
        const std::string prefix = std::string("ro.product.") + source;
        overrideProp(prefix + "device", variant.device);
        overrideProp(prefix + "model", variant.model);
    }

    // Os fingerprints por particao (ro.vendor.build.fingerprint etc.) nao podem
    // mudar: e por eles que o Android percebe que a ROM foi atualizada.
    if (variant.fingerprint != nullptr) {
        overrideProp("ro.build.fingerprint", variant.fingerprint);
        overrideProp("ro.build.description", variant.description);
    }
}

// O vendor.prop traz os valores da stock para 2 GB; os de 3 GB sao os da stock do M01
void setDalvikHeap() {
    struct sysinfo info;
    if (sysinfo(&info) != 0) return;

    constexpr unsigned long long kMiB = 1024 * 1024;
    if (static_cast<unsigned long long>(info.totalram) * info.mem_unit < 2304 * kMiB) return;

    overrideProp("dalvik.vm.heapgrowthlimit", "192m");
    overrideProp("dalvik.vm.heapsize", "512m");
}

}  // namespace

void vendor_load_properties() {
    if (const Variant* variant = findVariant(); variant != nullptr) setVariant(*variant);
    setDalvikHeap();
}
