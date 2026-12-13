#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_restore_action_context[];
extern int last_action_kind;
extern int last_listing_line_number;
int __cdecl restore_action_context(int block, int *saved_context);

int __cdecl restore_action_context(int block, int *saved_context)
{
  int line_number;
  int saved_tail;

  if ( saved_context[1] != block )
    ccm_template_error(str_restore_action_context);
  saved_tail = saved_context[2];
  *(unsigned int *)(block + 20) = saved_tail;
  if ( saved_tail )
  {
    *(unsigned int *)saved_tail = 0;
    last_action_kind = *(unsigned char *)(saved_tail + 21);
  }
  else
  {
    *(unsigned int *)(block + 16) = 0;
    last_action_kind = 0;
  }
  line_number = *saved_context;
  last_listing_line_number = *saved_context;
  return line_number;
}
