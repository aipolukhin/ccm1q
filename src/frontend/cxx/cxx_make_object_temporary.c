/* Creates an object temporary and queues destruction when required, with a companion record for a nested expression. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
#include "symbol_kinds.h"
extern int __cdecl mkinter(const SdsTypeHeader *source_header);
extern int __cdecl cxx_type_needs_destruction(SdsTypeHeader *);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *, char, int);
extern unsigned int __cdecl copy_words8(unsigned int *, const unsigned int *);
extern SdsTypeHeader shift_count_type;
extern int current_block_scope;
extern int cxx_nested_expression_depth;
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *, SdsNameListBlock **);
extern SdsNameListBlock *cxx_expression_destructor_records;
extern int cxx_temporaries_pending;
SdsSymbol *__cdecl cxx_make_object_temporary(SdsTypeHeader *object_type);

SdsSymbol *__cdecl cxx_make_object_temporary(SdsTypeHeader *object_type)
{
  SdsSymbol *temporary = (SdsSymbol *)mkinter(object_type);
  temporary->flags |= 0x400;
  if ( !cxx_type_needs_destruction(object_type) )
    return temporary;
  if ( cxx_nested_expression_depth )
  {
    SdsSymbol *companion;
    ccm_create_internal_symbol((unsigned int *)&companion, temporary->name, SDS_SYMBOL_FRAME_OBJECT, 0);
    companion->flags = 0x10a;
    companion->flags |= temporary->flags & 0x400400;
    copy_words8((unsigned int *)&companion->type_header, (const unsigned int *)&shift_count_type);
    companion->declaration_block_scope = current_block_scope;
  }
  append_symbol_to_block_list(temporary, &cxx_expression_destructor_records);
  ++cxx_temporaries_pending;
  return temporary;
}
