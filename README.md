# Kernel Source for Realme C3 / Narzo 10A (`RMX2020`) — Linux `4.14.307` + KernelSU-Next

<p align="center">
  <img src="https://fdn2.gsmarena.com/vv/pics/realme/realme-c3-2020-1.jpg" alt="Realme C3 Frozen Blue (RMX2020)" width="220" />
  &nbsp;&nbsp;
  <img src="https://fdn2.gsmarena.com/vv/pics/realme/realme-c3-2020-2.jpg" alt="Realme C3 Blazing Red (RMX2020)" width="220" />
</p>

- **Device:** Realme C3 / Narzo 10A (`RMX2020`, MediaTek Helio G70 / MT6768)
- **Kernel Base:** Linux `4.14.307` (`unmark17/kernel_realme_RMX2020` branch `Q`)
- **Root Solution:** KernelSU-Next `legacy` (commit `aff55cb16`, UAPI v7 / Manager `v3.4.2` `33355`)
- **Target ROM:** keepQASSA Android 10 (`Q`)
- **Tree Path:** `kernel/realme/RMX2020`

## Companion Repositories
- **Device Tree:** [unmark17/device_realme_RMX2020-qassa](https://github.com/unmark17/device_realme_RMX2020-qassa) (`qassa-Q`)
- **Vendor Blobs:** [unmark17/vendor_realme_RMX2020-qassa](https://github.com/unmark17/vendor_realme_RMX2020-qassa) (`qassa-Q`)

---

## Changelog & Summary of Changes

### 1. Defconfig & Android 10 Compatibility (`arch/arm64/configs/RMX2020_defconfig`)
- Disabled `# CONFIG_COMPAT_VDSO is not set` (enables inline compilation without `CROSS_COMPILE_ARM32`) and enabled `CONFIG_SECTION_MISMATCH_WARN_ONLY=y`.
- Enabled mandatory Android 10 `android-base.config` options: `CONFIG_PM_AUTOSLEEP`, `CONFIG_NAMESPACES` (`UTS_NS`, `IPC_NS`, `PID_NS`, `NET_NS`), `CONFIG_TMPFS_POSIX_ACL`, `CONFIG_TMPFS_XATTR`, `CONFIG_TASK_DELAY_ACCT`, `CONFIG_INET_AH`, `CONFIG_INET6_AH`, `CONFIG_INET_IPCOMP`, `CONFIG_INET_XFRM_TUNNEL`, `CONFIG_IP_NF_MATCH_AH`, and `CONFIG_IP_NF_MATCH_RPFILTER`.
- Enabled `CONFIG_KSU=y` and `CONFIG_KSU_MANUAL_HOOK=y` (with `# CONFIG_KPROBES is not set`).

### 2. Play Integrity / Bootloader Spoofing (`fs/proc/cmdline.c`)
- Applied a clean gnu89 patch on `/proc/cmdline` output to spoof unlocked bootloader flags as `verifiedbootstate=green`, `veritymode=enforcing`, `vbmeta.device_state=locked`, `flash.locked=1`, and `warranty_bit=0` without mutating internal `saved_command_line`.

### 3. KernelSU-Next Integration (`legacy` HEAD, commit `aff55cb16`, UAPI v7)
- Integrated KernelSU-Next under `drivers/kernelsu/` (including 6 standalone `include/uapi/*.h` headers with no symlinks) and wired it into `drivers/Kconfig` and `drivers/Makefile`.
- Linux 4.14.307 & non-git build compatibility fixes:
  - `drivers/kernelsu/Kbuild`: pinned default fallback version to `33355` / `v3.4.2-legacy` (fully compatible with KernelSU-Next Manager `v3.4.2` UAPI 7).
  - `drivers/kernelsu/policy/uid_policy.c`: added `< 4.16` compatibility shims for `__poll_t`, `EPOLLIN`, and `EPOLLRDNORM`.
  - `drivers/kernelsu/feature/selinux_hide.c`: added `#include <linux/delay.h>` for `msleep()`.
  - `drivers/kernelsu/runtime/ksud_integration.c`: disarmed `ksu_vfs_read_hook` alongside `ksu_init_rc_hook` once `init.rc` completes loading.
- Manual hooks & stealth hooks:
  - `kernel/reboot.c`: `ksu_handle_sys_reboot`
  - `fs/exec.c`: `ksu_handle_execveat_ksud` + `ksu_handle_execveat_sucompat`
  - `fs/open.c`: `ksu_handle_faccessat`
  - `fs/read_write.c`: `ksu_handle_vfs_read`
  - `fs/stat.c`: `ksu_handle_stat`, `ksu_handle_newfstat_ret`, `ksu_handle_fstat64_ret`
  - `drivers/input/input.c`: `ksu_handle_input_handle_event`
  - `security/selinux/hooks.c`: `is_ksu_transition` in `check_nnp_nosuid` (allows `/data/adb/ksud` execution on `nosuid` `/data` partition)
  - `security/selinux/avc.c`: `ksu_handle_slow_avc_audit` (AVC spoofing)
- Pre-applied Linux 4.14 backports (prevents `Kbuild` from modifying `srctree` during compilation):
  - `fs/namespace.c` & `fs/internal.h`: `can_umount()` & `path_umount()`.
  - `include/linux/seccomp.h`: `atomic_t filter_count` + `#include <linux/atomic.h>`.
  - `security/selinux/include/objsec.h`, `hooks.c`, `selinuxfs.c`, `xfrm.c`: `selinux_inode()` & `selinux_cred()` helpers.
  - `security/selinux/ss/services.c`: exported `policy_rwlock` under `CONFIG_KSU=y` to avoid `GFP_KERNEL` allocation inside `stop_machine()`.
- All added and modified files use Unix `LF` line endings.
