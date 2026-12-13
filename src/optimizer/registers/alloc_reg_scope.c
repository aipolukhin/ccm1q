#include "compiler_abi.h"
#include "flow_lists.h"
#include "symbol_kinds.h"

extern int registers_taken;
extern int allocation_size;
long long avail_asn(void *selection_bitmap, int reset_event_flags);
int backend_type_class(SdsTypeHeader *type_header);
int allocate_rule_register(char, int, char *Source);
int ccm_template_error(char *Source);
extern char str_alloc_reg_scope_not_auto[];
int record_allocation(int, char, int);
int mark_register_lives(int, int);
int alloc_reg_scope(SdsSourceVariableAnalysis *variable)
{
  char type_class;
  int chosen_register;

  const SdsSourceBitmapDescriptor *lifetime = variable->lifetime_descriptor;
  if ( !lifetime->context_count )
    return 0;
  CCM1Q_SPLIT_U64(
    registers_taken,
    allocation_size,
    avail_asn(lifetime->bitmap, 1));
  type_class = backend_type_class(&variable->type_header);
  chosen_register = allocate_rule_register(type_class, -1, 0);
  if ( chosen_register == -1 )
    return 0;
  if ( variable->storage_class != SDS_SYMBOL_FRAME_OBJECT )
    ccm_template_error(str_alloc_reg_scope_not_auto);
  variable->storage_class = SDS_SYMBOL_REGISTER_OBJECT;
  variable->storage_value = chosen_register;
  record_allocation(0, SDS_SYMBOL_REGISTER_OBJECT, chosen_register);
  mark_register_lives(0, chosen_register);
  return 1;
}
