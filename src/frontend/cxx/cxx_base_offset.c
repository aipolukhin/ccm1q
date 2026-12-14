/* Returns the direct base offset or the virtual base and pointer offsets through the output slots. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"

int cxx_search_base_offset(SdsSymbol *, SdsSymbol *, SdsSymbol *, int *, int *);
unsigned int ccm_function_descriptor(SdsTypeHeader *type_header);
SdsSymbol *cxx_find_virtual_base_member(SdsSymbol *, SdsSymbol *);
extern char str_bcloff[];
int cxx_virtual_base_offset(SdsSymbol *, SdsSymbol *);
SdsSymbol *cxx_find_virtual_base_pointer(SdsSymbol *, SdsSymbol *);
extern char str_bcloff_2[];
int cxx_base_offset(SdsSymbol *derived_class, SdsSymbol *base_record, int *fixed_offset, int *virtual_pointer_offset)
{
  SdsSymbol *base_type;
  int virtual_offset;
  int placed_offset;
  SdsSymbol *virtual_base_member;
  SdsSymbol *base_pointer_member;

  *fixed_offset = -1;
  if ( (base_record->flags & 0x2000000) == 0 )
    return cxx_search_base_offset(derived_class, derived_class, base_record, fixed_offset, virtual_pointer_offset);
  base_type = (SdsSymbol *)ccm_function_descriptor(&base_record->type_header);
  virtual_base_member = cxx_find_virtual_base_member(derived_class, base_type);
  if ( !virtual_base_member )
    report_internal_error(str_bcloff);
  placed_offset = virtual_base_member->payload;
  *fixed_offset = 0;
  if ( virtual_pointer_offset )
  {
    virtual_offset = cxx_virtual_base_offset(derived_class, base_record);
    if ( virtual_offset != -1 )
    {
      *virtual_pointer_offset = virtual_offset;
      return placed_offset;
    }
    base_pointer_member = cxx_find_virtual_base_pointer(derived_class, base_record);
    if ( !base_pointer_member )
      report_internal_error(str_bcloff_2);
    *virtual_pointer_offset = base_pointer_member->payload;
  }
  return placed_offset;
}
