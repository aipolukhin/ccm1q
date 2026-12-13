#include "compiler_abi.h"
#include "bit_field_layout.h"
#include "expression_operands.h"
#include "memory_options.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "symbol_kinds.h"

int ccm_template_error(char *Source);
extern char str_initstr[];
int type_base_code(unsigned char *);
int accept_left_brace(void);
void initialize_scalar(SdsTypeHeader *);
SdsTypeDescriptor *complete_struct_descriptor(SdsTypeHeader *type_header);
SdsAction *add_data_int(unsigned int, unsigned int, unsigned int);
extern int initializer_space_kind;
unsigned int add_data_pad(int, int);
extern char str_initstr_bckwrd[];
int copy_words8(unsigned int *, unsigned int *);
unsigned char bit_field_kind_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
SdsExpression **node_allocate(SdsExpression **output);
SdsExpression *parse_initializer_element(void);
int ccm_raw_template_message(char *Source);
extern char str_field_initializer_must_be_consta[];
int make_int_constant(int);
SdsExpression *backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
unsigned int ccm_header_mode_word(SdsTypeHeader *type_header);
unsigned int fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
int vfree(char *, unsigned int);
extern SdsVirtualPool *node_pool;
unsigned int describe_type_text(SdsTypeHeader *);
int report_error_with_text(char *Format, int);
extern char str_unknown_dimension_of_array_in[];
int layout_initializer_type(SdsTypeHeader *type_header);
int backend_type_size_bytes(SdsTypeHeader *type_header);
int header_is_bit_field(unsigned char *);
SdsSymbol **next_member_record(SdsSymbol **cursor, SdsSymbol **start);
int expect_token(int);
int peek_token(void);
int header_is_function(SdsTypeHeader *type_header);
extern char str_initstr_field[];
void close_initializer_braces(int);
int types_assignable(unsigned int *, unsigned int *, int);
extern int initializer_symbol;
void initialize_struct(SdsTypeHeader *struct_type)
{
  int type_text;
  int member_bytes;
  char member_taken;
  int braced;
  unsigned int field_bits;
  SdsTypeHeader member_type;
  SdsExpression *node_mark;
  unsigned int pending_word_bytes;
  SdsTypeHeader field_type;
  char aggregate_seen;
  signed int data_offset;
  SdsExpression *field_value;
  signed int next_member_offset;
  SdsSymbol *next_cursor;
  signed int aggregate_offset;
  unsigned int field_shift;
  SdsSymbol *member;
  SdsSymbol *cursor;
  unsigned int field_width;
  unsigned int pending_word;

  data_offset = 0;
  pending_word = 0;
  pending_word_bytes = 0;
  if ( type_base_code(struct_type) != 10 )
    ccm_template_error(str_initstr);
  braced = accept_left_brace();
  if ( compiler_options.dialect && !braced && types_assignable(struct_type, (unsigned int *)(initializer_symbol + 24), 1) )
  {
    initialize_scalar(struct_type);
  }
  else
  {
    aggregate_seen = 0;
    cursor = (SdsSymbol *)complete_struct_descriptor(struct_type);
    while ( (*next_member_record(&cursor, &cursor))->record_class == SDS_SYMBOL_MEMBER )
    {
      member_taken = 0;
      member = cursor;
      if ( !compiler_options.dialect
        || (member->flags & 0x2000000) == 0
        && !header_is_function(&member->type_header)
        && (!aggregate_seen || pending_word_bytes || member->payload != aggregate_offset) )
      {
        while ( (signed int)member->payload > (signed int)data_offset )
        {
          if ( pending_word_bytes )
          {
            add_data_int(initializer_space_kind, pending_word, pending_word_bytes);
            data_offset += pending_word_bytes;
            pending_word_bytes = 0;
          }
          else
          {
            add_data_pad(initializer_space_kind, member->payload - data_offset);
            data_offset = member->payload;
          }
        }
        if ( member->payload != data_offset )
          ccm_template_error(str_initstr_bckwrd);
        copy_words8(&member_type, &cursor->type_header.kind_qualifiers);
        if ( header_is_bit_field(&member_type) )
        {
          field_type.kind_qualifiers = bit_field_kind_code(&member_type);
          field_type.derivation_count = 0;
          field_width = ccm_type_widths[field_type.kind_qualifiers & CCM1Q_TYPE_BASE_MASK];
          if ( !pending_word_bytes )
            pending_word = 0;
          pending_word_bytes = field_width;
          member_taken = 1;
          node_allocate(&node_mark);
          field_value = parse_initializer_element();
          if ( !expression_is_literal(field_value) )
          {
            ccm_raw_template_message(str_field_initializer_must_be_consta);
            field_value = (SdsExpression *)make_int_constant(0);
          }
          field_value = backend_convert_expression_type(field_value, &field_type);
          unsigned int field_mode = ccm_header_mode_word(&member_type);
          unsigned int bit_width = bit_field_mode_width(field_mode);
          field_bits = fold_to_width(field_value->value_or_left, bit_width, 0);
          field_shift = 8 * pending_word_bytes - bit_field_mode_offset(field_mode) - bit_width;
          pending_word |= field_bits << field_shift;
          vfree((char *)node_pool, (unsigned int)node_mark);
        }
        else if ( cursor->name[0] )
        {
          member_taken = 1;
          if ( layout_initializer_type(&member_type) )
          {
            type_text = describe_type_text(struct_type);
            report_error_with_text(str_unknown_dimension_of_array_in, type_text);
          }
          aggregate_seen = 1;
          aggregate_offset = data_offset;
          member_bytes = backend_type_size_bytes(&member_type);
          data_offset += member_bytes;
        }
        if ( (struct_type->kind_qualifiers & CCM1Q_TYPE_BASE_MASK) == CCM1Q_TYPE_KIND_UNION || (*next_member_record(&next_cursor, &cursor))->record_class != SDS_SYMBOL_MEMBER )
          break;
        if ( member_taken && peek_token() != TOKEN_RIGHT_BRACE )
          expect_token(TOKEN_COMMA);
      }
    }
    next_cursor = (SdsSymbol *)complete_struct_descriptor(struct_type);
    next_member_offset = next_cursor->payload;
    while ( next_member_offset > data_offset )
    {
      if ( pending_word_bytes )
      {
        add_data_int(initializer_space_kind, pending_word, pending_word_bytes);
        data_offset += pending_word_bytes;
        pending_word_bytes = 0;
      }
      else
      {
        add_data_pad(initializer_space_kind, next_member_offset - data_offset);
        data_offset = next_member_offset;
      }
    }
    if ( next_member_offset != data_offset )
      ccm_template_error(str_initstr_bckwrd);
    if ( pending_word_bytes )
      ccm_template_error(str_initstr_field);
    close_initializer_braces(braced);
  }
}
