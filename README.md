# LineageOS 24.0 (Android 17) for the Samsung Galaxy A01 (`a01q`)

Standalone 64-bit device tree for the **SM-A015M / SM-A015M/DS**, built from the
official firmware `A015MUBS5CWI3` (Android 12, 2023-08-01 security patch).

> **Status: experimental.** A contributor built the full ROM with this tree, but it
> has not been booted on a device yet. See [Verification](#verification) for what
> has been checked.

| | |
|---|---|
| SoC | Snapdragon 439 (SDM439, `msm8937` platform), Adreno 505 |
| RAM / storage | 2 GB / 32 GB |
| Display | 5.7", 720×1520, 320 dpi |
| Kernel | 64-bit 4.19 (stock uses 4.9, also arm64, with a 32-bit userspace) |

## Where each part comes from

| Part | Source |
|---|---|
| Partitions, fstab, services, radio, GPS, camera, audio, sensors, DRM | Official A01 firmware |
| Modem, Wi-Fi and DSP firmware | The device's own partitions; nothing is replaced |
| 4.19 kernel | [Fork](https://github.com/zanfss0/Axel37733-android_kernel_samsung_a01q_m01q_4.19/tree/lineage-24.0) of the [Axel37733](https://github.com/Axel37733/Axel37733-android_kernel_samsung_a01q_m01q_4.19) kernel, with Goodix touch, speaker amplifiers and SELinux changes |
| 64-bit Adreno driver | TheMuppets (Xiaomi `mithorium`, same SoC) |
| HAL list for Android 17 | Based on the LineageOS 24 `Mi439` and `mithorium-common` trees |

## Building

You need Linux, about 300 GB of free space and 32 GB of RAM (or 16 GB plus swap).

```bash
mkdir lineage && cd lineage
repo init -u https://github.com/LineageOS/android.git -b lineage-24.0 --git-lfs
git clone -b lineage-24.0 https://github.com/zanfss0/android_device_samsung_a01q device/samsung/a01q

mkdir -p .repo/local_manifests
cp device/samsung/a01q/local_manifests/a01q.xml .repo/local_manifests/
repo sync -c -j8

# Official firmware (SamFw/Frija zip, AP_*.tar.md5 or super.img)
sudo apt install lz4 android-sdk-libsparse-utils e2fsprogs
cd device/samsung/a01q && ./tools/setup-vendor.sh /path/to/firmware.zip && cd -

source build/envsetup.sh
brunch a01q
```

Samsung's files are extracted to `vendor/samsung/a01q`. Do not publish them.

If you synced an earlier version of this tree, copy `local_manifests/a01q.xml`
again and run `repo sync --force-sync --force-checkout kernel/samsung/a01q`.
This discards patches applied to the kernel by hand; the fork already has them.

## Hardware variants

The A01 shipped with different parts depending on the batch. The kernel detects
which ones are present, so there is no build option to set.

| Part | Variants | How it is selected |
|---|---|---|
| Touch | FocalTech FT5446, Goodix GT1151Q | Both drivers are built in; the one that does not find its chip releases the pins |
| Speaker | Analog amplifier, Awinic AW8864, FourSemi FS16xx, NXP TFA98xx | Whichever answers on I2C; `init.a01q.audio.sh` gives the HAL the matching routes |

To see which amplifier was found:

```bash
adb shell cat /sys/module/a01q_smartpa/parameters/type   # analog, aw, fs or tfa
```

## Before installing

1. Unlocking the bootloader **erases everything** and permanently trips Knox.
2. Back up `efs`, `sec_efs`, `modemst1`, `modemst2`, `fsg` and `persist`. They
   hold the IMEI and calibration data. Never share these files.
3. Keep the full official firmware and Odin ready so you can go back.
4. Update to firmware `A015MUBS5CWI3` first: the modem and DSP come from it.

For the first install, flash `recovery.img` and `vbmeta.img` with Odin, boot into
recovery, format data and install the zip with `adb sideload`.

An [OrangeFox recovery tree](https://github.com/zanfss0/android_device_samsung_a01q-orangefox)
for this phone is also available. It has not been tested on a device either.

## Known limitations

- **AW8864, FS16xx and TFA98xx amplifiers:** the drivers were ported from the
  official 4.9 kernel to 4.19 and they compile, but they have not played audio on
  a device. Speaker current/voltage sensing (VI feedback) was not ported. Start
  testing at low volume.
- **No VoLTE, VoWiFi or video calls:** Samsung's IMS depends on the stock system.
  Where the carrier has shut down 2G/3G, this means no calls at all.
- **SELinux is enforcing** from the first boot. The rules come from a comparison
  with the official policy and are untested on a device. If something fails, see
  [Troubleshooting](#troubleshooting).
- **No thermal HAL or LiveDisplay.** The stock `thermal-engine` still manages
  temperature.
- Per-frequency power figures in `power_profile.xml` are estimates.

## Troubleshooting

```bash
adb logcat -b all > logcat.txt
adb shell dmesg > dmesg.txt
adb shell "cat /sys/fs/pstore/*" > pstore.txt   # from recovery, after a crash
```

Remove serial numbers, IMEIs and phone numbers before sharing logs.

SELinux denials show up as `avc: denied`:

```bash
adb logcat -b all -d | grep "avc: *denied"
adb shell dmesg | grep "avc: *denied"
```

To tell an SELinux problem from any other, use a `userdebug` build, run
`adb root && adb shell setenforce 0` and repeat the test. If the phone does not
boot at all, temporarily add this to `BoardConfig.mk`:

```make
BOARD_KERNEL_CMDLINE += androidboot.selinux=permissive
```

## Verification

Done:

- full LineageOS 24.0 build, by a contributor;
- full kernel build with both touch drivers and all three smart amplifiers;
- kernel size checked against the load addresses hard-coded in the stock
  bootloader: it does not overlap the DTB or the ramdisk;
- sepolicy built with the LineageOS 24 policy, for `user` and `userdebug`, with
  every `neverallow` rule enabled;
- each service in the tree gets its own domain, and paths and properties used by
  the blobs were compared with the official policy;
- all 9 overlays in the official DTBO apply on top of the new DTB;
- `setup-vendor.sh` run against the official firmware;
- blob symbols checked against the Android 17 libraries;
- the tree's C++ code (radio, sensors, lights) compiles against the Android 17
  headers;
- module names compared with the repositories used in the build.

Pending: the first boot and testing every feature on a device.

## Credits

- [Axel37733](https://github.com/Axel37733) for the 4.19 kernel port
- LineageOS, including the `Mi439` and `mithorium-common` trees
- TheMuppets for the 64-bit Adreno driver

---

Made with **Anthropic Claude Opus 5.6**.
