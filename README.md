# Galaxy A01 (SM-A015M/DS, `a01q`): LineageOS 24.0 / Android 17

Device tree independente, em 64 bits, montada a partir do firmware oficial
`A015MUBS5CWI3` (Android 12, patch de 2023-08-01).

> **Estado: experimental.** Nenhuma ROM foi compilada nem ligada em um aparelho
> com esta tree ainda. O que foi conferido está em [Verificações](#verificações).

| | |
|---|---|
| SoC | Snapdragon 439 (SDM439, plataforma `msm8937`), Adreno 505 |
| RAM / armazenamento | 2 GB / 32 GB |
| Tela | 5,7", 720×1520, 320 dpi |
| Kernel | 4.19 (a stock usa 4.9 de 32 bits) |

## De onde vem cada parte

| Parte | Origem |
|---|---|
| Partições, fstab, serviços, rádio, GPS, câmera, áudio, sensores, DRM | firmware oficial do A01 |
| Firmware de modem, Wi-Fi e DSP | partições do próprio aparelho; nada é substituído |
| Kernel 4.19 | [Axel37733](https://github.com/Axel37733/Axel37733-android_kernel_samsung_a01q_m01q_4.19) + `patches/kernel` |
| Adreno de 64 bits | TheMuppets (Xiaomi `mithorium`, mesmo SoC) |
| Lista de HALs para o Android 17 | referência: trees `Mi439` e `mithorium-common` do LineageOS 24 |

## Compilar

Precisa de Linux, cerca de 300 GB livres e 32 GB de RAM (ou 16 GB + swap).

```bash
mkdir lineage && cd lineage
repo init -u https://github.com/LineageOS/android.git -b lineage-24.0 --git-lfs
git clone <esta tree> device/samsung/a01q

mkdir -p .repo/local_manifests
cp device/samsung/a01q/local_manifests/a01q.xml .repo/local_manifests/
repo sync -c -j8

device/samsung/a01q/tools/apply-kernel-patches.sh

# Firmware oficial (zip do SamFw/Frija, AP_*.tar.md5 ou super.img)
sudo apt install lz4 android-sdk-libsparse-utils e2fsprogs
cd device/samsung/a01q && ./tools/setup-vendor.sh /caminho/do/firmware.zip && cd -

source build/envsetup.sh
brunch a01q
```

Os arquivos da Samsung ficam em `vendor/samsung/a01q`. Não os publique.

### Tela sem toque

O A01 saiu com mais de um painel. O padrão é FocalTech; se o toque não
funcionar, compile de novo com o driver Goodix:

```bash
export A01Q_TOUCH_GOODIX=true
```

## Antes de instalar

1. Desbloquear o bootloader **apaga tudo** e queima o Knox em definitivo.
2. Faça backup de `efs`, `sec_efs`, `modemst1`, `modemst2`, `fsg` e `persist`.
   Eles guardam o IMEI e a calibração. Não envie esses arquivos a ninguém.
3. Deixe o firmware oficial completo e o Odin prontos para voltar atrás.
4. Atualize antes para o firmware `A015MUBS5CWI3`: modem e DSP são os dele.

Primeira instalação: grave `recovery.img` e `vbmeta.img` pelo Odin, entre no
recovery, formate os dados e use `adb sideload` com o zip.

## Limitações conhecidas

- **Alto-falante:** o kernel 4.19 não tem os drivers dos amplificadores
  `aw8864`, `fs16xx` e `tfa98xx`. Unidades que usam um deles podem ficar sem
  som no alto-falante.
- **VoLTE, VoWiFi e videochamada:** não há; o IMS da Samsung depende do sistema
  original. Onde a operadora desligou 2G/3G, isso significa ficar sem chamadas.
- **SELinux permissivo** na primeira fase. Depois de tratar os denials, remova
  `androidboot.selinux=permissive` do `BoardConfig.mk`.
- **Sem HAL térmico nem LiveDisplay.** O `thermal-engine` da stock continua
  controlando a temperatura.
- O kernel (38 MB descompactado) passa por cima dos endereços de ramdisk e DTB
  do cabeçalho do boot. O da stock (34 MB) também passa, e o bootloader lida
  com isso; se a tela travar no logo, comece por aqui.
- Os consumos por frequência em `power_profile.xml` são estimativas.

## Diagnóstico

```bash
adb logcat -b all > logcat.txt
adb shell dmesg > dmesg.txt
adb shell "cat /sys/fs/pstore/*" > pstore.txt   # no recovery, depois de um travamento
```

Apague número de série, IMEI e números de telefone antes de compartilhar.

## Verificações

Feitas:

- kernel compilado por inteiro nas variantes FocalTech e Goodix;
- os 9 overlays do DTBO oficial aplicam sobre o DTB novo;
- `setup-vendor.sh` executado com o firmware oficial;
- símbolos dos blobs conferidos contra as bibliotecas do Android 17;
- código C++ da tree (rádio, sensores, luzes) compila contra os headers do
  Android 17;
- nomes de módulos comparados com os repositórios usados no build.

Pendentes: build completo da ROM, sepolicy no compilador, primeira inicialização
e teste de cada função no aparelho.
