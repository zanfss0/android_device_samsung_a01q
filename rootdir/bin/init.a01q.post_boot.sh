#! /vendor/bin/sh
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#
# Ajustes de CPU, memoria e DDR do SDM439 no kernel 4.19.
# cpu0-3 = Cortex-A53 ate 1,95 GHz; cpu4-7 = Cortex-A53 ate 1,46 GHz.
#

put() {
    [ -w "$1" ] && echo "$2" > "$1"
}

if [ "$(getprop ro.bootmode)" = "charger" ]; then
    # Desligado na tomada: uma CPU, na menor frequencia
    put /sys/devices/system/cpu/cpu0/cpufreq/scaling_governor powersave
    for cpu in 1 2 3 4 5 6 7; do
        put /sys/devices/system/cpu/cpu$cpu/online 0
    done
    exit 0
fi

# CPU
big=/sys/devices/system/cpu/cpufreq/policy0
put $big/scaling_governor schedutil
put $big/schedutil/up_rate_limit_us 0
put $big/schedutil/down_rate_limit_us 0
put $big/schedutil/hispeed_freq 1497600
put $big/schedutil/hispeed_load 80
put $big/schedutil/pl 0
put $big/schedutil/rtg_boost_freq 0
put $big/scaling_min_freq 960000

little=/sys/devices/system/cpu/cpufreq/policy4
put $little/scaling_governor schedutil
put $little/schedutil/up_rate_limit_us 0
put $little/schedutil/down_rate_limit_us 0
put $little/schedutil/hispeed_freq 998400
put $little/schedutil/hispeed_load 85
put $little/schedutil/pl 0
put $little/schedutil/rtg_boost_freq 0
put $little/scaling_min_freq 768000

put /sys/module/cpu_boost/parameters/input_boost_freq "0:1497600"
put /sys/module/cpu_boost/parameters/input_boost_ms 40
put /proc/sys/kernel/sched_boost 0

# Banda da DDR
for dev in /sys/class/devfreq/*cpu-cpu-ddr-bw; do
    put $dev/governor bw_hwmon
    put $dev/bw_hwmon/io_percent 20
    put $dev/bw_hwmon/guard_band_mbps 30
done
for dev in /sys/class/devfreq/*cpu-ddr-latfloor; do
    put $dev/governor compute
    put $dev/polling_interval 10
done

# Economia de energia dos nucleos ociosos
put /sys/module/lpm_levels/parameters/sleep_disabled N

# Leitura antecipada menor: o aparelho tem 2 GB de RAM
for queue in /sys/block/mmcblk0/queue /sys/block/dm-*/queue; do
    put $queue/read_ahead_kb 128
done

setprop vendor.post_boot.parsed 1
