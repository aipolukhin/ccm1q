#include "compiler_abi.h"
#include "ir_data_actions.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int initializer_aggregate;
extern int statement_kinds_seen;
extern unsigned char *__cdecl gensym(unsigned int);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl type_alignment(SdsTypeHeader *type_header);
extern int home_frames_off;
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *);
extern int initializer_pending_count;
extern int ccm1q_ref_symbol_out;
extern SdsExpression *__cdecl cxx_make_static_initializer_guard(SdsSymbol *);
extern int initializer_symbol;
extern SdsExpression *__cdecl make_comma_expression(int, SdsExpression *, SdsExpression *);
extern void __cdecl add_or_note_expression(int);
extern SdsExpression *__cdecl make_symbol_value(SdsDerivationEntry *, SdsTypeHeader *, int);
extern SdsExpression *__cdecl make_int_constant(unsigned int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_logical_not(SdsExpression *);
extern SdsExpression *__cdecl make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
void finish_initializer();

void finish_initializer()
{
  unsigned int alignment;
  SdsExpression *zero_constant;
  SdsExpression *negated_flag;
  SdsExpression *guarded_value;
  unsigned int size_bytes;
  SdsExpression *converted_chain;
  char *data_name;
  SdsExpression *converted_zero;
  int *chunk;
  SdsExpression *flag_value;
  int entry_index;
  SdsExpression *chain;
  unsigned int *chunk_head;
  SdsTypeHeader aggregate_type;
  int guarded;

  if ( initializer_aggregate )
  {
    copy_words8(&aggregate_type, (unsigned int *)(initializer_aggregate + 24));
    if ( home_frames_off )
    {
      statement_kinds_seen |= 0x80u;
    }
    else
    {
      data_name = gensym(*(unsigned int *)(initializer_aggregate + 12));
      size_bytes = backend_type_size_bytes(&aggregate_type);
      alignment = type_alignment(&aggregate_type);
      add_data_space(3u, 0, alignment, size_bytes, data_name);
    }
    initializer_aggregate = 0;
  }
  if ( initializer_pending_count )
  {
    chunk = (int *)reverse_symbol_list_blocks((SdsNameListBlock *)initializer_pending_count);
    guarded = 0;
    ccm1q_ref_symbol_out = 0;
    if ( *(unsigned char *)(initializer_symbol + 48) )
    {
      guarded = 1;
      chain = (SdsExpression *)cxx_make_static_initializer_guard((SdsSymbol *)initializer_symbol);
    }
    do
    {
      chunk_head = chunk;
      for ( entry_index = 0; *((short *)chunk + 2) > entry_index; ++entry_index )
      {
        if ( guarded )
          chain = make_comma_expression(EXPR_COMMA, chain, (SdsExpression *)chunk[entry_index + 2]);
        else
          add_or_note_expression(chunk[entry_index + 2]);
      }
      chunk = (int *)*chunk;
    }
    while ( *chunk_head );
    if ( guarded )
    {
      flag_value = make_symbol_value((SdsDerivationEntry *)ccm1q_ref_symbol_out, (SdsTypeHeader *)(ccm1q_ref_symbol_out + 24), 0);
      aggregate_type.kind_qualifiers = CCM1Q_TYPE_KIND_VOID;
      aggregate_type.derivation_count = 0;
      zero_constant = make_int_constant(0);
      converted_zero = backend_convert_expression_type(zero_constant, &aggregate_type);
      converted_chain = backend_convert_expression_type(chain, &aggregate_type);
      negated_flag = make_logical_not(flag_value);
      guarded_value = make_conditional(negated_flag, converted_chain, converted_zero);
      add_or_note_expression((int)guarded_value);
    }
  }
}
