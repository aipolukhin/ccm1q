#include "compiler_abi.h"
extern int registers_taken;
extern int allocation_size;
extern long long __cdecl avail_asn(void *selection_bitmap, int reset_event_flags);
extern int __cdecl backend_type_class(SdsTypeHeader *type_header);
extern int __cdecl allocate_rule_register(char, int, char *Source);
extern int __cdecl ccm_template_error(char *Source);
extern char str_alloc_reg_scope_not_auto[];
extern int __cdecl record_allocation(int, char, int);
extern int __cdecl mark_register_lives(int, int);
int __cdecl alloc_reg_scope(int variable);

int __cdecl alloc_reg_scope(int variable)
{
  char type_class;
  int chosen_register;

  if ( !*(unsigned int *)(*(unsigned int *)(variable + 44) + 20) )
    return 0;
  CCM1Q_SPLIT_U64(
    registers_taken,
    allocation_size,
    avail_asn((void *)*(unsigned int *)(*(unsigned int *)(variable + 44) + 16), 1));
  type_class = backend_type_class((SdsTypeHeader *)(variable + 24));
  chosen_register = allocate_rule_register(type_class, -1, 0);
  if ( chosen_register == -1 )
    return 0;
  if ( *(unsigned char *)(variable + 20) != 96 )
    ccm_template_error(str_alloc_reg_scope_not_auto);
  *(unsigned char *)(variable + 20) = 97;
  *(unsigned int *)(variable + 4) = chosen_register;
  record_allocation(0, 97, chosen_register);
  mark_register_lives(0, chosen_register);
  return 1;
}
