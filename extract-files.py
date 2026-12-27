#!/usr/bin/env -S PYTHONPATH=../../../tools/extract-utils python3
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
# Nao chame direto na primeira vez: tools/setup-vendor.sh junta as duas fontes
# (ROM stock do A01 + Adreno do TheMuppets) numa pasta e roda este script.
#

from extract_utils.fixups_blob import (
    blob_fixup,
    blob_fixups_user_type,
)
from extract_utils.fixups_lib import (
    lib_fixup_remove,
    lib_fixups,
    lib_fixups_user_type,
)
from extract_utils.main import (
    ExtractUtils,
    ExtractUtilsModule,
)

namespace_imports = [
    'device/samsung/a01q',
    'hardware/qcom-caf/msm8953',
    'vendor/qcom/opensource/commonsys-intf/display',
]


def lib_fixup_a01q_suffix(lib: str, *args, **kwargs):
    return f'{lib}_a01q'


lib_fixups: lib_fixups_user_type = {
    **lib_fixups,
    # Instalada pelo device.mk; o modulo-fonte so tem variante para o sistema.
    'libwpa_client': lib_fixup_remove,
    # hardware/ril do AOSP tem um modulo com o mesmo nome.
    'librilutils': lib_fixup_a01q_suffix,
}

blob_fixups: blob_fixups_user_type = {
    # O framework atual nao tem mais libui para vendor (nenhum simbolo dela e
    # usado) e o IBase foi absorvido pela libhidlbase.
    'vendor/lib/hw/camera.msm8937.so': blob_fixup()
        .remove_needed('android.hidl.base@1.0.so')
        .remove_needed('libui.so'),
    'vendor/lib/libmmcamera_ppeiscore.so': blob_fixup()
        .remove_needed('libui.so'),
    # Propriedade com nome proibido para processos do vendor. O nome novo tem
    # o mesmo tamanho, por isso o binario nao muda de layout.
    'vendor/lib/libsec-ril.so': blob_fixup()
        .remove_needed('libhidltransport.so')
        .remove_needed('libhwbinder.so')
        .replace_needed('libcrypto.so', 'libcrypto-v33.so')
        .binary_regex_replace(b'ril.dds.call.slotid', b'vendor.calls.slotid'),
    # Compilados contra o BoringSSL antigo.
    (
        'vendor/bin/hw/android.hardware.keymaster@4.0-service-qti',
        'vendor/lib/libkeymasterdeviceutils.so',
        'vendor/lib/libkeymasterutils.so',
        'vendor/lib/liblbs_core.so',
        'vendor/lib/libmmqjpeg_codec.so',
        'vendor/lib/libqtikeymaster4.so',
        'vendor/lib/libwvhidl.so',
    ): blob_fixup()
        .replace_needed('libcrypto.so', 'libcrypto-v33.so'),
    'vendor/bin/xtra-daemon': blob_fixup()
        .replace_needed('libcrypto.so', 'libcrypto-v33.so')
        .replace_needed('libssl.so', 'libssl-v33.so'),
}  # fmt: skip

module = ExtractUtilsModule(
    'a01q',
    'samsung',
    blob_fixups=blob_fixups,
    lib_fixups=lib_fixups,
    namespace_imports=namespace_imports,
)
module.add_proprietary_file('proprietary-files-adreno.txt')

if __name__ == '__main__':
    utils = ExtractUtils.device(module)
    utils.run()
