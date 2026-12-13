/* Tests access to a direct base using the current class and function friendship. Optionally emits the inaccessible base diagnostic. */
#include "compiler_abi.h"
extern int __cdecl cxx_has_direct_base_record(SdsSymbol *, SdsSymbol *);
extern SdsSymbol *cxx_current_class;
extern int __cdecl cxx_has_friend_class(SdsTypeDescriptor *, SdsSymbol *);
extern SdsSymbol *current_function_symbol;
extern int __cdecl cxx_has_friend_function(SdsSymbol *, SdsSymbol *);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *);
extern char *__cdecl cxx_class_name_text(SdsSymbol *);
extern char __cdecl report_error_with_text(char *, int);
extern char str_base_class_is_not_accessibl[];
int __cdecl cxx_base_is_inaccessible(SdsSymbol *derived_class, SdsSymbol *base_entry, int diagnose);

int __cdecl cxx_base_is_inaccessible(SdsSymbol *derived_class, SdsSymbol *base_entry, int diagnose)
{
  if ( cxx_has_direct_base_record(base_entry, derived_class)
    && (cxx_current_class == derived_class
     || (cxx_current_class && cxx_has_friend_class((SdsTypeDescriptor *)cxx_current_class, derived_class))
     || (current_function_symbol && cxx_has_friend_function(current_function_symbol, derived_class))) )
  {
    return 0;
  }
  if ( diagnose )
  {
    SdsSymbol *base = (SdsSymbol *)ccm_function_descriptor(&base_entry->type_header);
    const char *base_name = cxx_class_name_text(base);
    report_error_with_text(str_base_class_is_not_accessibl, (int)base_name);
  }
  return 1;
}
