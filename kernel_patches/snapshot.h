// snapshot.h
// Header file for the File System Snapshot & Restore subsystem.
// This file declares the in-memory data structures and the public
// kernel API used by sys_snapshot() and sys_restore() in sysfile.c.
//
// Design idea:
//   - We reserve a fixed region at the END of the xv6 disk image
//     to hold up to MAXSNAPS snapshots.
//   - Each snapshot is a full copy of the file-system metadata
//     and data blocks (superblock-described region) at the moment
//     the snapshot was taken.
//   - A small "snapshot table" lives at a known block (SNAPTABLE_BLOCK)
//     and records, for each slot, whether it is in use, its creation
//     tick, and the starting block where its image begins.
//
// NOTE: xv6 is written in C (not C++). The course requires the project
// to be implemented on xv6, so we use plain C here.

#ifndef _SNAPSHOT_H_
#define _SNAPSHOT_H_

// Maximum number of concurrent snapshots that can be stored on disk.
// Kept small (4) because xv6's default disk image (fs.img) is small.
#define MAXSNAPS        4

// A magic number written into every valid snapshot slot. We use it
// during boot/scan to detect corrupt or uninitialized slots.
#define SNAP_MAGIC      0x534E4150  // ASCII "SNAP"

// Maximum number of characters in a snapshot's human-readable label.
#define SNAP_NAMELEN    28

// On-disk record describing one snapshot slot.
// sizeof(struct snapinfo) must divide BSIZE (1024) so several records
// fit in a single block; here we pad it to 64 bytes.
struct snapinfo {
  uint magic;                 // SNAP_MAGIC if this slot is valid, 0 otherwise
  uint id;                    // 1..MAXSNAPS  (0 means empty)
  uint start_block;           // first block on disk that stores this snapshot's image
  uint nblocks;               // number of blocks copied for this snapshot
  uint ticks_created;         // value of `ticks` global at creation time
  char name[SNAP_NAMELEN];    // user-supplied label, NUL-terminated
};

// On-disk snapshot table: a single block containing MAXSNAPS records.
struct snaptable {
  struct snapinfo s[MAXSNAPS];
};

// Public kernel API (called from syscall layer):
int  snap_create(char *name);     // returns new snapshot id or -1
int  snap_restore(int id);        // 0 on success, -1 on failure
int  snap_list(struct snapinfo *out, int max);  // copies up to `max` records to caller

#endif // _SNAPSHOT_H_
