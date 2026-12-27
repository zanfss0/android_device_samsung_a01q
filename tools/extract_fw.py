#!/usr/bin/env python3
"""Extrai firmware Samsung: extract_fw.py <firmware.zip|AP*.tar.md5|super.img> <saida>"""
import os, struct, subprocess, sys, tarfile, zipfile, shutil
WANT = {'boot.img','recovery.img','dtbo.img','super.img','vbmeta.img'}
def cp(src, dst, n=None):
    while n is None or n > 0:
        b = src.read(1 << 22 if n is None else min(1 << 22, n))
        if not b:
            if n: raise SystemExit('imagem truncada')
            break
        dst.write(b)
        if n is not None: n -= len(b)
def tar(fobj, out):
    with tarfile.open(fileobj=fobj, mode='r|') as t:
        for m in t:
            name = os.path.basename(m.name); base = name[:-4] if name.endswith('.lz4') else name
            if not m.isfile() or base not in WANT: continue
            dst = os.path.join(out, base); print('->', base, flush=True)
            with open(dst, 'wb') as o:
                if name.endswith('.lz4'):
                    p = subprocess.Popen(['lz4','-dc'], stdin=subprocess.PIPE, stdout=o)
                    cp(t.extractfile(m), p.stdin); p.stdin.close()
                    if p.wait(): raise SystemExit('lz4 falhou: ' + name)
                else: cp(t.extractfile(m), o)
def unsparse(p):
    with open(p,'rb') as f: magic = f.read(4)
    if magic == b'\x3a\xff\x26\xed':
        subprocess.check_call(['simg2img', p, p + '.raw']); os.replace(p + '.raw', p)
def lp(p, out):
    with open(p,'rb') as f:
        f.seek(4096); g = f.read(52)
        if struct.unpack_from('<I', g)[0] != 0x616C4467: raise SystemExit('geometria LP invalida')
        f.seek(4096*3); h = f.read(256)
        magic, maj, mnr, hsz = struct.unpack_from('<IHHI', h)
        if magic != 0x414C5030: raise SystemExit('metadata LP invalida')
        tsz = struct.unpack_from('<I', h, 44)[0]
        d = [struct.unpack_from('<III', h, 80 + 12*i) for i in range(4)]
        f.seek(4096*3 + hsz); t = f.read(tsz)
        rows = lambda k: [t[d[k][0]+i*d[k][2]:][:d[k][2]] for i in range(d[k][1])]
        s = lambda b: b.split(b'\0')[0].decode()
        ext = [struct.unpack_from('<QIQI', r) for r in rows(1)]
        for r in rows(2): print('grupo', s(r[:36]), 'max', struct.unpack_from('<Q', r, 40)[0])
        for r in rows(3): print('super', struct.unpack_from('<Q', r, 16)[0])
        for r in rows(0):
            name = s(r[:36]); _, first, n, _ = struct.unpack_from('<IIII', r, 36)
            print('particao', name, sum(e[0] for e in ext[first:first+n]) * 512)
            if not n: continue
            with open(os.path.join(out, name + '.img'), 'wb') as o:
                for cnt, typ, sec, _ in ext[first:first+n]:
                    if typ == 0: f.seek(sec*512); cp(f, o, cnt*512)
                    else: o.seek(cnt*512, 1); o.truncate()
def main():
    src, out = sys.argv[1:3]; os.makedirs(out, exist_ok=True)
    if src.endswith('.zip'):
        with zipfile.ZipFile(src) as z:
            for n in z.namelist():
                if os.path.basename(n).startswith('AP_'):
                    with z.open(n) as f: tar(f, out)
    elif '.tar' in src:
        with open(src,'rb') as f: tar(f, out)
    else: shutil.copy(src, os.path.join(out, 'super.img'))
    sp = os.path.join(out, 'super.img')
    if os.path.exists(sp): unsparse(sp); lp(sp, out)
if __name__ == '__main__': main()
