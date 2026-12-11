/* 0040c91a make_binary_folded (READ: binary node builder: constants folded, a constant first operand swapped, identities x+0 x&-1 x^-1 x*0, (x+c1)+c2 reassociated, the constant order (MUL first, ADD if |c| > add_constant_first_threshold)) */
#include "ccm1q_raw.h"
extern _DWORD __cdecl ccm_add_fp(unsigned int *, unsigned int *, SdsDerivationEntryCandidate **) __asm__("FUN_0048f97a");
extern int __cdecl ccm_header_is_integer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485a6d");
extern _DWORD __cdecl ccm_multiply_fp(unsigned int *, unsigned int *, SdsDerivationEntryCandidate **) __asm__("FUN_0048fdef");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern int __cdecl integer_kind_code(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486ebb");
extern BOOL __cdecl fits_kind(int, int, int) __asm__("FUN_0048f683");
extern __int16 ccm_type_widths[] __asm__("DAT_004bdb80");
extern int low_bit_masks[34] __asm__("DAT_004b5550");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl make_complement(SdsNodeCandidate *node) __asm__("FUN_0048b447");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern _DWORD __cdecl ccm1q_construct_49_50(int, SdsNodeCandidate *, SdsNodeCandidate *) __asm__("FUN_0040d010");
extern BOOL __cdecl nonzero(_DWORD *) __asm__("FUN_0048f850");
extern BOOL __cdecl ccm_header_is_floating(_BYTE *) __asm__("FUN_00485b0e");
extern int add_constant_first_threshold __asm__("DAT_004ae820");
extern char keep_single_bit_constant_second __asm__("DAT_004ae82c");
extern int __cdecl is_single_bit_in(int, int, int) __asm__("FUN_0040cfb8");
extern int __cdecl make_node(char, int, int, int) __asm__("FUN_0040b6ba");
SdsNodeCandidate *__cdecl make_binary_folded(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second) __asm__("FUN_0040c91a");

SdsNodeCandidate *__cdecl make_binary_folded(int opcode, SdsNodeCandidate *first, SdsNodeCandidate *second)
{
  SdsNodeCandidate *complemented_first; // eax
  SdsNodeCandidate *converted_inner_constant; // [esp-8h] [ebp-60h]
  int addend_is_left; // [esp+14h] [ebp-44h]
  BOOL addend_is_right; // [esp+18h] [ebp-40h]
  SdsNodeCandidate *constant_operand; // [esp+1Ch] [ebp-3Ch]
  unsigned int constant_magnitude; // [esp+20h] [ebp-38h]
  int constant_value; // [esp+24h] [ebp-34h]
  SdsNodeCandidate *inner_constant; // [esp+2Ch] [ebp-2Ch]
  SdsNodeCandidate *inner_operand; // [esp+30h] [ebp-28h]
  SdsNodeCandidate *converted_inner_operand; // [esp+30h] [ebp-28h]
  int folded_addend; // [esp+34h] [ebp-24h]
  char addend_kind_code; // [esp+38h] [ebp-20h]
  SdsTypeHeaderCandidate *addend_constant; // [esp+3Ch] [ebp-1Ch]
  SdsNodeCandidate *leading_constant; // [esp+40h] [ebp-18h]
  SdsNodeCandidate *first_node; // [esp+44h] [ebp-14h]
  SdsTypeHeaderCandidate operand_type; // [esp+48h] [ebp-10h] BYREF
  int all_ones_mask; // [esp+50h] [ebp-8h]
  SdsTypeHeaderCandidate *second_type; // [esp+54h] [ebp-4h]

  while ( 1 )
  {
    first_node = first;
    second_type = &second->type_header;
    if ( first->opcode == 8
      && (first->flags_candidate & 8) == 0
      && LOBYTE(second_type[1].derivation_index) == 8
      && (*(_WORD *)&second_type[1].kind_qualifiers & 8) == 0 )
    {
      switch ( opcode )
      {
        case 'H':
          if ( ccm_header_is_integer(&first->type_header) )
            first->value_or_left_1c += (unsigned int)second_type[3].derivation_table;
          else
            ccm_add_fp(&first->value_or_left_1c, &first->value_or_left_1c, &second_type[3].derivation_table);
          break;
        case 'J':
          if ( ccm_header_is_integer(&first->type_header) )
            first->value_or_left_1c *= (unsigned int)second_type[3].derivation_table;
          else
            ccm_multiply_fp(&first->value_or_left_1c, &first->value_or_left_1c, &second_type[3].derivation_table);
          break;
        case 'S':
          first->value_or_left_1c &= (unsigned int)second_type[3].derivation_table;
          break;
        case 'T':
          first->value_or_left_1c ^= (unsigned int)second_type[3].derivation_table;
          break;
        case 'U':
          first->value_or_left_1c |= (unsigned int)second_type[3].derivation_table;
          break;
        default:
          break;
      }
      normalize_constant(first);
      return first;
    }
    if ( first->opcode == 8 )
    {
      leading_constant = first;
      first = second;
      second = leading_constant;
      first_node = first;
      second_type = &leading_constant->type_header;
    }
    if ( LOBYTE(second_type[1].derivation_index) == 8
      && (*(_WORD *)&second_type[1].kind_qualifiers & 8) == 0
      && ccm_header_is_integer(second_type) )
    {
      if ( second_type[3].derivation_table )
      {
        if ( opcode == 72 && ccm_header_is_integer(&first_node->type_header) && first_node->opcode == 72 )
        {
          addend_constant = (SdsTypeHeaderCandidate *)first_node->value_hi_or_right_20;
          addend_is_right = LOBYTE(addend_constant[1].derivation_index) == 8
            && (*(_WORD *)&addend_constant[1].kind_qualifiers & 8) == 0;
          if ( addend_is_right
            || ((addend_constant = (SdsTypeHeaderCandidate *)first->value_or_left_1c,
                 LOBYTE(addend_constant[1].derivation_index) != 8)
             || (*(_WORD *)&addend_constant[1].kind_qualifiers & 8) != 0
              ? (addend_is_left = 0)
              : (addend_is_left = 1),
                addend_is_left) )
          {
            folded_addend = (int)addend_constant[3].derivation_table + second->value_or_left_1c;
            addend_kind_code = integer_kind_code(addend_constant);
            if ( (addend_kind_code & 0xF) != 0 )
            {
              if ( fits_kind(folded_addend, 8 * ccm_type_widths[addend_kind_code & 0xF], (addend_kind_code & 0x20) == 0) )
              {
                addend_constant[3].derivation_table = (SdsDerivationEntryCandidate *)folded_addend;
                return first;
              }
            }
          }
        }
        first_node = first;
        second_type = &second->type_header;
        all_ones_mask = low_bit_masks[8 * backend_type_size_bytes(&second->type_header)];
        if ( (all_ones_mask & (int)second_type[3].derivation_table) == all_ones_mask )
        {
          if ( opcode == 83 )
            return first;
          if ( opcode == 84 )
          {
            copy_words8(&operand_type, first);
            complemented_first = (SdsNodeCandidate *)make_complement(first);
            return backend_convert_expression_type(complemented_first, &operand_type);
          }
        }
      }
      else
      {
        if ( opcode == 72 || opcode == 85 || opcode == 84 )
          return first;
        if ( opcode == 83 || opcode == 74 )
          return (SdsNodeCandidate *)ccm1q_construct_49_50(49, first, second);
      }
    }
    else if ( LOBYTE(second_type[1].derivation_index) == 8
           && (*(_WORD *)&second_type[1].kind_qualifiers & 8) == 0
           && !nonzero(&second_type[3].derivation_table) )
    {
      if ( opcode == 72 )
        return first;
      if ( opcode == 74 )
        return (SdsNodeCandidate *)ccm1q_construct_49_50(49, first, second);
    }
    if ( (char)first_node->opcode != opcode
      || (opcode == 72 || opcode == 74) && first_node->flags_or_third_24 && ccm_header_is_floating(first_node)
      || LOBYTE(second_type[1].derivation_index) != 8
      || (*(_WORD *)&second_type[1].kind_qualifiers & 8) != 0 )
    {
      break;
    }
    inner_operand = (SdsNodeCandidate *)first_node->value_or_left_1c;
    inner_constant = (SdsNodeCandidate *)first_node->value_hi_or_right_20;
    if ( inner_operand->opcode == 8 )
    {
      inner_operand = (SdsNodeCandidate *)first_node->value_hi_or_right_20;
      inner_constant = (SdsNodeCandidate *)first_node->value_or_left_1c;
    }
    if ( inner_constant->opcode != 8 || (inner_constant->flags_candidate & 8) != 0 )
      break;
    copy_words8(&operand_type, second);
    converted_inner_operand = backend_convert_expression_type(inner_operand, &operand_type);
    converted_inner_constant = backend_convert_expression_type(inner_constant, &operand_type);
    second = make_binary_folded(opcode, converted_inner_constant, second);
    first = converted_inner_operand;
  }
  second_type = &second->type_header;
  if ( second->opcode == 8 && (*(_WORD *)&second_type[1].kind_qualifiers & 8) == 0 && ccm_header_is_integer(second_type) )
  {
    constant_value = (int)second_type[3].derivation_table;
    constant_magnitude = constant_value;
    if ( constant_value < 0 )
      constant_magnitude = -constant_value;
    if ( opcode == 74
      || opcode == 72 && constant_magnitude > add_constant_first_threshold
      || opcode != 72
      && (!keep_single_bit_constant_second
       || !is_single_bit_in(constant_value, 0, 32)
       && !is_single_bit_in(~constant_value, 0, 32)) )
    {
      constant_operand = second;
      second = first;
      first = constant_operand;
    }
  }
  return (SdsNodeCandidate *)make_node(opcode, (int)first, (int)second, (int)second);
}
