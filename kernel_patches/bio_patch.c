// bio_patch.c
// Helper to be appended to kernel/bio.c.
// After a restore we must invalidate every cached buffer so that the
// next bread() refetches the (just-overwritten) contents from disk.
//
// xv6's bio.c keeps a doubly-linked LRU list `bcache.head` of struct buf.
// Each buf has a `valid` flag: 0 means "needs to be read from disk".
//
// We do NOT try to write anything back: the whole point of restore is
// that the in-memory copies are now wrong.

void
binval_all(void)
{
  acquire(&bcache.lock);
  for(struct buf *b = bcache.head.next; b != &bcache.head; b = b->next){
    b->valid = 0;          // force re-read on next bread()
  }
  release(&bcache.lock);
}
