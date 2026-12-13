#include "compiler_abi.h"
extern int last_listing_line_number;
int __cdecl save_action_context(int block, unsigned int *saved_context);

int __cdecl save_action_context(int block, unsigned int *saved_context)
{
  int line_number;

  saved_context[1] = block;
  saved_context[2] = *(unsigned int *)(block + 20);
  line_number = last_listing_line_number;
  *saved_context = last_listing_line_number;
  return line_number;
}
