/* 0044cfde cxx_remap_inline_parameter_nodes (READ: IDA. Replaces matching symbol leaves using the opcode shape table to visit children. Only the mutation is observable through the original return chain.) */
#include "ccm1q_raw.h"
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
void __cdecl cxx_remap_inline_parameter_nodes(SdsNodeCandidate *node, SdsNominalRecordCandidate *const *old_parameters, SdsNominalRecordCandidate *const *new_parameters, int count) __asm__("FUN_0044cfde");

/* Only the tree mutation is observable. 0044cefa forwards EAX to 0042baba,
   which discards it. Recursive calls either discard it or return it as well. */
void __cdecl cxx_remap_inline_parameter_nodes(SdsNodeCandidate *node, SdsNominalRecordCandidate *const *old_parameters, SdsNominalRecordCandidate *const *new_parameters, int count)
{
  if ( !node )
    return;

  int opcode = (signed char)node->opcode;
  if ( opcode == 9 )
  {
    for ( int index = 0; index < count; ++index )
    {
      if ( node->value_or_left_1c == (unsigned int)old_parameters[index] )
      {
        node->value_or_left_1c = (unsigned int)new_parameters[index];
        break;
      }
    }
  }
  if ( backend_opcode_class_flags[opcode] & 0x10 )
    return;
  cxx_remap_inline_parameter_nodes((SdsNodeCandidate *)node->value_or_left_1c, old_parameters, new_parameters, count);
  if ( backend_opcode_class_flags[opcode] & 0x20 )
    return;
  cxx_remap_inline_parameter_nodes((SdsNodeCandidate *)node->value_hi_or_right_20, old_parameters, new_parameters, count);
  if ( opcode == 96 || opcode == 97 )
    cxx_remap_inline_parameter_nodes((SdsNodeCandidate *)node->flags_or_third_24, old_parameters, new_parameters, count);
}
