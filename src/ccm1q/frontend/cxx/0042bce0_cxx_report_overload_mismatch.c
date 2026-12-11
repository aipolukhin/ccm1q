/* 0042bce0 cxx_report_overload_mismatch (READ: IDA. Selects the diagnostic for a type mismatch, a return-type-only conflict, or a parameter list that cannot distinguish the overload.) */
#include "ccm1q_raw.h"
extern char __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char str_type_mismatch_on[] __asm__("s_type_mismatch_on_'%s'_004a5bd0");
extern char identifier_text __asm__("DAT_004be4e0");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_function_differs_only_in_return_t[] __asm__("s_function_differs_only_in_return_t_004a5320");
extern char str_parameter_list_not_sufficiently_d[] __asm__("s_parameter_list_not_sufficiently_d_004a52f0");
extern BOOL __cdecl parameters_assignable(SdsNominalRecordCandidate *cursor, SdsNominalRecordCandidate *start, int) __asm__("FUN_00487704");
char __cdecl cxx_report_overload_mismatch(SdsTypeHeaderCandidate *declared_type, SdsTypeHeaderCandidate *prior_type) __asm__("FUN_0042bce0");

char __cdecl cxx_report_overload_mismatch(SdsTypeHeaderCandidate *declared_type, SdsTypeHeaderCandidate *prior_type)
{
  SdsNominalRecordCandidate *declared_formals;
  SdsNominalRecordCandidate *prior_formals;

  if ( !header_is_function(declared_type) || !header_is_function(prior_type) )
    return report_error_with_text(str_type_mismatch_on, (int)&identifier_text);
  prior_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor(prior_type);
  declared_formals = (SdsNominalRecordCandidate *)ccm_function_descriptor(declared_type);
  if ( parameters_assignable(declared_formals, prior_formals, 1) )
    return ccm_raw_template_message(str_function_differs_only_in_return_t);
  else
    return ccm_raw_template_message(str_parameter_list_not_sufficiently_d);
}
