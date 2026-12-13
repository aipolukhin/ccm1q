/* Marks a pending static initializer and appends it to the local or module queue based on its symbol scope. */
#include "compiler_abi.h"
#include "nominal_record_fields.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
extern SdsNameListBlock *cxx_static_objects;
extern SdsNameListBlock *cxx_static_initializers;
short __cdecl queue_cxx_static_initializer(SdsSymbol *symbol);

short __cdecl queue_cxx_static_initializer(SdsSymbol *symbol)
{
  unsigned int flags = symbol->flags & ~0xbb00u;
  if ( (flags & 0xff00u) != 0x4000u )
    return (short)flags;

  symbol->flags |= 0x400u;
  SdsNameListBlock **head = cxx_symbol_scope_id(symbol)
    ? &cxx_static_objects : &cxx_static_initializers;
  return (short)(unsigned int)append_symbol_to_block_list(symbol, head);
}
