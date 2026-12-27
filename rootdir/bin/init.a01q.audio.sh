#! /vendor/bin/sh
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
# O A01 saiu com quatro amplificadores de alto-falante. O kernel descobre qual
# deles responde no I2C; aqui o HAL de audio recebe as rotas correspondentes.
# "analog" usa os caminhos padrao definidos em vendor.prop.
#

type=analog
read -r type < /sys/module/a01q_smartpa/parameters/type

case "$type" in
    aw | fs | tfa)
        setprop vendor.audio.mixer_xml.path "/vendor/etc/mixer_paths_sdm439_pm8953_$type.xml"
        setprop vendor.audio.platform_info_xml.path /vendor/etc/audio_platform_info_smartpa.xml
        ;;
esac
