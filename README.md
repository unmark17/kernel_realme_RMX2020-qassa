# Kernel Source for Realme C3 / Narzo 10A (`RMX2020`) — Helios-G70 (Linux `4.14.336`, RMUI 1.0)

<p align="center">
  <img src="https://fdn2.gsmarena.com/vv/pics/realme/realme-c3-2020-1.jpg" alt="Realme C3 Frozen Blue (RMX2020)" width="220" />
  &nbsp;&nbsp;
  <img src="https://fdn2.gsmarena.com/vv/pics/realme/realme-c3-2020-2.jpg" alt="Realme C3 Blazing Red (RMX2020)" width="220" />
</p>

- **Device:** Realme C3 / Narzo 10A (`RMX2020` / `RMX2027`, MediaTek Helio G70 / MT6768)
- **Kernel Version:** Linux `4.14.336-Helios-G70` (Upgraded from `4.14.307` to final official Linux `4.14.336` LTS)
- **Vendor Compatibility:** **Realme UI 1.0 (RMUI 1.0)** — Android 10 (keepQASSA `Q`) & Android 11 / 12 / 12L / 13 RMUI 1.0 ROMs
- **Root Solution:** KernelSU-Next `legacy` (commit `aff55cb16`, UAPI v7 / Manager `v3.4.2` `33355`)
- **Tree Path:** `kernel/realme/RMX2020`

## Branch Guide (`kernel_realme_RMX2020-qassa`)
- `qassa-Q` — Linux `4.14.307-Helios-G70` (RMUI 1.0, Android 10 / keepQASSA `Q`)
- `helios-4.14.336-rmui1` *(this branch)* — Linux `4.14.336-Helios-G70` (RMUI 1.0, Android 10 & Android 12+ RMUI 1.0 ROMs)
- `helios-4.14.336-rmui2` — Linux `4.14.336-Helios-G70` (RMUI 2.0, Android 12 / 13 / 14 / 15 RMUI 2.0 ROMs)

---

## Changelog & Summary of Changes

### 1. Upstream Linux `4.14.307` → `4.14.336` LTS Upgrade (RMUI 1.0)
- Merged official upstream Linux `4.14.336` LTS (29 point releases of security and stability fixes above `4.14.307`) onto the RMUI 1.0 (`Q`) MediaTek Helio G70 driver base, preserving 100% Android 10 RMUI 1.0 hardware/Wi-Fi/camera/sensor compatibility.
- Enabled Android 12+ kernel features alongside Android 10 requirements: `CONFIG_BPF_JIT=y`, `CONFIG_BPF_JIT_ALWAYS_ON=y`, `CONFIG_NET_ACT_BPF=y`, `CONFIG_USERFAULTFD=y`, `CONFIG_PSI=y`, `CONFIG_MEMCG=y`, `CONFIG_CGROUP_FREEZER=y`, `CONFIG_CGROUP_BPF=y`, `CONFIG_FUSE_FS=y`, while preserving `CONFIG_SDCARD_FS=y`, `CONFIG_ANDROID_BINDER_DEVICES="binder,hwbinder,vndbinder"`, and `# CONFIG_WLAN_DRV_BUILD_IN is not set` for RMUI 1.0.
- Clean localversion `CONFIG_LOCALVERSION="-Helios-G70"` with `CONFIG_LOCALVERSION_AUTO` disabled.

### 2. Play Integrity / Bootloader Spoofing (`fs/proc/cmdline.c`)
- Clean gnu89 `/proc/cmdline` spoof reporting `verifiedbootstate=green`, `veritymode=enforcing`, `vbmeta.device_state=locked`, `flash.locked=1`, and `warranty_bit=0` without mutating internal `saved_command_line`.

### 3. KernelSU-Next Integration (`legacy` HEAD, commit `aff55cb16`, UAPI v7)
- Integrated `drivers/kernelsu/` (pinned version `33355` / `v3.4.2-legacy`, standalone `include/uapi/*.h` headers, Linux `< 4.16` `__poll_t`/`EPOLL*` shim, `<linux/delay.h>` in `selinux_hide.c`, `ksu_vfs_read_hook` disarm in `ksud_integration.c`).
- Manual hooks & stealth hooks (`kernel/reboot.c`, `fs/exec.c`, `fs/open.c`, `fs/read_write.c`, `fs/stat.c`, `drivers/input/input.c`, `security/selinux/hooks.c`, `security/selinux/avc.c`).
- Pre-applied Linux 4.14 backports (`path_umount`, `seccomp.filter_count`, `selinux_inode`/`selinux_cred`, exported `policy_rwlock`).
