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
    'vendor/qcom/opensource/display',
]


lib_fixups: lib_fixups_user_type = {
    **lib_fixups,
}

blob_fixups: blob_fixups_user_type = {
    # Saiu do Android 17. O SurfaceFlinger do LineageOS registra o mesmo servico
    # com o prefixo lineage, que tem o mesmo tamanho.
    'vendor/lib/android.frameworks.displayservice@1.0.so': blob_fixup()
        .binary_regex_replace(b'android.frameworks.displayservice@1.0::', b'lineage.frameworks.displayservice@1.0::'),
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
        .replace_needed('librilutils.so', 'librilutils_a01q.so')
        .remove_needed('libhidltransport.so')
        .remove_needed('libhwbinder.so')
        .replace_needed('libcrypto.so', 'libcrypto-v33.so')
        .binary_regex_replace(b'ril.dds.call.slotid', b'vendor.calls.slotid'),
    # O AOSP sempre instala a librilutils dele no vendor; a da stock usa outro nome.
    'vendor/lib/librilutils_a01q.so': blob_fixup()
        .fix_soname(),
    'vendor/lib/libril_sem.so': blob_fixup()
        .replace_needed('librilutils.so', 'librilutils_a01q.so'),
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
