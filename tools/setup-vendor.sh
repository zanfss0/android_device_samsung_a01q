#!/bin/bash
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
# Gera vendor/samsung/a01q a partir de duas fontes:
#   1. o firmware oficial SM-A015M (zip do SamFw/Frija, AP*.tar.md5 ou super.img);
#      a mesma ROM serve para os outros modelos do A01 e do M01, nao use o deles
#   2. o Adreno de 64 bits, de TheMuppets (mesmo SDM439)
#
# Uso, com a arvore do LineageOS ja sincronizada:
#   cd device/samsung/a01q
#   ./tools/setup-vendor.sh /caminho/do/firmware.zip
#
# Tambem aceita, no lugar do zip, uma pasta que ja contenha vendor/ extraido.
# Precisa de: python3, lz4, simg2img e debugfs (e2fsprogs).
#
set -euo pipefail

[ $# -eq 1 ] || { sed -n '6,18p' "$0"; exit 1; }

DEVICE_DIR=$(cd "$(dirname "$0")/.." && pwd)
ANDROID_ROOT=$(cd "$DEVICE_DIR/../../.." && pwd)
SRC=$(realpath "$1")
ADRENO=${ADRENO_DIR:-$ANDROID_ROOT/vendor/xiaomi/mithorium-common/proprietary}

[ -d "$ANDROID_ROOT/tools/extract-utils" ] || {
    echo "tools/extract-utils nao encontrado em $ANDROID_ROOT" >&2; exit 1; }
[ -f "$ADRENO/vendor/lib64/egl/libGLESv2_adreno.so" ] || {
    echo "Adreno nao encontrado em $ADRENO (veja local_manifests/a01q.xml)" >&2; exit 1; }

TMP=$(mktemp -d "${TMPDIR:-/tmp}/a01q.XXXXXX")
trap 'rm -rf "$TMP"' EXIT
mkdir -p "$TMP/dump"

if [ -d "$SRC" ]; then
    [ -d "$SRC/vendor" ] || { echo "$SRC/vendor nao existe" >&2; exit 1; }
    cp -a "$SRC/vendor" "$TMP/dump/vendor"
else
    for bin in lz4 simg2img debugfs; do
        command -v "$bin" > /dev/null || { echo "instale: $bin" >&2; exit 1; }
    done
    python3 "$DEVICE_DIR/tools/extract_fw.py" "$SRC" "$TMP/img"
    mkdir "$TMP/dump/vendor"
    debugfs -R "rdump / $TMP/dump/vendor" "$TMP/img/vendor.img" 2> /dev/null
fi

INC=$(sed -n 's/^ro.vendor.build.version.incremental=//p' "$TMP/dump/vendor/build.prop")
if [ "$INC" != A015MUBS5CWI3 ]; then
    echo "AVISO: firmware '$INC'; esta tree foi montada com A015MUBS5CWI3." >&2
fi

# Lista do Adreno: "-origem:destino;ARGS" ou "-origem;ARGS"
sed -n 's/^-\{0,1\}\(vendor\/[^:;|]*\).*/\1/p' "$DEVICE_DIR/proprietary-files-adreno.txt" |
while read -r file; do
    from="$ADRENO/$file"
    # O TheMuppets guarda o Vulkan fora de hw/ (o destino da lista)
    [ -f "$from" ] || from="$ADRENO/${file/\/hw\//\/}"
    [ -f "$from" ] || { echo "falta no Adreno: $file" >&2; exit 1; }
    mkdir -p "$TMP/dump/$(dirname "$file")"
    cp -f "$from" "$TMP/dump/$file"
done

cd "$DEVICE_DIR"
./extract-files.py "$TMP/dump"
echo "Pronto: vendor/samsung/a01q"
