#include "compiler_abi.h"
#include "ir_action_codes.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern int __cdecl ccm_template_error(char *Source);
extern char str_bb_aopen[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern SdsAction **__cdecl alloc_action(SdsAction **output);
extern unsigned int __cdecl allocate_action_bytes(unsigned int *, signed int);
extern int __cdecl insert_action_before_tail(unsigned int *, int, unsigned short);
extern int current_block;
SdsAction *__cdecl bb_aopen(char *text);

SdsAction *__cdecl bb_aopen(char *text)
{
  SdsAction *action;
  signed int text_size;
  SdsAction *output;
  char text_copy[1028];

  text_size = lib_strlen(text) + 1;
  if ( text_size > 1026 )
    ccm_template_error(str_bb_aopen);
  lib_strcpy(text_copy, text);
  alloc_action(&output);
  action = output;
  output->kind = SDS_ACTION_LISTING_OPEN;
  allocate_action_bytes(&action->payload, text_size);
  lib_strcpy((char *)action->payload, text_copy);
  insert_action_before_tail((unsigned int *)current_block, (int)output, 0);
  return output;
}
