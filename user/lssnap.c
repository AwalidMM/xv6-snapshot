// user/lssnap.c
// Userland command:  lssnap
// Lists every currently-stored snapshot: id, label, ticks, size.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/snapshot.h"   // for struct snapinfo & MAXSNAPS
#include "user/user.h"

int
main(void)
{
  struct snapinfo info[MAXSNAPS];
  int n = lssnap(info, MAXSNAPS);

  if(n <= 0){
    printf("no snapshots\n");
    exit(0);
  }

  printf("ID  TICKS    BLOCKS   LABEL\n");
  for(int i = 0; i < n; i++){
    printf("%d   %d      %d       %s\n",
           info[i].id, info[i].ticks_created,
           info[i].nblocks, info[i].name);
  }
  exit(0);
}
