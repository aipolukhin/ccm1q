/* 00403013 alloc_reg_scope (BINARY_PREFIX: strings alloc_reg_scope - ...) */
#include "ccm1q_raw.h"
extern int registers_taken __asm__("DAT_004bdc24");
extern int allocation_size __asm__("DAT_004bdc20");
extern __int64 __cdecl avail_asn(void *selection_bitmap, int reset_event_flags) __asm__("FUN_00406726");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern int __cdecl allocate_rule_register(char, int, char *Source) __asm__("FUN_004340d0");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_alloc_reg_scope_not_auto[] __asm__("s_alloc_reg_scope_-_not_auto_004a149c");
extern int __cdecl record_allocation(int, char, int) __asm__("FUN_00402b7c");
extern int __cdecl mark_register_lives(int, int) __asm__("FUN_0040696f");
int __cdecl alloc_reg_scope(int variable) __asm__("FUN_00403013");

int __cdecl alloc_reg_scope(int variable)
{
  char type_class; // al
  int chosen_register; // [esp+Ch] [ebp-8h]

  if ( !*(_DWORD *)(*(_DWORD *)(variable + 44) + 20) )
    return 0;
  __SET_PAIR__(
    registers_taken,
    allocation_size,
    avail_asn((void *)*(_DWORD *)(*(_DWORD *)(variable + 44) + 16), 1));
  type_class = backend_type_class((SdsTypeHeaderCandidate *)(variable + 24));
  chosen_register = allocate_rule_register(type_class, -1, nullptr);
  if ( chosen_register == -1 )
    return 0;
  if ( *(_BYTE *)(variable + 20) != 96 )
    ccm_template_error(str_alloc_reg_scope_not_auto);
  *(_BYTE *)(variable + 20) = 97;
  *(_DWORD *)(variable + 4) = chosen_register;
  record_allocation(0, 97, chosen_register);
  mark_register_lives(0, chosen_register);
  return 1;
}
