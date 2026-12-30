#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# SDM439 usa os HALs da familia msm8953 no LineageOS
$(call inherit-product, hardware/qcom-caf/common/common.mk)

# Memoria virtual do Dalvik (heap abaixo, em vendor.prop, igual a stock)
PRODUCT_ENABLE_UFFD_GC := true
PRODUCT_SYSTEM_SERVER_COMPILER_FILTER := speed-profile

# Nivel de API de fabrica (Android 10) e do vendor desta tree
PRODUCT_SHIPPING_API_LEVEL := 29

# Tela
TARGET_SCREEN_HEIGHT := 1520
TARGET_SCREEN_WIDTH := 720
TARGET_BOOTANIMATION_HALF_RES := true
PRODUCT_AAPT_CONFIG := normal
PRODUCT_AAPT_PREF_CONFIG := xhdpi

# Particoes
PRODUCT_USE_DYNAMIC_PARTITIONS := true
PRODUCT_SET_DEBUGFS_RESTRICTIONS := true

# Kernel 4.19 num Android 17: requisitos de versao checados em tempo de build
# nao se aplicam
PRODUCT_OTA_ENFORCE_VINTF_KERNEL_REQUIREMENTS := false

# Namespaces
PRODUCT_SOONG_NAMESPACES += \
    $(LOCAL_PATH) \
    hardware/lineage/interfaces/power-libperfmgr \
    vendor/qcom/opensource/usb/etc

# Overlays
DEVICE_PACKAGE_OVERLAYS += \
    $(LOCAL_PATH)/overlay \
    $(LOCAL_PATH)/overlay-lineage
PRODUCT_ENFORCE_RRO_TARGETS := *

# Galaxy M01: bateria maior
PRODUCT_PACKAGES += \
    A01QOverlayM01

# Recursos de hardware
PRODUCT_COPY_FILES += \
    $(foreach f, \
        android.hardware.audio.low_latency \
        android.hardware.bluetooth \
        android.hardware.bluetooth_le \
        android.hardware.camera.flash-autofocus \
        android.hardware.camera.front \
        android.hardware.camera.full \
        android.hardware.camera.raw \
        android.hardware.location.gps \
        android.hardware.opengles.aep \
        android.hardware.sensor.accelerometer \
        android.hardware.sensor.light \
        android.hardware.sensor.proximity \
        android.hardware.sensor.stepcounter \
        android.hardware.sensor.stepdetector \
        android.hardware.telephony.gsm \
        android.hardware.touchscreen.multitouch.jazzhand \
        android.hardware.usb.accessory \
        android.hardware.usb.host \
        android.hardware.vulkan.compute-0 \
        android.hardware.vulkan.level-0 \
        android.hardware.vulkan.version-1_1 \
        android.hardware.wifi \
        android.hardware.wifi.direct \
        android.hardware.wifi.passpoint \
        android.software.ipsec_tunnels \
        android.software.midi, \
        frameworks/native/data/etc/$(f).xml:$(TARGET_COPY_OUT_VENDOR)/etc/permissions/$(f).xml)

# Audio
PRODUCT_PACKAGES += \
    android.hardware.audio@7.0-impl \
    android.hardware.audio.effect@7.0-impl \
    android.hardware.audio.service \
    android.hardware.bluetooth.audio-impl \
    audio.bluetooth.default \
    audio.primary.msm8937 \
    audio.r_submix.default \
    audio.usb.default \
    liba2dpoffload \
    libaudio-resampler \
    libaudiopreprocessing \
    libaudioroute \
    libbatterylistener \
    libcomprcapture \
    libexthwplugin \
    libhdmiedid \
    libhfp \
    libqcompostprocbundle \
    libqcomvisualizer \
    libqcomvoiceprocessing \
    libsndmonitor \
    libspkrprot \
    libtinycompress \
    libvolumelistener

