#!/usr/bin/env python3
#
# SPDX-FileCopyrightText: 2026 The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
"""Gera radio/Delegates.h a partir dos cabecalhos que o hidl-gen produz.

So e preciso rodar de novo se as interfaces android.hardware.radio mudarem (elas sao congeladas).
Uso: gen-radio-delegates.py <saida do hidl-gen> > radio/Delegates.h
"""
import re
import sys

METHOD = re.compile(r'virtual ::android::hardware::Return<void> (\w+)\((.*?)\) = 0;')
# Metodos de IBase, tratados pela propria classe gerada pelo HIDL
IBASE = {'ping', 'interfaceChain', 'debug', 'interfaceDescriptor', 'getHashChain',
         'setHALInstrumentation', 'getDebugInfo', 'notifySyspropsChanged', 'linkToDeath',
         'unlinkToDeath'}


def split_args(args):
    out, depth, cur = [], 0, ''
    for ch in args:
        depth += (ch in '<(') - (ch in '>)')
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
        else:
            cur += ch
    return out + ([cur.strip()] if cur.strip() else [])


def delegate(root, iface, last, cls, base):
    methods = {}
    for minor in range(last + 1):
        text = open(f'{root}/android/hardware/radio/1.{minor}/{iface}.h').read()
        for name, args in METHOD.findall(text):
            if name not in IBASE:
                methods[name] = split_args(args)
    print(f'class {cls} : public {base} {{\n  public:')
    print(f'    explicit {cls}(::android::sp<V1_{last}::{iface}> next) : mNext(std::move(next)) {{}}\n')
    for name, args in methods.items():
        names = ', '.join(re.search(r'(\w+)$', a).group(1) for a in args)
        print(f'    ::android::hardware::Return<void> {name}({", ".join(args)}) override {{')
        print(f'        return mNext->{name}({names});\n    }}')
    print(f'\n  protected:\n    const ::android::sp<V1_{last}::{iface}> mNext;\n}};\n')


print('''/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

// Gerado por tools/gen-radio-delegates.py. Nao edite.

#pragma once

#include <android/hardware/radio/1.5/IRadio.h>
#include <android/hardware/radio/1.5/IRadioIndication.h>
#include <android/hardware/radio/1.5/IRadioResponse.h>

#include <utility>

// clang-format off
namespace android::hardware::radio::a01q {
''')
root = sys.argv[1]
delegate(root, 'IRadio', 4, 'RadioDelegate', 'V1_5::IRadio')
delegate(root, 'IRadioResponse', 5, 'RadioResponseDelegate', 'V1_5::IRadioResponse')
delegate(root, 'IRadioIndication', 5, 'RadioIndicationDelegate', 'V1_5::IRadioIndication')
print('}  // namespace android::hardware::radio::a01q')
