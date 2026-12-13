#include "compiler_abi.h"
#include "source_listing.h"
extern void __cdecl __noreturn rt_quick_exit(int status);
extern int __cdecl close_stream_slot(FILE **);
extern FILE *source_listing_stream;
extern int listing_stack;
extern int listing_saved_position;
extern int listing_last_line;
extern void __cdecl lib_free(void *Block);
void pop_source_listing();

void pop_source_listing()
{
  CcmListingFrame *frame;

  close_stream_slot(&source_listing_stream);
   

  if ( !listing_stack )
    rt_quick_exit(5);
  frame = (CcmListingFrame *)listing_stack;
  listing_saved_position = frame->saved_position;
  listing_last_line = frame->last_line;
  listing_stack = frame->previous;
  lib_free(frame);
}
