#include "compiler_abi.h"
#include "ir_action_codes.h"
#include "expression_operands.h"
#include "label_text.h"
#include "record_copy.h"
#include "ir_data_actions.h"
#include "cxx_parse_state.h"
#include "compiler_operators.h"

extern int statement_kinds_seen;
int backend_type_size_bytes(SdsTypeHeader *type_header);
int type_alignment(SdsTypeHeader *type_header);
extern int home_frames_off;
SdsNameListBlock *reverse_symbol_list_blocks(SdsNameListBlock *);
SdsExpression *cxx_make_static_initializer_guard(SdsSymbol *);
void add_or_note_expression(int);
SdsExpression *make_conditional(SdsExpression *, SdsExpression *node, SdsExpression *);
void finish_initializer(void)
{
  unsigned int alignment;
  SdsExpression *zero_constant;
  SdsExpression *negated_flag;
  SdsExpression *guarded_value;
  unsigned int size_bytes;
  SdsExpression *converted_chain;
  char *data_name;
  SdsExpression *converted_zero;
  SdsNameListBlock *chunk;
  SdsExpression *flag_value;
  int entry_index;
  SdsExpression *chain;
  SdsNameListBlock *chunk_head;
  SdsTypeHeader aggregate_type;
  int guarded;

  if ( initializer_aggregate )
  {
    copy_type_header(&aggregate_type, &initializer_aggregate->type_header);
    if ( home_frames_off )
    {
      statement_kinds_seen |= SDS_INLINE_BODY_DECLARATION;
    }
    else
    {
      data_name = format_internal_label(initializer_aggregate->generated_label);
      size_bytes = backend_type_size_bytes(&aggregate_type);
      alignment = type_alignment(&aggregate_type);
      add_data_space(3u, 0, alignment, size_bytes, data_name);
    }
    initializer_aggregate = 0;
  }
  if ( pending_initializer_expressions )
  {
    chunk = reverse_symbol_list_blocks(pending_initializer_expressions);
    guarded = 0;
    local_static_guard_symbol = 0;
    if ( initializer_symbol->name[0] )
    {
      guarded = 1;
      chain = cxx_make_static_initializer_guard(initializer_symbol);
    }
    do
    {
      chunk_head = chunk;
      for ( entry_index = 0; chunk->count > entry_index; ++entry_index )
      {
        if ( guarded )
          chain = make_comma_expression(EXPR_COMMA, chain, (SdsExpression *)chunk->records[entry_index]);
        else
          add_or_note_expression((int)chunk->records[entry_index]);
      }
      chunk = chunk->next;
    }
    while ( chunk_head->next );
    if ( guarded )
    {
      flag_value = make_symbol_value(local_static_guard_symbol, &local_static_guard_symbol->type_header, 0);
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
