#!/bin/bash
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
# Aplica patches/kernel em kernel/samsung/a01q. Pode rodar mais de uma vez.
#
set -euo pipefail

DEVICE_DIR=$(cd "$(dirname "$0")/.." && pwd)
KERNEL=${1:-$DEVICE_DIR/../../../kernel/samsung/a01q}
[ -f "$KERNEL/Makefile" ] || { echo "kernel nao encontrado em $KERNEL" >&2; exit 1; }

for patch in "$DEVICE_DIR"/patches/kernel/*.patch; do
    name=$(basename "$patch")
    if git -C "$KERNEL" apply --reverse --check "$patch" 2> /dev/null; then
        echo "ja aplicado: $name"
    else
        git -C "$KERNEL" apply "$patch"
        echo "aplicado:    $name"
    fi
done
