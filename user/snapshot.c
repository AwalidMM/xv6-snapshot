// user/snapshot.c
// Userland command:  snapshot <label>
// Creates a new file-system snapshot and prints its id.

#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int
main(int argc, char *argv[])
{
  if(argc != 2){
    fprintf(2, "usage: snapshot <label>\n");
    exit(1);
  }

  int id = snapshot(argv[1]);
  if(id < 0){
    fprintf(2, "snapshot: failed (table full?)\n");
    exit(1);
  }

  printf("snapshot created: id=%d label=%s\n", id, argv[1]);
  exit(0);
}
