# Kernel Source for Realme C3 / Narzo 10A (`RMX2020`) — Helios-G70 (Linux `4.14.336`, RMUI 2.0)

<p align="center">
  <img src="https://fdn2.gsmarena.com/vv/pics/realme/realme-c3-2020-1.jpg" alt="Realme C3 Frozen Blue (RMX2020)" width="220" />
  &nbsp;&nbsp;
  <img src="https://fdn2.gsmarena.com/vv/pics/realme/realme-c3-2020-2.jpg" alt="Realme C3 Blazing Red (RMX2020)" width="220" />
</p>

- **Device:** Realme C3 / Narzo 10A (`RMX2020` / `RMX2027`, MediaTek Helio G70 / MT6768)
- **Kernel Version:** Linux `4.14.336-Helios-G70` (Final Official Linux 4.14 LTS / `android-4.14-stable`)
- **Vendor Compatibility:** **Realme UI 2.0 (RMUI 2.0)** — Android 12 / 12L / 13 / 14 / 15
- **Root Solution:** KernelSU-Next `legacy` (commit `aff55cb16`, UAPI v7 / Manager `v3.4.2` `33355`)
- **Toolchain:** Pure LLVM (`LLVM=1`, AOSP Clang)
- **Tree Path:** `kernel/realme/RMX2020`

## Branch Guide (`kernel_realme_RMX2020-qassa`)
- `qassa-Q` — Linux `4.14.307-Helios-G70` (RMUI 1.0, Android 10 / keepQASSA `Q`)
- `helios-4.14.336-rmui1` — Linux `4.14.336-Helios-G70` (RMUI 1.0, Android 10 & Android 12+ RMUI 1.0 ROMs)
- `helios-4.14.336-rmui2` *(this branch)* — Linux `4.14.336-Helios-G70` (RMUI 2.0, Android 12 / 13 / 14 / 15 RMUI 2.0 ROMs)

---

## Changelog & Summary of Changes

### 1. Linux `4.14.336` LTS & Android 12–15 Support (RMUI 2.0)
- Built on the final official Linux `4.14.336` LTS (`android-4.14-stable`) with RMUI 2.0 MediaTek Helio G70 (`MT6768`) drivers (`drivers/soc/oplus`, built-in `gen4m` WLAN).
- Full Android 12 / 13 / 14 / 15 kernel feature set: eBPF + BTF (`BPF_JIT_ALWAYS_ON`, `cgroup-bpf`, `sys_bind`/`sys_connect`/`sys_sendmsg` hooks, `devmap`), BinderFS + legacy binder nodes, FUSE Passthrough, `userfaultfd` (`UFFDIO_CONTINUE` / minor fault / `UFFD_USER_MODE_ONLY`), and `mremap` (`MREMAP_DONTUNMAP`, `HAVE_MOVE_PUD`) backports.
- Clean localversion `CONFIG_LOCALVERSION="-Helios-G70"` with `CONFIG_LOCALVERSION_AUTO` disabled.

### 2. Play Integrity / Bootloader Spoofing (`fs/proc/cmdline.c`)
- Clean gnu89 `/proc/cmdline` spoof reporting `verifiedbootstate=green`, `veritymode=enforcing`, `vbmeta.device_state=locked`, `flash.locked=1`, and `warranty_bit=0` without mutating internal `saved_command_line`.

### 3. KernelSU-Next Integration (`legacy` HEAD, commit `aff55cb16`, UAPI v7)
- Integrated `drivers/kernelsu/` (pinned version `33355` / `v3.4.2-legacy`, standalone `include/uapi/*.h` headers, Linux `< 4.16` `__poll_t`/`EPOLL*` shim, `<linux/delay.h>` in `selinux_hide.c`, `ksu_vfs_read_hook` disarm in `ksud_integration.c`).
- Manual hooks & stealth hooks (`kernel/reboot.c`, `fs/exec.c`, `fs/open.c`, `fs/read_write.c`, `fs/stat.c`, `drivers/input/input.c`, `security/selinux/hooks.c`, `security/selinux/avc.c`).
- Pre-applied Linux 4.14 backports (`path_umount`, `seccomp.filter_count`, `selinux_inode`/`selinux_cred`; uses `selinux_state.ss->policy_rwlock` automatically via `KSU_COMPAT_USE_SELINUX_STATE`).
