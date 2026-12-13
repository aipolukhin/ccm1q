#include "compiler_abi.h"
#include "symbol_kinds.h"
extern int nominal_record_unflagged(void);
extern SdsSymbol *cxx_current_class;
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *, char)
;
extern int __cdecl ccm_find_internal_symbol(char);
int __cdecl cxx_tag_conflicts_with_typedef(void);

int __cdecl cxx_tag_conflicts_with_typedef(void)
{
  const SdsSymbol *record;
  if (nominal_record_unflagged())
    record = cxx_find_nested_tag(cxx_current_class, 0);
  else
    record = (SdsSymbol *)ccm_find_internal_symbol(4);
  return record && record->record_class == SDS_SYMBOL_TYPEDEF;
}
