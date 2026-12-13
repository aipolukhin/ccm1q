#include "compiler_abi.h"
#include "scanner_tokens.h"
#include "options_file.h"
#include "compiler_operators.h"
#include "symbol_kinds.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_initstr[];
extern int __cdecl type_base_code(unsigned char *);
extern int accept_left_brace();
extern void __cdecl initialize_scalar(SdsTypeHeader *);
extern SdsTypeDescriptor *__cdecl complete_struct_descriptor(SdsTypeHeader *type_header);
extern SdsAction *__cdecl add_data_int(unsigned int, unsigned int, unsigned int);
extern int initializer_space_kind;
extern unsigned int __cdecl add_data_pad(int, int);
extern char str_initstr_bckwrd[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern unsigned char __cdecl bit_field_kind_code(SdsTypeHeader *type_header);
extern short ccm_type_widths[];
extern SdsExpression **__cdecl node_allocate(SdsExpression **output);
extern SdsExpression *parse_initializer_element();
extern int __cdecl ccm_raw_template_message(char *Source);
extern char str_field_initializer_must_be_consta[];
extern int __cdecl make_int_constant(int);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested);
extern int __cdecl vfree(char *, unsigned int);
extern void *node_pool;
extern unsigned int __cdecl describe_type_text(SdsTypeHeader *);
extern int __cdecl report_error_with_text(char *Format, int);
extern char str_unknown_dimension_of_array_in[];
extern int __cdecl layout_initializer_type(SdsTypeHeader *type_header);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern int __cdecl header_is_bit_field(unsigned char *);
extern SdsSymbol **__cdecl next_member_record(SdsSymbol **cursor, SdsSymbol **start);
extern int __cdecl expect_token(int);
extern int peek_token();
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char str_initstr_field[];
extern void __cdecl close_initializer_braces(int);
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
extern int initializer_symbol;
void __cdecl initialize_struct(SdsTypeHeader *struct_type);

void __cdecl initialize_struct(SdsTypeHeader *struct_type)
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
  signed int mode_or_size;
  SdsSymbol *next_cursor;
  signed int aggregate_offset;
  SdsExpression *converted;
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
          if ( field_value->opcode != EXPR_CONSTANT || (field_value->flags & 8) != 0 )
          {
            ccm_raw_template_message(str_field_initializer_must_be_consta);
            field_value = (SdsExpression *)make_int_constant(0);
          }
          field_value = backend_convert_expression_type(field_value, &field_type);
          converted = field_value;
          mode_or_size = ccm_header_mode_word(&member_type);
          field_bits = fold_to_width(converted->value_or_left, CCM1Q_BYTE_1(mode_or_size), 0);
          field_shift = 8 * pending_word_bytes - CCM1Q_BYTE_2(mode_or_size) - CCM1Q_BYTE_1(mode_or_size);
          pending_word |= field_bits << (8 * pending_word_bytes - CCM1Q_BYTE_2(mode_or_size) - CCM1Q_BYTE_1(mode_or_size));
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
    mode_or_size = next_cursor->payload;
    while ( mode_or_size > data_offset )
    {
      if ( pending_word_bytes )
      {
        add_data_int(initializer_space_kind, pending_word, pending_word_bytes);
        data_offset += pending_word_bytes;
        pending_word_bytes = 0;
      }
      else
      {
        add_data_pad(initializer_space_kind, mode_or_size - data_offset);
        data_offset = mode_or_size;
      }
    }
    if ( mode_or_size != data_offset )
      ccm_template_error(str_initstr_bckwrd);
    if ( pending_word_bytes )
      ccm_template_error(str_initstr_field);
    close_initializer_braces(braced);
  }
}
