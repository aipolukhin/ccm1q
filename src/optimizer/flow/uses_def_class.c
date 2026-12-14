#include "compiler_abi.h"
#include "ir_action_codes.h"

unsigned int scan_defs(int, int);
int uses_def_class(int statement_record, int *use_list_address)
{
  int scan_value;
  int counted;
  int def_class;

  const SdsSourceStatement *statement = (const SdsSourceStatement *)statement_record;
  const SdsSourceFlowBlock *block = statement->owner_block;
  const SdsSourceUseRecord *use_list = (const SdsSourceUseRecord *)use_list_address;
  counted = 0;
  def_class = 2;
  if ( !use_list )
    def_class = 3;
  if ( !statement->next && block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION )
    return 3;
  while ( use_list )
  {
    if ( use_list->alias_class )
      return 3;
    if ( use_list->owner_identity )
    {
      counted += use_list->definition_count;
      if ( counted > 1 || use_list->definition_count && use_list->use_count )
        return 3;
      if ( use_list->use_count )
      {
        scan_value = scan_defs(statement_record, (int)use_list->owner_identity);
        if ( scan_value == 1 )
        {
          def_class = 1;
        }
        else if ( scan_value == 3 )
        {
          return 3;
        }
      }
    }
    use_list = use_list->next;
  }
  if ( counted )
    return def_class;
  else
    return 3;
}
