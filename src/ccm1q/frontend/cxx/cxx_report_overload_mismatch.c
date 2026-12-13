/* Selects the diagnostic for a type mismatch, a return-type-only conflict, or a parameter list that cannot distinguish the overload. */
#include "compiler_abi.h"
extern char __cdecl report_error_with_text(char *Format, int);
extern char str_type_mismatch_on[];
extern char identifier_text;
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern char __cdecl ccm_raw_template_message(char *Source);
extern char str_function_differs_only_in_return_t[];
extern char str_parameter_list_not_sufficiently_d[];
extern int __cdecl parameters_assignable(SdsSymbol *cursor, SdsSymbol *start, int);
char __cdecl cxx_report_overload_mismatch(SdsTypeHeader *declared_type, SdsTypeHeader *prior_type);

char __cdecl cxx_report_overload_mismatch(SdsTypeHeader *declared_type, SdsTypeHeader *prior_type)
{
  SdsSymbol *declared_formals;
  SdsSymbol *prior_formals;

  if ( !header_is_function(declared_type) || !header_is_function(prior_type) )
    return report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
  prior_formals = (SdsSymbol *)ccm_function_descriptor(prior_type);
  declared_formals = (SdsSymbol *)ccm_function_descriptor(declared_type);
  if ( parameters_assignable(declared_formals, prior_formals, 1) )
    return ccm_raw_template_message(str_function_differs_only_in_return_t);
  else
    return ccm_raw_template_message(str_parameter_list_not_sufficiently_d);
}
