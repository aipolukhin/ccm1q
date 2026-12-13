#include "compiler_abi.h"
extern int include_stack;
extern void __cdecl lib_free(void *Block);
extern int listing_stack;
extern int __cdecl close_stream_slot(FILE **);
extern FILE *source_listing_stream;
extern char source_listing_open;
extern void clear_source_name_hook();
void __cdecl release_source_stacks(int reserved);

void __cdecl release_source_stacks(int reserved)
{
  void *listing_cell;
  void *include_cell;

  while ( include_stack )
  {
    include_cell = (void *)include_stack;
    include_stack = *(unsigned int *)include_stack;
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
