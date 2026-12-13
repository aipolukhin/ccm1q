#include "compiler_abi.h"
#include "source_listing.h"
extern void __cdecl __noreturn rt_quick_exit(int status);
extern int listing_saved_position;
extern int __cdecl lib_ftell(FILE *Stream);
extern FILE *source_listing_stream;
extern int __cdecl close_stream_slot(FILE **);
extern int __cdecl malloc_or_fatal(size_t Size);
extern int listing_stack;
extern int listing_last_line;
unsigned int *push_source_listing();

unsigned int *push_source_listing()
{
  CcmListingFrame *frame;

   


  if ( !source_listing_stream )
    rt_quick_exit(5);
  listing_saved_position = lib_ftell(source_listing_stream);
  close_stream_slot(&source_listing_stream);
  frame = (CcmListingFrame *)malloc_or_fatal(sizeof(*frame));
  frame->previous = listing_stack;
  frame->saved_position = listing_saved_position;
  frame->last_line = listing_last_line;
  listing_stack = (int)frame;
  listing_last_line = 0;
  listing_saved_position = 0;
  return (unsigned int *)frame;
}
