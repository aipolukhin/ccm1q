#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "ir_action_codes.h"
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern size_t __cdecl lib_strlen(const char *Str);
extern unsigned int __cdecl allocate_action_bytes(unsigned int *, size_t);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;

SdsAction *__cdecl add_data_space(
        unsigned int section,
        char export_symbol,
        unsigned int alignment,
        unsigned int size_bytes,
        char *name)
{
  size_t text_length;
  SdsAction *action;
  SdsAction *output;

  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_DATA_SPACE;
  action->payload = section;
  CCM1Q_LOW_U8(action->space_export_word) = export_symbol;
  action->sequence_or_payload = alignment;
  action->space_size = size_bytes;
  text_length = lib_strlen(name);
  allocate_action_bytes(&action->space_name_address, text_length + 1);
  lib_strcpy((char *)action->space_name_address, name);
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