PRODUCT_COPY_FILES += \
    $(call find-copy-subdir-files,*,$(LOCAL_PATH)/audio,$(TARGET_COPY_OUT_VENDOR)/etc) \
    frameworks/av/services/audiopolicy/config/a2dp_in_audio_policy_configuration_7_0.xml:$(TARGET_COPY_OUT_VENDOR)/etc/a2dp_in_audio_policy_configuration_7_0.xml \
    frameworks/av/services/audiopolicy/config/audio_policy_volumes.xml:$(TARGET_COPY_OUT_VENDOR)/etc/audio_policy_volumes.xml \
    frameworks/av/services/audiopolicy/config/bluetooth_audio_policy_configuration_7_0.xml:$(TARGET_COPY_OUT_VENDOR)/etc/bluetooth_audio_policy_configuration_7_0.xml \
    frameworks/av/services/audiopolicy/config/default_volume_tables.xml:$(TARGET_COPY_OUT_VENDOR)/etc/default_volume_tables.xml \
    frameworks/av/services/audiopolicy/config/r_submix_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/r_submix_audio_policy_configuration.xml \
    frameworks/av/services/audiopolicy/config/usb_audio_policy_configuration.xml:$(TARGET_COPY_OUT_VENDOR)/etc/usb_audio_policy_configuration.xml

# Bluetooth
PRODUCT_PACKAGES += \
    vendor.qti.hardware.bluetooth_audio@2.0.vendor

# Camera: HAL1/HAL3 da stock, em 32 bits, dentro do provider do LineageOS
PRODUCT_PACKAGES += \
    android.hardware.camera.provider-service_32.lineage

# Tela e GPU
PRODUCT_PACKAGES += \
    android.hardware.graphics.allocator@2.0-impl \
    android.hardware.graphics.allocator@2.0-service \
    android.hardware.graphics.composer@2.1-service \
    android.hardware.graphics.mapper@2.0-impl-2.1 \
    gralloc.msm8937 \
    hwcomposer.qcom \
    libdisplayconfig \
    libgralloc.qti \
    libqdMetaData \
    libtinyxml \
    lineage.frameworks.displayservice@1.0.vendor \
    vendor.display.config@1.11.vendor \
    vendor.display.config@2.0.vendor \
    vendor.qti.hardware.memtrack-service

$(call soong_config_set_bool,surfaceflinger,register_displayservice,true)

# DRM (o Widevine vem da stock)
PRODUCT_PACKAGES += \
    android.hardware.drm-service.clearkey

# Criptografia e particoes no ramdisk
PRODUCT_PACKAGES += \
    e2fsck_ramdisk \
    resize2fs_ramdisk \
    tune2fs_ramdisk

$(call inherit-product, $(SRC_TARGET_DIR)/product/emulated_storage.mk)

# Fastbootd
PRODUCT_PACKAGES += \
    fastbootd

# Radio FM
PRODUCT_PACKAGES += \
    FMRadio \
    libfmjni

$(call soong_config_set_bool,libfmjni,no_fm_firmware,true)
$(call soong_config_set,libfmjni,vendor,qcom)

# Bateria
PRODUCT_PACKAGES += \
    android.hardware.health-service.qti \
    android.hardware.health-service.qti_recovery

# HIDL
PRODUCT_PACKAGES += \
    android.hidl.base@1.0 \
    android.hidl.base@1.0.vendor \
    android.hidl.manager@1.0 \
    libhidltransport \
    libhidltransport.vendor \
    libhwbinder \
    libhwbinder.vendor

# ION do kernel 4.19
$(call soong_config_set_bool,libion,legacy_impl,true)

# Rede pelo IPA
PRODUCT_PACKAGES += \
    ipacm \
    IPACM_cfg.xml

# Teclas
PRODUCT_COPY_FILES += \
    $(call find-copy-subdir-files,*,$(LOCAL_PATH)/keylayout,$(TARGET_COPY_OUT_VENDOR)/usr/keylayout)

# Luzes: brilho da tela pelo no lcd-backlight
PRODUCT_PACKAGES += \
    android.hardware.light-service.a01q

# Codecs de video
PRODUCT_PACKAGES += \
    libavservices_minijail.vendor \
    libc2dcolorconvert \
    libmm-omxcore \
    libOmxCore \
    libOmxVdec \
    libOmxVenc \
    libstagefrighthw

PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/media/media_codecs.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs.xml \
    $(LOCAL_PATH)/media/media_codecs_8937_v1.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_8937_v1.xml \
    $(LOCAL_PATH)/media/media_codecs_vendor.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_vendor.xml \
    $(LOCAL_PATH)/media/media_codecs_performance_8937.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_performance.xml \
    $(LOCAL_PATH)/media/media_codecs_performance_8937.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_performance_vendor.xml \
    $(LOCAL_PATH)/media/media_profiles_vendor.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_profiles_V1_0.xml \
    $(LOCAL_PATH)/media/media_profiles_vendor.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_profiles_vendor.xml \
    frameworks/av/media/libstagefright/data/media_codecs_google_c2.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_google_c2.xml \
    frameworks/av/media/libstagefright/data/media_codecs_google_c2_audio.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_google_c2_audio.xml \
    frameworks/av/media/libstagefright/data/media_codecs_google_c2_video.xml:$(TARGET_COPY_OUT_VENDOR)/etc/media_codecs_google_c2_video.xml

# Pontos de montagem do firmware assinado
PRODUCT_PACKAGES += \
    vendor_dsp_mountpoint \
    vendor_firmware-modem_mountpoint \
    vendor_firmware_mnt_mountpoint

# Rede
PRODUCT_PACKAGES += \
    android.system.net.netd@1.1.vendor

# Energia
PRODUCT_PACKAGES += \
    android.hardware.power-service.lineage-libperfmgr

PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/configs/powerhint.json:$(TARGET_COPY_OUT_VENDOR)/etc/powerhint.json \
    system/core/libprocessgroup/profiles/cgroups_28.json:$(TARGET_COPY_OUT_VENDOR)/etc/cgroups.json \
    system/core/libprocessgroup/profiles/task_profiles_28.json:$(TARGET_COPY_OUT_VENDOR)/etc/task_profiles.json

# Bibliotecas que os blobs abrem com dlopen ou que sairam do Android
PRODUCT_PACKAGES += \
    libcrypto-v33 \
    libprotobuf-cpp-full-3.9.1-vendorcompat \
    libprotobuf-cpp-lite-3.9.1-vendorcompat \
    libqti_vndfwk_detect \
    libqti_vndfwk_detect.vendor \
    libssl-v33 \
    libstdc++_vendor \
    libvndfwk_detect_jni.qti \
    libvndfwk_detect_jni.qti.vendor

# Inicializacao: o init identifica o modelo (A015M/F/G, M015F/G) pelo bootloader
$(call soong_config_set,libinit,vendor_init_lib,//$(LOCAL_PATH):libinit_a01q)

PRODUCT_PACKAGES += \
    fstab.qcom \
    fstab.qcom.ramdisk \
    init.a01q.audio.sh \
    init.a01q.post_boot.sh \
    init.a01q.radio.rc \
    init.a01q.sensors.sh \
    init.a01q.services.rc \
    init.qcom.rc \
    init.qcom.usb.rc \
    init.qcom.usb.sh \
    init.qti.qseecomd.sh \
    init.recovery.qcom.rc \
    ueventd.qcom.rc

# Radio: rild da stock (HIDL 1.4) + ponte para o AIDL exigido pelo Android 17
PRODUCT_PACKAGES += \
    android.hardware.radio-service.a01q

# Sensores
PRODUCT_PACKAGES += \
    android.hardware.sensors@1.0-impl:32 \
    android.hardware.sensors@1.0-service.a01q \
    libpower.vendor:32 \
    libsensorndkbridge

# Telefonia
PRODUCT_PACKAGES += \
    telephony-ext

PRODUCT_BOOT_JARS += \
    telephony-ext

# USB
PRODUCT_PACKAGES += \
    android.hardware.usb@1.3-service.basic \
    android.hardware.usb.gadget-service.qti \
    usb_compositions.conf

# Vibrador
PRODUCT_PACKAGES += \
    vendor.qti.hardware.vibrator.service

# Wi-Fi
PRODUCT_PACKAGES += \
    android.hardware.wifi-service \
    firmware_wlan_prima_grippower.info_symlink \
    hostapd \
    libcld80211 \
    libwifi-hal-ctrl \
    libwpa_client \
    wificond \
    wpa_supplicant \
    wpa_supplicant.conf

PRODUCT_COPY_FILES += \
    $(LOCAL_PATH)/wifi/p2p_supplicant_overlay.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/p2p_supplicant_overlay.conf \
    $(LOCAL_PATH)/wifi/wpa_supplicant_overlay.conf:$(TARGET_COPY_OUT_VENDOR)/etc/wifi/wpa_supplicant_overlay.conf

# Blobs
$(call inherit-product, vendor/samsung/a01q/a01q-vendor.mk)
