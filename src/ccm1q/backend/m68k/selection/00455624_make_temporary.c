/* 00455624 make_temporary (READ: a temporary of a type (00455682), make_indirection(make_variable_node(it)); bit fields by their kind code) */
#include "ccm1q_raw.h"
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern BOOL __cdecl header_is_bit_field(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485acf");
extern int __cdecl mkinter(const SdsTypeHeaderCandidate *source_header) __asm__("FUN_00455682");
extern SdsNodeCandidate *__cdecl make_variable_node(int) __asm__("FUN_004555cf");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *operand) __asm__("FUN_0048b806");
SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00455624");

SdsNodeCandidate *__cdecl make_temporary(SdsTypeHeaderCandidate *type_header)
{
  SdsTypeHeaderCandidate primitive_type = {0};

  if ( header_is_bit_field(type_header) )
  {
    /* The primitive temporary has no derivations. The old index and table
       bytes do not participate in qualification or the temporary's type. */
    primitive_type.kind_qualifiers = bit_field_kind_code(type_header);
    type_header = &primitive_type;
  }

  int temporary_symbol = mkinter(type_header);
  return make_indirection(make_variable_node(temporary_symbol));
}
