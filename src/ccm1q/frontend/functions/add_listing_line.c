#include "compiler_abi.h"
#include "ir_action_codes.h"
extern int current_block;
extern int last_listing_line_number;
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int last_action_kind;
SdsAction *__cdecl add_listing_line(unsigned int line_number);

SdsAction *__cdecl add_listing_line(unsigned int line_number)
{
  if ( last_action_kind == 9 )
  {
    if ( line_number > last_listing_line_number )
    {
      SdsAction *tail_action = *(SdsAction **)(current_block + 20);
      tail_action->previous->payload = line_number;
      last_listing_line_number = line_number;
    }
     

    return 0;
  }

  SdsAction *listing_action;
  alloc_action(&listing_action);
  listing_action->kind = SDS_ACTION_LISTING_LINES;
  listing_action->payload = line_number;
  insert_action_before_tail((unsigned int *)current_block, (int)listing_action, 0);
  last_listing_line_number = line_number;
  return listing_action;
}
