#include "compiler_abi.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern int __cdecl insert_action_before(int, int, unsigned int *, unsigned short);
SdsAction *__cdecl add_svstk_pop(int block, int before_action);

SdsAction *__cdecl add_svstk_pop(int block, int before_action)
{
  SdsAction *output;

  alloc_action(&output);
  output->kind = SDS_ACTION_RESTORE_CODEGEN_CONTEXT;
  insert_action_before(block, before_action, output, 8u);
  return output;
}
