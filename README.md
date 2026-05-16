# File System Snapshot & Restore — xv6 Project

A timeshift-like snapshot & restore subsystem for **xv6-riscv (xv6-labs-2025)**.

## Contents
```
kernel_patches/   New kernel files + diffs to existing kernel files
  snapshot.h          Public header (structs, magic, API)
  snapshot.c          Snapshot engine (snap_create / snap_restore / snap_list)
  bio_patch.c         binval_all() — append to kernel/bio.c
  sysfile_patch.c     sys_snapshot / sys_restore / sys_lssnap wrappers
  syscall_patch.txt   Step-by-step registration diff (syscall.h/.c/.pl, user.h, Makefile, mkfs.c)
user/             Three userland command-line tools
  snapshot.c          `snapshot <label>`
  restore.c           `restore <id>`
  lssnap.c            `lssnap`
scripts/
  test_snapshot.sh    Demo test session (paste inside xv6 shell)
docs/
  FileSystem_Snapshot_Restore_Documentation.pdf
                      17-page PDF: line-by-line explanation + rubric mapping
README.md         This file
```

## Build (Ubuntu)
```bash
sudo apt-get install -y git build-essential gdb-multiarch \
    qemu-system-misc gcc-riscv64-unknown-elf binutils-riscv64-unknown-elf
git clone https://github.com/mit-pdos/xv6-labs-2025.git
cd xv6-labs-2025
# 1. Copy kernel_patches/snapshot.{h,c} into kernel/
# 2. Append bio_patch.c into kernel/bio.c, add prototype to kernel/defs.h
# 3. Append sysfile_patch.c into kernel/sysfile.c
# 4. Apply syscall_patch.txt to syscall.h/.c, usys.pl, user.h, Makefile, mkfs/mkfs.c
# 5. Copy user/*.c into user/
make qemu
```

## Demo (inside qemu shell)
```
$ echo "v1" > a.txt
$ snapshot v1
$ echo "v2" > a.txt
$ rm a.txt
$ restore 1
$ cat a.txt        # prints v1
$ lssnap
```

## Why C and not C++
xv6 is written in pure C; its kernel build does not link a C++ runtime. The
course requires the project to run on xv6, so C is the only viable choice.

See the PDF for the complete line-by-line walkthrough mapped to the
10/40/30/20% grading rubric.
# xv6-snapshot
