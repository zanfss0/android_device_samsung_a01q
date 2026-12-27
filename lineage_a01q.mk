#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

# Base do AOSP: 64 bits com suporte a apps e HALs de 32 bits
$(call inherit-product, $(SRC_TARGET_DIR)/product/core_64_bit.mk)
$(call inherit-product, $(SRC_TARGET_DIR)/product/full_base_telephony.mk)

# LineageOS
$(call inherit-product, vendor/lineage/config/common_full_phone.mk)

# Aparelho
$(call inherit-product, device/samsung/a01q/device.mk)

PRODUCT_NAME := lineage_a01q
PRODUCT_DEVICE := a01q
PRODUCT_BRAND := samsung
PRODUCT_MODEL := SM-A015M
PRODUCT_MANUFACTURER := samsung

PRODUCT_GMS_CLIENTID_BASE := android-samsung-ss

PRODUCT_BUILD_PROP_OVERRIDES += \
    BuildDesc="a01qub-user 12 SP1A.210812.016 A015MUBS5CWI3 release-keys" \
    BuildFingerprint=samsung/a01qub/a01q:12/SP1A.210812.016/A015MUBS5CWI3:user/release-keys
