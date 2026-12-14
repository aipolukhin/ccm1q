#include "compiler_abi.h"
#include "source_listing.h"

void lib_free(void *Block);
extern int listing_stack;
int close_stream_slot(FILE **);
extern FILE *source_listing_stream;
extern char source_listing_open;
void clear_source_name_hook(void);
void release_source_stacks(int reserved)
{
  void *listing_cell;
  CcmIncludeEntry *include_cell;

  while ( include_stack )
  {
    include_cell = include_stack;
    include_stack = include_cell->previous;
    lib_free(include_cell);
  }
  while ( listing_stack )
  {
    listing_cell = (void *)listing_stack;
    listing_stack = *(unsigned int *)listing_stack;
    lib_free(listing_cell);
  }
  close_stream_slot(&source_listing_stream);
  source_listing_open = 0;
  clear_source_name_hook();
}
