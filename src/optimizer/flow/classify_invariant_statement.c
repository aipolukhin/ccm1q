#include "compiler_abi.h"
#include "flow_lists.h"
#include "ir_action_codes.h"

enum SdsInvariantState classify_invariant_statement(const SdsSourceStatement *statement,
                                                      const SdsSourceUseRecord *uses)
{
  enum SdsInvariantState state;
  int counted;
  enum SdsInvariantState candidate_state;

  const SdsSourceFlowBlock *block = statement->owner_block;
  counted = 0;
  candidate_state = SDS_INVARIANT_CANDIDATE;
  if ( !uses )
    candidate_state = SDS_INVARIANT_FIXED;
  if ( !statement->next && block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
    return SDS_INVARIANT_FIXED;
  while ( uses )
  {
    if ( uses->alias_class )
      return SDS_INVARIANT_FIXED;
    if ( uses->owner_identity )
    {
      counted += uses->definition_count;
      if ( counted > 1 || uses->definition_count && uses->use_count )
        return SDS_INVARIANT_FIXED;
      if ( uses->use_count )
      {
        state = classify_reaching_definitions(statement, uses->owner_identity);
        if ( state == SDS_INVARIANT_WAITING )
        {
          candidate_state = SDS_INVARIANT_WAITING;
        }
        else if ( state == SDS_INVARIANT_FIXED )
        {
          return SDS_INVARIANT_FIXED;
        }
      }
    }
    uses = uses->next;
  }
  if ( counted )
    return candidate_state;
  else
    return SDS_INVARIANT_FIXED;
}
