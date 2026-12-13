#include "compiler_abi.h"
extern int __cdecl close_stream_slot(FILE **);
extern FILE *listing_stream;
int close_listing_output(void);

int close_listing_output(void)
{
  return close_stream_slot(&listing_stream);
}
