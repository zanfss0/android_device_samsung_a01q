#! /vendor/bin/sh
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
# Segura a inicializacao ate o qseecomd registrar os listeners da TrustZone.
# Sem isso o keymaster falha e /data nao e descriptografado.
#

tries=0
until [ "$(getprop vendor.sys.listeners.registered)" = "true" ]; do
    tries=$((tries + 1))
    if [ "$tries" -ge 300 ]; then
        log -p e -t qseecomd "listeners nao registrados em 30 s"
        exit 1
    fi
    sleep 0.1
done
