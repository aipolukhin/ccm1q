/* 00489c3c. Convert an expression to the requested target type.
 * Convert the value arms of a conditional independently. Fold constants in
 * their encoded integer or floating form before emitting a runtime cast.
 */
#include "ccm1q_raw.h"
extern char address_conversion __asm__("DAT_004b4ef0");
extern int __cdecl copy_words8(_DWORD *a1, _DWORD *a2) __asm__("FUN_004291da");
extern SdsNodeCandidate *__cdecl decay_operand(SdsNodeCandidate *source) __asm__("FUN_004899a0");
extern int __cdecl derivation_has_kind8(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f58d");
extern int __cdecl type_base_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048593d");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern _UNKNOWN str_empty_conversion_warning __asm__("DAT_004b4f84");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern int __cdecl function_pointer_conversion_check(_DWORD *a1, _DWORD *a2, _DWORD *a3) __asm__("FUN_004881c7");
extern void __cdecl cxx_check_member_function_address(SdsNodeCandidate *, int, int) __asm__("FUN_0042e775");
extern int __cdecl derivation_has_kind16(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0042f5bd");
extern int __cdecl derivation_kind_at(SdsTypeHeaderCandidate *type_header, int index) __asm__("FUN_0048572d");
extern char opt_50_dialect __asm__("DAT_004be690");
extern unsigned __int8 __cdecl bit_field_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486dfd");
extern SdsNodeCandidate *__cdecl make_unary_node(unsigned __int8 a1, unsigned int a2, _DWORD *a3) __asm__("FUN_0040b670");
extern int __cdecl report_error_with_two_texts(char *Format, int, int) __asm__("FUN_0048e2d0");
extern char str_cannot_cast[] __asm__("s_cannot_cast_%s_%s_004b4e68");
extern char cast_word_to[] __asm__("DAT_004b4e58");
extern char str_array_004b4f88[] __asm__("s_array_004b4f88");
extern char str_function_004b4f90[] __asm__("s_function_004b4f90");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int a1) __asm__("FUN_0045535c");
extern int __cdecl types_compatible(SdsTypeHeaderCandidate *first, SdsTypeHeaderCandidate *second) __asm__("FUN_00489a91");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern int __cdecl backend_type_class(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486135");
extern unsigned int __cdecl fold_constant_to_pointer_class(unsigned int *constant_word, int target_type_class) __asm__("FUN_0041feeb");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_convert_between_floats_an[] __asm__("s_cannot_convert_between_floats_an_004b4e80");
extern int __cdecl cxx_convert_class_pointer(SdsNodeCandidate **, SdsTypeHeaderCandidate *) __asm__("FUN_0042df33");
extern SdsTypeHeaderCandidate *__cdecl integer_type_like(SdsTypeHeaderCandidate *type_header, int signed_requested) __asm__("FUN_0041fe5a");
extern SdsTypeHeaderCandidate unsigned_long_type_header __asm__("DAT_004b4b80");
extern SdsTypeHeaderCandidate long_type_header __asm__("DAT_004b4b78");
extern int __cdecl integer_to_double(unsigned int *destination, int integer, int signed_value) __asm__("FUN_00494470");
extern void __cdecl round_node_float_constant(SdsNodeCandidate *node);
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern int __cdecl enum_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486d8f");
extern unsigned int __cdecl double_to_integer(unsigned int *destination, const unsigned int *words) __asm__("FUN_004944d7");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern unsigned int __cdecl fold_to_width(unsigned int value_word, int bit_width, int signed_requested) __asm__("FUN_0048f6e1");
extern BOOL __cdecl register_class_fits(SdsTypeHeaderCandidate *type_header, SdsNodeCandidate *node) __asm__("FUN_00421b71");
extern SdsNodeCandidate *__cdecl make_binary_folded(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040c91a");
extern void __cdecl copy_words48(ccm1q_node_candidate *destination, const ccm1q_node_candidate *source) __asm__("FUN_004291a0");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
extern int __cdecl low_part_offset(SdsTypeHeaderCandidate *narrow_type, SdsTypeHeaderCandidate *wide_type) __asm__("FUN_00434431");
extern SdsNodeCandidate *__cdecl make_typed_constant(unsigned int a1, _DWORD *a2) __asm__("FUN_004553a0");
extern SdsNodeCandidate *__cdecl ccm1q_construct_72(SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040d422");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl integer_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486ebb");
extern BOOL __cdecl header_is_bit_field(_BYTE *a1) __asm__("FUN_00485acf");
extern unsigned int __cdecl fold_pointer_constant(unsigned int *constant_word, int source_type_class, int target_size) __asm__("FUN_0041fe83");
extern const char *base_type_names[] __asm__("PTR_DAT_004b4eb0");
extern _DWORD __cdecl convert_struct_value(SdsTypeHeaderCandidate *type_header, SdsNodeCandidate **, _DWORD) __asm__("FUN_0042c536");
extern char cast_word_from[] __asm__("DAT_004b4e60");
extern char str_array_004b4f70[] __asm__("s_array_004b4f70");
extern char str_function_004b4f78[] __asm__("s_function_004b4f78");
extern _DWORD __cdecl cxx_convert_class_value(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *target_type, SdsNodeCandidate **) __asm__("FUN_00414e8b");
SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");

SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type)
{
  SdsNodeCandidate *converted_node; // eax
  SdsNodeCandidate *zero_for_bad_source; // eax
  SdsNodeCandidate *zero_for_aggregate_source; // eax
  SdsNodeCandidate *bit_field_convert; // eax
  int convert_operand_size; // eax
  char target_integer_kind; // al
  SdsNodeCandidate *converted_right; // eax
  int factor_size; // eax
  unsigned int folded_value; // eax
  int pointer_constant_class; // eax
  SdsNodeCandidate *zero_for_float_pointer; // eax
  int target_pointer_class; // eax
  int source_pointer_class; // ebx
  SdsTypeHeaderCandidate *intermediate_integer_type; // eax
  SdsNodeCandidate *integer_intermediate; // eax
  SdsTypeHeaderCandidate *bad_source_target; // [esp-4h] [ebp-68h]
  SdsTypeHeaderCandidate *aggregate_source_target; // [esp-4h] [ebp-68h]
  SdsTypeHeaderCandidate *bit_field_target; // [esp-4h] [ebp-68h]
  int pointer_fold_size; // [esp-4h] [ebp-68h]
  SdsTypeHeaderCandidate *float_pointer_target; // [esp-4h] [ebp-68h]
  SdsTypeHeaderCandidate *pointer_retry_target; // [esp-4h] [ebp-68h]
  int opcode; // [esp+2Ch] [ebp-38h]
  char *conversion_warning; // [esp+30h] [ebp-34h] BYREF
  SdsNodeCandidate *else_value; // [esp+34h] [ebp-30h]
  SdsNodeCandidate *then_value; // [esp+38h] [ebp-2Ch]
  int source_base; // [esp+3Ch] [ebp-28h]
  unsigned int integer_word; // [esp+40h] [ebp-24h] BYREF
  int target_signed; // [esp+44h] [ebp-20h]
  int target_size; // [esp+48h] [ebp-1Ch]
  SdsTypeHeaderCandidate work_type; // [esp+4Ch] [ebp-18h] BYREF
  SdsTypeHeaderCandidate *type_header; // [esp+54h] [ebp-10h]
  char saved_address_conversion; // [esp+58h] [ebp-Ch]
  SdsNodeCandidate *inner_node; // [esp+5Ch] [ebp-8h]
  int target_base; // [esp+60h] [ebp-4h]

  saved_address_conversion = address_conversion;
  address_conversion = 0;
  type_header = &node->type_header;
  if ( node->opcode == 96 || node->opcode == 97 )
  {
    then_value = (SdsNodeCandidate *)node->value_hi_or_right_20;
    else_value = (SdsNodeCandidate *)node->flags_or_third_24;
    if ( then_value )
    {
      address_conversion = saved_address_conversion;
      then_value = backend_convert_expression_type(then_value, target_type);
    }
    if ( else_value )
    {
      address_conversion = saved_address_conversion;
      else_value = backend_convert_expression_type((SdsNodeCandidate *)node->flags_or_third_24, target_type);
    }
    type_header = &node->type_header;
    node->value_hi_or_right_20 = (unsigned int)then_value;
    node->flags_or_third_24 = (unsigned int)else_value;
    if ( then_value )
      copy_words8(type_header, then_value);
    else
      copy_words8(type_header, else_value);
    return node;
  }
  else
  {
    if ( !derivation_has_kind8(target_type) )
      node = decay_operand(node);
    type_header = &node->type_header;
    if ( node->type_header.kind_qualifiers != target_type->kind_qualifiers
      || target_type->derivation_count
      || type_header->derivation_count
      || (target_type->kind_qualifiers & 0xFu) >= 9 && (target_type->kind_qualifiers & 0xFu) <= 0xC )
    {
      source_base = type_base_code(type_header);
      target_base = type_base_code(target_type);
      target_signed = (target_type->kind_qualifiers & 0x20) == 0;
      if ( opt_50_dialect
        && source_base == 10
        && (target_base == 10 && convert_struct_value(target_type, &node, 0) || target_base != 10 && cxx_convert_class_value(type_header, target_type, &node)) )
      {
        return node;
      }
      else if ( target_base == 1 || derivation_has_kind8(target_type) || source_base != 1 && source_base != 10 )
      {
        if ( target_base == 1 || derivation_has_kind8(target_type) || source_base != 768 && source_base != 512 )
        {
          for ( inner_node = node; inner_node->opcode == 49; inner_node = (SdsNodeCandidate *)inner_node->value_hi_or_right_20 )
            ;
          type_header = &inner_node->type_header;
          if ( (inner_node->opcode != 8 || !ccm_header_is_integer(type_header) && !header_is_pointer(type_header))
            && function_pointer_conversion_check(type_header, target_type, &conversion_warning) == 3 )
          {
            report_warning_with_text(conversion_warning, (int)&str_empty_conversion_warning);
          }
          type_header = &node->type_header;
          if ( opt_50_dialect )
          {
            type_header = &node->type_header;
            if ( (node->opcode == 12 || node->opcode == 13)
              && (header_is_pointer(type_header) || derivation_has_kind16(type_header))
              && derivation_kind_at(type_header, 1) == 2 )
            {
              cxx_check_member_function_address(node, 0, -1);
            }
          }
          if ( source_base == 11 )
          {
            work_type = (SdsTypeHeaderCandidate){.kind_qualifiers = bit_field_kind_code(type_header)};
            bit_field_target = target_type;
            bit_field_convert = make_unary_node(0x19u, (unsigned int)node, &work_type);
            return backend_convert_expression_type(bit_field_convert, bit_field_target);
          }
          else if ( target_base > 256 )
          {
            if ( target_base == 512 || target_base == 768 )
            {
              report_error_with_two_texts(str_cannot_cast, (int)cast_word_to, (int)(target_base == 768 ? str_array_004b4f88 : str_function_004b4f90));
              return make_int_constant(0);
            }
            else
            {
LABEL_139:
              if ( !types_compatible(target_type, type_header) )
                return make_unary_node(0x19u, (unsigned int)node, target_type);
              copy_words8(node, target_type);
              return node;
            }
          }
          else if ( target_base == 256 )
          {
            if ( (derivation_has_kind8(target_type) || derivation_has_kind16(target_type)) && cxx_convert_class_pointer(&node, target_type) )
            {
              return node;
            }
            else
            {
              ccm_header_base_step(target_type, &work_type);
              switch ( source_base )
              {
                case 2:
                case 3:
                case 4:
                case 5:
                case 9:
                  type_header = &node->type_header;
                  if ( saved_address_conversion )
                  {
                    node->flags_candidate |= 4u;
                    node->preserved_type_class_or_unknown_2c = backend_type_class(type_header);
                  }
                  if ( node->opcode != 8
                    || (node->flags_candidate & 8) != 0 )
                  {
                    goto LABEL_139;
                  }
                  type_header = &node->type_header;
                  target_pointer_class = backend_type_class(target_type);
                  fold_constant_to_pointer_class(&node->value_or_left_1c, target_pointer_class);
                  copy_words8(type_header, target_type);
                  return node;
                case 6:
                case 7:
                case 8:
LABEL_108:
                  ccm_raw_template_message(str_cannot_convert_between_floats_an);
                  float_pointer_target = target_type;
                  zero_for_float_pointer = make_int_constant(0);
                  return backend_convert_expression_type(zero_for_float_pointer, float_pointer_target);
                case 256:
                  if ( opt_50_dialect && cxx_convert_class_pointer(&node, target_type) )
                    return node;
                  type_header = &node->type_header;
                  source_pointer_class = backend_type_class(&node->type_header);
                  if ( source_pointer_class == backend_type_class(target_type) )
                    goto LABEL_139;
                  pointer_retry_target = target_type;
                  intermediate_integer_type = integer_type_like(type_header, 0);
                  integer_intermediate = backend_convert_expression_type(node, intermediate_integer_type);
                  converted_node = backend_convert_expression_type(integer_intermediate, pointer_retry_target);
                  break;
                default:
                  goto LABEL_139;
              }
            }
          }
          else
          {
            switch ( target_base )
            {
              case 1:
                if ( node->opcode != 8 )
                  goto LABEL_139;
                type_header = &node->type_header;
                node->opcode = 4;
                copy_words8(type_header, target_type);
                return node;
              case 2:
              case 3:
              case 4:
              case 5:
                goto LABEL_64;
              case 6:
              case 7:
              case 8:
                if ( node->opcode != 8
                  || (node->flags_candidate & 8) != 0 )
                {
                  goto LABEL_139;
                }
                switch ( source_base )
                {
                  case 2:
                  case 3:
                  case 4:
                  case 9:
                    node = backend_convert_expression_type(
                             node,
                             (type_header->kind_qualifiers & 0x20) ? &unsigned_long_type_header : &long_type_header);
                    type_header = &node->type_header;
                    goto LABEL_110;
                  case 5:
LABEL_110:
                    {
                      unsigned int converted_words[2];
                      integer_to_double(converted_words, (int)node->value_or_left_1c,
                                        (node->type_header.kind_qualifiers & 0x20) == 0);
                      node->value_or_left_1c = converted_words[0];
                      node->value_hi_or_right_20 = converted_words[1];
                    }
                    goto LABEL_111;
                  case 6:
                  case 7:
                  case 8:
LABEL_111:
                    if ( ccm_type_widths[target_base] == 4 )
                      round_node_float_constant(node);
                    break;
                  case 256:
                    goto LABEL_108;
                  default:
                    break;
                }
                copy_words8(node, target_type);
                return node;
              case 9:
                target_base = enum_kind_code(target_type) & 0xF;
LABEL_64:
                target_size = ccm_type_widths[target_base];
                switch ( source_base )
                {
                  case 2:
                  case 3:
                  case 4:
                  case 5:
                    goto LABEL_95;
                  case 6:
                  case 7:
                  case 8:
                    if ( node->opcode != 8
                      || (node->flags_candidate & 8) != 0 )
                    {
                      goto LABEL_139;
                    }
                    {
                      const unsigned int source_words[] = {node->value_or_left_1c, node->value_hi_or_right_20};
                      double_to_integer(&integer_word, source_words);
                    }
                    type_header = &node->type_header;
                    node->value_or_left_1c = integer_word;
                    source_base = 5;
                    type_header->kind_qualifiers = 5;
                    type_header->derivation_count = 0;
                    normalize_constant((SdsNodeCandidate *)type_header);
                    goto LABEL_69;
                  case 9:
LABEL_69:
                    if ( source_base == 9 )
                      source_base = enum_kind_code(type_header) & 0xF;
LABEL_95:
                    switch ( node->opcode )
                    {
                      case 8:
                        if ( (node->flags_candidate & 8) != 0 )
                          goto LABEL_139;
                        type_header = &node->type_header;
                        folded_value = fold_to_width(
                                                               node->value_or_left_1c,
                                                               8 * target_size,
                                                               target_signed);
                        node->value_or_left_1c = folded_value;
                        copy_words8(type_header, target_type);
                        converted_node = node;
                        break;
                      case 0xA:
                        if ( !register_class_fits(target_type, node) )
                          goto LABEL_139;
                        copy_words8(node, target_type);
                        converted_node = node;
                        break;
                      case 0x10:
                      case 0x11:
                      case 0x48:
                      case 0x4A:
                      case 0x52:
                      case 0x53:
                      case 0x54:
                      case 0x55:
                        if ( ccm_type_widths[source_base] > target_size )
                        {
                          work_type = (SdsTypeHeaderCandidate){.kind_qualifiers = target_base | target_type->kind_qualifiers & 0x20};
                          inner_node = backend_convert_expression_type((SdsNodeCandidate *)node->value_or_left_1c, &work_type);
                          type_header = &node->type_header;
                          node->value_or_left_1c = (unsigned int)inner_node;
                          if ( (backend_opcode_class_flags[(signed char)node->opcode] & 0x40) != 0
                            && node->opcode != 82 )
                          {
                            opcode = (signed char)node->opcode;
                            converted_right = backend_convert_expression_type((SdsNodeCandidate *)node->value_hi_or_right_20, &work_type);
                            inner_node = make_binary_folded(opcode, inner_node, converted_right);
                            type_header = &node->type_header;
                            copy_words48((ccm1q_node_candidate *)node, (const ccm1q_node_candidate *)inner_node);
                          }
                          copy_words8(type_header, &work_type);
                        }
                        goto LABEL_139;
                      case 0x13:
                        target_size = low_part_offset(target_type, type_header);
                        if ( target_size < 0 )
                          goto LABEL_139;
                        copy_words8(&work_type, &((SdsNodeCandidate *)node->value_or_left_1c)->type_header);
                        inner_node = make_typed_constant(target_size, &work_type);
                        work_type.kind_qualifiers = 0;
                        work_type.derivation_count = 1;
                        work_type.derivation_index = -4;
                        type_header = &node->type_header;
                        copy_words8((_DWORD *)node->value_or_left_1c, &work_type);
                        inner_node = ccm1q_construct_72((SdsNodeCandidate *)node->value_or_left_1c, inner_node);
                        type_header = &node->type_header;
                        node->value_or_left_1c = (unsigned int)inner_node;
                        copy_words8(type_header, target_type);
                        converted_node = node;
                        break;
                      case 0x19:
                        if ( ccm_type_widths[source_base] > target_size )
                        {
                          inner_node = (SdsNodeCandidate *)node->value_or_left_1c;
                          copy_words8(&work_type, inner_node);
                          if ( !ccm_header_is_integer(&work_type) || header_is_bit_field(&work_type) )
                          {
                            type_header = &node->type_header;
                          }
                          else
                          {
                            convert_operand_size = backend_type_size_bytes(&work_type);
                            if ( convert_operand_size < target_size )
                            {
                              type_header = &node->type_header;
                              node->type_header.kind_qualifiers &= 0xF0u;
                              target_integer_kind = integer_kind_code(target_type);
                              type_header->kind_qualifiers |= target_integer_kind & 0xF;
                            }
                            else
                            {
                              node = inner_node;
                              type_header = &inner_node->type_header;
                            }
                          }
                        }
                        goto LABEL_139;
                      case 0x4C:
                      case 0x4D:
                        factor_size = backend_type_size_bytes((SdsTypeHeaderCandidate *)node->value_or_left_1c);
                        if ( factor_size == target_size )
                        {
                          work_type = (SdsTypeHeaderCandidate){.kind_qualifiers = target_base | target_type->kind_qualifiers & 0x20};
                          type_header = &node->type_header;
                          node->opcode = 74;
                          copy_words8(type_header, &work_type);
                        }
                        goto LABEL_139;
                      default:
                        goto LABEL_139;
                    }
                    break;
                  case 256:
                    type_header = &node->type_header;
                    if ( saved_address_conversion )
                    {
                      node->flags_candidate |= 4u;
                      node->preserved_type_class_or_unknown_2c = backend_type_class(type_header);
                    }
                    if ( node->opcode != 8
                      || (node->flags_candidate & 8) != 0 )
                    {
                      goto LABEL_139;
                    }
                    type_header = &node->type_header;
                    pointer_fold_size = target_size;
                    pointer_constant_class = backend_type_class(&node->type_header);
                    fold_pointer_constant(&node->value_or_left_1c, pointer_constant_class, pointer_fold_size);
                    copy_words8(type_header, target_type);
                    normalize_constant((SdsNodeCandidate *)type_header);
                    converted_node = node;
                    break;
                  default:
                    goto LABEL_139;
                }
                break;
              case 10:
                if ( opt_50_dialect && convert_struct_value(target_type, &node, 0) )
                {
                  converted_node = node;
                }
                else
                {
                  report_error_with_two_texts(str_cannot_cast, (int)cast_word_to, (int)base_type_names[target_base]);
                  converted_node = make_int_constant(0);
                }
                break;
              case 11:
                work_type = (SdsTypeHeaderCandidate){.kind_qualifiers = bit_field_kind_code(target_type)};
                converted_node = backend_convert_expression_type(node, &work_type);
                break;
              default:
                goto LABEL_139;
            }
          }
        }
        else
        {
          report_error_with_two_texts(str_cannot_cast, (int)cast_word_from, (int)(source_base == 768 ? str_array_004b4f70 : str_function_004b4f78));
          aggregate_source_target = target_type;
          zero_for_aggregate_source = make_int_constant(0);
          return backend_convert_expression_type(zero_for_aggregate_source, aggregate_source_target);
        }
      }
      else
      {
        report_error_with_two_texts(str_cannot_cast, (int)cast_word_from, (int)base_type_names[source_base]);
        bad_source_target = target_type;
        zero_for_bad_source = make_int_constant(0);
        return backend_convert_expression_type(zero_for_bad_source, bad_source_target);
      }
    }
    else
    {
      return node;
    }
  }
  return converted_node;
}
