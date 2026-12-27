#! /vendor/bin/sh
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

chmod 664 /mnt/vendor/persist/sensors/sensors_settings
chown -h -R system:system /mnt/vendor/persist/sensors
start vendor.sensors.qti
