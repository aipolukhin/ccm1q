/* 00430302 cxx_count_function_parameters (READ: IDA. Counts real and marked formal parameters, optionally skips the hidden this parameter and encodes variadic lists as -(count + 1).) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern SdsNominalRecordCandidate **__cdecl next_parameter_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_004870a2");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern char str_hidden_this_parameter[] __asm__("DAT_004a5a44");
int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags) __asm__("FUN_00430302");

int __cdecl cxx_count_function_parameters(int *marked_count, const SdsTypeHeaderCandidate *function_type, unsigned int flags)
{
  int count = 0;
  BOOL skip_this = (flags & 8) != 0;
  *marked_count = 0;
  SdsNominalRecordCandidate *parameter =
    (SdsNominalRecordCandidate *)ccm_function_descriptor((SdsTypeHeaderCandidate *)function_type);
  if ( !parameter )
    return 0;

  while ( 1 )
  {
    next_parameter_record(&parameter, &parameter);
    if ( parameter->record_class_14 == 's' )
      break;
    if ( skip_this && !lib_strcmp(parameter->name_prefix_30, str_hidden_this_parameter) )
      skip_this = 0;
    else
    {
      ++count;
      if ( parameter->flags_08 & 0x4000 )
        ++*marked_count;
    }
  }
  /* The terminator encodes a variadic parameter list in bit 0. */
  return (parameter->flags_04 & 1) ? -(count + 1) : count;
}
