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
    elif git -C "$KERNEL" apply --whitespace=nowarn "$patch"; then
        echo "aplicado:    $name"
    else
        echo "falhou:      $name" >&2
        echo "O kernel foi alterado ou tem patches de uma versao anterior desta tree." >&2
        echo "Volte ao original (repo sync --force-checkout kernel/samsung/a01q, ou" >&2
        echo "git checkout . && git clean -fd) e rode de novo." >&2
        exit 1
    fi
done
