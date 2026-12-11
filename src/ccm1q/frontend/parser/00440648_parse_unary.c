/* 00440648 parse_unary (READ: prefix operators by token) */
#include "ccm1q_raw.h"
extern int next_token(void) __asm__("FUN_0041a750");
extern _DWORD __cdecl parse_unary_value(int) __asm__("FUN_004405fd");
extern _DWORD __cdecl make_unary_plus(SdsNodeCandidate *node) __asm__("FUN_0048b39e");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl cxx_resolve_unary_operator(int, SdsNodeCandidate **, _BYTE *, int) __asm__("FUN_0046449a");
extern _DWORD __cdecl make_negate(SdsNodeCandidate *node) __asm__("FUN_0048b28d");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_take_the_address_of_a_cas[] __asm__("s_cannot_take_the_address_of_a_cas_004a6858");
extern _DWORD __cdecl make_address_of(SdsNodeCandidate *) __asm__("FUN_0048b16c");
extern _DWORD __cdecl make_address_of_function(SdsNodeCandidate *) __asm__("FUN_0048b150");
extern int __cdecl make_indirection(_BYTE *) __asm__("FUN_0048b806");
extern int __cdecl make_logical_not(_BYTE *) __asm__("FUN_0048b62d");
extern _DWORD __cdecl make_increment(SdsNodeCandidate *, _DWORD, _DWORD) __asm__("FUN_0048b8e7");
extern _DWORD __cdecl make_complement(SdsNodeCandidate *node) __asm__("FUN_0048b447");
extern SdsNodeCandidate *__cdecl cxx_parse_new_expression(int global_scope) __asm__("FUN_0045fb42");
extern char str_type_definition_not_allowed_in_t[] __asm__("s_type_definition_not_allowed_in_t_004a6618");
extern _DWORD __cdecl parse_type_specifiers(SdsTypeHeaderCandidate *type_header, _BYTE *, _BYTE *, _DWORD) __asm__("FUN_00488640");
extern char str_storage_class_invalid_in_type_na[] __asm__("s_storage_class_invalid_in_type_na_004a65f0");
extern _DWORD __cdecl parse_declared_type(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_00437ce9");
extern _DWORD __cdecl parse_expression(int) __asm__("FUN_00441093");
extern int identifier_pending __asm__("DAT_004bc3f0");
extern int __cdecl copy_words8(_DWORD *, _DWORD *) __asm__("FUN_004291da");
extern _DWORD __cdecl expect_token(int) __asm__("FUN_0045519a");
extern int __cdecl unget_token(void) __asm__("FUN_0041a869");
extern int __cdecl sizeof_units(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0048656a");
extern char str_sizeof_has_value_zero[] __asm__("s_sizeof_has_value_zero_004a687c");
extern __int16 char_type_width __asm__("DAT_004bdb84");
extern int __cdecl make_typed_constant(int, _DWORD *) __asm__("FUN_004553a0");
extern SdsTypeHeaderCandidate *sizeof_result_type __asm__("DAT_004bd6f4");
extern void __cdecl normalize_constant(SdsNodeCandidate *node) __asm__("FUN_004545d9");
extern SdsNodeCandidate *__cdecl cxx_make_delete_expression(SdsNodeCandidate *operand, int global_scope, int array_delete) __asm__("FUN_00460491");
extern SdsTypeHeaderCandidate *__cdecl parse_postfix_expression(int a1, _BYTE *a2, int a3) __asm__("FUN_0043e553");
SdsNodeCandidate *__cdecl parse_unary(int parse_flags, _BYTE *pending_indirection) __asm__("FUN_00440648");

SdsNodeCandidate *__cdecl parse_unary(int parse_flags, _BYTE *pending_indirection)
{
  SdsNodeCandidate *result; // eax
  SdsTypeHeaderCandidate sizeof_type; // [esp+10h] [ebp-34h] BYREF
  _BYTE operand_indirection[4]; // [esp+18h] [ebp-2Ch] BYREF
  unsigned int size_value; // [esp+1Ch] [ebp-28h]
  _BYTE inline_flag[4]; // [esp+20h] [ebp-24h] BYREF
  int global_scope; // [esp+24h] [ebp-20h]
  int array_delete; // [esp+28h] [ebp-1Ch]
  _BYTE storage_class[4]; // [esp+2Ch] [ebp-18h] BYREF
  SdsNodeCandidate *operand; // [esp+30h] [ebp-14h] BYREF
  int token; // [esp+34h] [ebp-10h]
  int operand_flags; // [esp+38h] [ebp-Ch]
  SdsTypeHeaderCandidate specifier_type; // [esp+3Ch] [ebp-8h] BYREF

  *pending_indirection = 0;
  global_scope = 0;
  if ( (parse_flags & 1) != 0 )
    token = 57;
  else
    token = next_token();
  operand_flags = parse_flags & 4;
  switch ( token )
  {
    case 3:
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsNodeCandidate *)make_unary_plus(operand);
      break;
    case 4:
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsNodeCandidate *)make_negate(operand);
      break;
    case 5:
      operand = (SdsNodeCandidate *)parse_unary(operand_flags, operand_indirection);
      if ( (operand->flags_candidate & 0x100) != 0 )
        ccm_raw_template_message(str_cannot_take_the_address_of_a_cas);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, operand_indirection, 0) )
      {
        result = operand;
      }
      else
      {
        if ( operand_indirection[0] )
          operand = (SdsNodeCandidate *)make_address_of(operand);
        else
          operand = (SdsNodeCandidate *)make_address_of_function(operand);
        result = operand;
      }
      break;
    case 7:
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsNodeCandidate *)make_indirection(operand);
      break;
    case 12:
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsNodeCandidate *)make_logical_not(operand);
      break;
    case 35:
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsNodeCandidate *)make_increment(operand, 1, 0);
      break;
    case 36:
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsNodeCandidate *)make_increment(operand, 0, 0);
      break;
    case 41:
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      if ( opt_50_dialect && cxx_resolve_unary_operator(token, &operand, pending_indirection, 0) )
        result = operand;
      else
        result = (SdsNodeCandidate *)make_complement(operand);
      break;
    case 53:
      token = next_token();
      if ( token != 117 )
      {
        global_scope = 1;
        if ( token != 114 )
          goto LABEL_71;
        goto LABEL_65;
      }
      result = (SdsNodeCandidate *)cxx_parse_new_expression(1);
      break;
    case 88:
      if ( next_token() == 13 )
      {
        if ( parse_type_specifiers(&specifier_type, storage_class, inline_flag, 0) && opt_50_dialect )
          ccm_raw_template_message(str_type_definition_not_allowed_in_t);
        if ( storage_class[0] || inline_flag[0] )
          ccm_raw_template_message(str_storage_class_invalid_in_type_na);
        if ( specifier_type.kind_qualifiers )
        {
          parse_declared_type(&specifier_type, &sizeof_type, 2);
        }
        else
        {
          if ( identifier_pending )
          {
            operand = (SdsNodeCandidate *)parse_expression(operand_flags | 1);
            identifier_pending = 0;
          }
          else
          {
            operand = (SdsNodeCandidate *)parse_expression(operand_flags);
          }
          copy_words8(&sizeof_type, operand);
        }
        expect_token(14);
      }
      else
      {
        unget_token();
        operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
        copy_words8(&sizeof_type, operand);
      }
      size_value = sizeof_units(&sizeof_type);
      if ( !size_value )
        ccm_raw_template_message(str_sizeof_has_value_zero);
      if ( char_type_width > 1 )
        size_value /= (unsigned int)char_type_width;
      operand = (SdsNodeCandidate *)make_typed_constant(size_value, sizeof_result_type);
      normalize_constant(operand);
      result = operand;
      break;
    case 114:
LABEL_65:
      array_delete = 0;
      if ( next_token() == 15 )
      {
        expect_token(16);
        array_delete = 1;
      }
      else
      {
        unget_token();
      }
      operand = (SdsNodeCandidate *)parse_unary_value(operand_flags);
      result = (SdsNodeCandidate *)cxx_make_delete_expression(operand, global_scope, array_delete);
      break;
    case 117:
      result = (SdsNodeCandidate *)cxx_parse_new_expression(0);
      break;
    default:
LABEL_71:
      if ( (parse_flags & 1) == 0 )
        unget_token();
      result = (SdsNodeCandidate *)parse_postfix_expression(parse_flags, pending_indirection, global_scope);
      break;
  }
  return result;
}
