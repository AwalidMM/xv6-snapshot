// user/restore.c
// Userland command:  restore <id>
// Rolls the file system back to the named snapshot.
// WARNING: any work done since that snapshot is lost.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 2){
    fprintf(2, "usage: restore <id>\n");
    exit(1);
  }

  int id = atoi(argv[1]);
  if(restore(id) < 0){
    fprintf(2, "restore: failed (bad id?)\n");
    exit(1);
  }

  printf("restored snapshot %d -- re-run any open shells\n", id);
  exit(0);
}
