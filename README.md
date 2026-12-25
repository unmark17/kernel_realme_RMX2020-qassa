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
- **Maintainer:** Abidin
- **Tree Path:** `kernel/realme/RMX2020`

## Companion Repositories
- **Device Tree:** [unmark17/device_realme_RMX2020-qassa](https://github.com/unmark17/device_realme_RMX2020-qassa) (`qassa-Q`)
- **Vendor Blobs:** [unmark17/vendor_realme_RMX2020-qassa](https://github.com/unmark17/vendor_realme_RMX2020-qassa) (`qassa-Q`)

---

## Changelog & Ringkasan Perubahan

### 1. Defconfig & Kompatibilitas Android 10 (`arch/arm64/configs/RMX2020_defconfig`)
- Menonaktifkan `# CONFIG_COMPAT_VDSO is not set` (kompilasi inline tanpa `CROSS_COMPILE_ARM32`) dan mengaktifkan `CONFIG_SECTION_MISMATCH_WARN_ONLY=y`.
- Menambahkan konfigurasi wajib `android-base.config` Android 10: `CONFIG_PM_AUTOSLEEP`, `CONFIG_NAMESPACES` (`UTS_NS`, `IPC_NS`, `PID_NS`, `NET_NS`), `CONFIG_TMPFS_POSIX_ACL`, `CONFIG_TMPFS_XATTR`, `CONFIG_TASK_DELAY_ACCT`, `CONFIG_INET_AH`, `CONFIG_INET6_AH`, `CONFIG_INET_IPCOMP`, `CONFIG_INET_XFRM_TUNNEL`, `CONFIG_IP_NF_MATCH_AH`, `CONFIG_IP_NF_MATCH_RPFILTER`.
- Mengaktifkan `CONFIG_KSU=y` dan `CONFIG_KSU_MANUAL_HOOK=y` (dengan `# CONFIG_KPROBES is not set`).

### 2. Play Integrity / Bootloader Spoofing (`fs/proc/cmdline.c`)
- Patch bersih gnu89 pada output `/proc/cmdline` untuk menyamarkan flag bootloader terbuka menjadi `verifiedbootstate=green`, `veritymode=enforcing`, `vbmeta.device_state=locked`, `flash.locked=1`, `warranty_bit=0` tanpa mengubah `saved_command_line` internal kernel.

### 3. Integrasi KernelSU-Next (`legacy` HEAD, commit `aff55cb16`, UAPI v7)
- Memasang driver KernelSU-Next di `drivers/kernelsu/` (termasuk 6 header asli `include/uapi/*.h` tanpa symlink) dan mendaftarkannya di `drivers/Kconfig` serta `drivers/Makefile`.
- Penyesuaian khusus Linux 4.14.307 & non-git build:
  - `drivers/kernelsu/Kbuild`: pin versi default ke `33355` / `v3.4.2-legacy` (kompatibel penuh dengan KernelSU-Next Manager `v3.4.2` UAPI 7).
  - `drivers/kernelsu/policy/uid_policy.c`: menambahkan compat shim `< 4.16` untuk `__poll_t`, `EPOLLIN`, dan `EPOLLRDNORM`.
  - `drivers/kernelsu/feature/selinux_hide.c`: menambahkan `#include <linux/delay.h>` untuk `msleep()`.
  - `drivers/kernelsu/runtime/ksud_integration.c`: mematikan `ksu_vfs_read_hook` bersamaan dengan `ksu_init_rc_hook` setelah `init.rc` dimuat.
- Manual hooks & stealth hooks:
  - `kernel/reboot.c`: `ksu_handle_sys_reboot`
  - `fs/exec.c`: `ksu_handle_execveat_ksud` + `ksu_handle_execveat_sucompat`
  - `fs/open.c`: `ksu_handle_faccessat`
  - `fs/read_write.c`: `ksu_handle_vfs_read`
  - `fs/stat.c`: `ksu_handle_stat`, `ksu_handle_newfstat_ret`, `ksu_handle_fstat64_ret`
  - `drivers/input/input.c`: `ksu_handle_input_handle_event`
  - `security/selinux/hooks.c`: `is_ksu_transition` di `check_nnp_nosuid` (untuk eksekusi `/data/adb/ksud` pada partisi `/data` `nosuid`)
  - `security/selinux/avc.c`: `ksu_handle_slow_avc_audit` (AVC spoofing)
- Pre-applied Linux 4.14 backports (agar `Kbuild` tidak memodifikasi `srctree` saat compile):
  - `fs/namespace.c` & `fs/internal.h`: `can_umount()` & `path_umount()`.
  - `include/linux/seccomp.h`: `atomic_t filter_count` + `#include <linux/atomic.h>`.
  - `security/selinux/include/objsec.h`, `hooks.c`, `selinuxfs.c`, `xfrm.c`: helper `selinux_inode()` & `selinux_cred()`.
  - `security/selinux/ss/services.c`: export `policy_rwlock` saat `CONFIG_KSU=y` untuk menghindari `GFP_KERNEL` di dalam `stop_machine()`.
- Seluruh file yang dimodifikasi & ditambahkan menggunakan Unix `LF`.
