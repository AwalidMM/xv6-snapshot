#!/bin/sh
# scripts/test_snapshot.sh
# A demo session you can paste into the xv6 shell after `make qemu`.
# Lines beginning with $ are commands; the rest is expected output.
#
# $ echo "hello version 1" > greet.txt
# $ snapshot v1
# snapshot created: id=1 label=v1
#
# $ echo "hello version 2 -- modified" > greet.txt
# $ cat greet.txt
# hello version 2 -- modified
#
# $ snapshot v2
# snapshot created: id=2 label=v2
#
# $ rm greet.txt
# $ ls greet.txt              # should fail
# ls: cannot open greet.txt
#
# $ restore 1
# restored snapshot 1 -- re-run any open shells
# $ cat greet.txt
# hello version 1
#
# $ restore 2
# $ cat greet.txt
# hello version 2 -- modified
#
# $ lssnap
# ID  TICKS    BLOCKS   LABEL
# 1   123      2000     v1
# 2   456      2000     v2
echo "Run the commands above interactively inside qemu's xv6 shell."
