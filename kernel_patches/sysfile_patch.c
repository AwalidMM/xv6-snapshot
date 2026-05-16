// sysfile_patch.c
// New system-call wrappers to be appended to kernel/sysfile.c.
// They are the bridge between userland (which calls snapshot()/restore()
// via the trap interface) and the kernel implementation in snapshot.c.
//
// Convention in xv6:
//   - argstr() / argint() extract syscall arguments from the trapframe.
//   - copyout() moves bytes from kernel space back to the user.

#include "snapshot.h"

// int snapshot(const char *name);
// Returns the new snapshot id (>=1) on success, -1 on error.
uint64
sys_snapshot(void)
{
  char name[SNAP_NAMELEN];

  // Fetch the string argument; argstr returns the length or -1.
  if(argstr(0, name, SNAP_NAMELEN) < 0)
    return -1;

  return snap_create(name);
}

// int restore(int id);
// Returns 0 on success, -1 on error.
uint64
sys_restore(void)
{
  int id;
  argint(0, &id);              // xv6-2025 argint returns void
  return snap_restore(id);
}

// int lssnap(struct snapinfo *out, int max);
// Userland passes a buffer; kernel fills it and returns the count.
uint64
sys_lssnap(void)
{
  uint64 uaddr;                // userland pointer
  int max;
  struct snapinfo tmp[MAXSNAPS];

  argaddr(0, &uaddr);
  argint(1, &max);
  if(max > MAXSNAPS) max = MAXSNAPS;

  int n = snap_list(tmp, max);

  // Copy the filled records out to the user's address space.
  if(copyout(myproc()->pagetable, uaddr,
             (char *)tmp, n * sizeof(struct snapinfo)) < 0)
    return -1;

  return n;
}
