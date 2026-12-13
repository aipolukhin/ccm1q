#include "compiler_abi.h"
#include "flow_lists.h"

int *first_live_use(unsigned int *);
int ccm_template_error(char *source);
extern char str_live_at_exit[];
extern SdsLoopRecord *current_invariant_loop;
int successor_has_bit(int, unsigned int);

int live_at_exit(unsigned int *live_record)
{
  const SdsSourceUseRecord *use = (const SdsSourceUseRecord *)first_live_use(live_record);
  if ( !use )
    ccm_template_error(str_live_at_exit);
  const SdsSourceScopeOwner *owner = use->owner_identity;
  unsigned int membership_index = owner->membership_index;
  if ( membership_index == (unsigned int)-1 )
    return 1;

  int live = 0;
  SdsLoopRecord *loop = current_invariant_loop;
  if ( loop->entry_flags & SDS_LOOP_MEMBER_HAS_EXIT )
    live = successor_has_bit((int)loop->entry_block, membership_index);
  for ( SdsLoopMembers *exits = loop->members; !live && exits; exits = exits->next )
    for ( unsigned int index = 0; index < exits->count; ++index )
      if ( exits->flags[index] & SDS_LOOP_MEMBER_HAS_EXIT )
        live |= successor_has_bit((int)exits->blocks[index], membership_index);

  return live;
}
