/* 00465aac cxx_spell_operator_name (READ: IDA. Maps operator tokens to spelling or constructs the identifier from a conversion type.) */
#include "ccm1q_raw.h"
extern int cxx_conversion_spelling_diagnosed __asm__("DAT_004b87a0");
extern _DWORD __cdecl copy_words8(_DWORD *, const _DWORD *) __asm__("FUN_004291da");
extern void __cdecl cxx_spell_conversion_declarator(char *, SdsTypeHeaderCandidate *) __asm__("FUN_00465f14");
extern void __cdecl cxx_spell_conversion_base_type(char *Destination, SdsTypeHeaderCandidate *type_header) __asm__("FUN_004663c8");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_cxx_operator_conversion_prefix[] __asm__("s_operator_004a8c60");
extern char __cdecl cxx_append_identifier_component(char *name_component) __asm__("FUN_0042eef0");
extern char str_cxx_operator_less_than[] __asm__("DAT_004a8bf4");
extern char str_cxx_operator_greater_than[] __asm__("DAT_004a8bf8");
extern char str_cxx_operator_plus[] __asm__("DAT_004a8bc8");
extern char str_cxx_operator_minus[] __asm__("DAT_004a8bcc");
extern char str_cxx_operator_and[] __asm__("DAT_004a8be0");
extern char str_cxx_operator_or[] __asm__("DAT_004a8be4");
extern char str_cxx_operator_multiply[] __asm__("DAT_004a8bd0");
extern char str_cxx_operator_divide[] __asm__("DAT_004a8bd4");
extern char str_cxx_operator_remainder[] __asm__("DAT_004a8bd8");
extern char str_cxx_operator_xor[] __asm__("DAT_004a8bdc");
extern char str_cxx_operator_assign[] __asm__("DAT_004a8bf0");
extern char str_cxx_operator_logical_not[] __asm__("DAT_004a8bec");
extern char str_cxx_operator_call[] __asm__("DAT_004a8c58");
extern char str_cxx_operator_subscript[] __asm__("DAT_004a8c5c");
extern char str_cxx_operator_less_equal[] __asm__("DAT_004a8c34");
extern char str_cxx_operator_greater_equal[] __asm__("DAT_004a8c38");
extern char str_cxx_operator_add_assign[] __asm__("DAT_004a8bfc");
extern char str_cxx_operator_subtract_assign[] __asm__("DAT_004a8c00");
extern char str_cxx_operator_and_assign[] __asm__("DAT_004a8c14");
extern char str_cxx_operator_or_assign[] __asm__("DAT_004a8c18");
extern char str_cxx_operator_multiply_assign[] __asm__("DAT_004a8c04");
extern char str_cxx_operator_divide_assign[] __asm__("DAT_004a8c08");
extern char str_cxx_operator_remainder_assign[] __asm__("DAT_004a8c0c");
extern char str_cxx_operator_xor_assign[] __asm__("DAT_004a8c10");
extern char str_cxx_operator_equal[] __asm__("DAT_004a8c2c");
extern char str_cxx_operator_not_equal[] __asm__("DAT_004a8c30");
extern char str_cxx_operator_arrow[] __asm__("DAT_004a8c50");
extern char str_cxx_operator_left_shift[] __asm__("DAT_004a8c1c");
extern char str_cxx_operator_right_shift[] __asm__("DAT_004a8c20");
extern char str_cxx_operator_increment[] __asm__("DAT_004a8c44");
extern char str_cxx_operator_decrement[] __asm__("DAT_004a8c48");
extern char str_cxx_operator_logical_and[] __asm__("DAT_004a8c3c");
extern char str_cxx_operator_logical_or[] __asm__("DAT_004a8c40");
extern char str_cxx_operator_complement[] __asm__("DAT_004a8be8");
extern char str_cxx_operator_comma[] __asm__("DAT_004a8c4c");
extern char str_cxx_operator_left_shift_assign[] __asm__("DAT_004a8c28");
extern char str_cxx_operator_right_shift_assign[] __asm__("DAT_004a8c24");
extern char str_cxx_operator_arrow_star[] __asm__("DAT_004a8c54");
extern char str_cxx_operator_delete[] __asm__("s_delete_004a8bc0");
extern char str_cxx_operator_new[] __asm__("DAT_004a8bb8");
extern char __cdecl ccm_template_error(char *message) __asm__("FUN_0048e300") __attribute__((noreturn));
extern char str_opname[] __asm__("s_opname_004a8c6c");
extern char str_cxx_operator_prefix[] __asm__("s_operator_004a8c74");
void __cdecl cxx_spell_operator_name(int operator_token, const SdsTypeHeaderCandidate *conversion_type) __asm__("FUN_00465aac");

void __cdecl cxx_spell_operator_name(int operator_token, const SdsTypeHeaderCandidate *conversion_type)
{
  char *operator_spelling;
  SdsTypeHeaderCandidate type_copy;
  char derivation_spelling[256];
  char base_spelling[256];

  switch ( operator_token )
  {
    case 0:
      cxx_conversion_spelling_diagnosed = 0;
      copy_words8((_DWORD *)&type_copy, (const _DWORD *)conversion_type);
      cxx_spell_conversion_declarator(derivation_spelling, &type_copy);
      cxx_spell_conversion_base_type(base_spelling, &type_copy);
      lib_strcpy(&identifier_text, str_cxx_operator_conversion_prefix);
      cxx_append_identifier_component(base_spelling);
      cxx_append_identifier_component(derivation_spelling);
      return;
    case 1:
      operator_spelling = str_cxx_operator_less_than;
      goto publish_spelling;
    case 2:
      operator_spelling = str_cxx_operator_greater_than;
      goto publish_spelling;
    case 3:
      operator_spelling = str_cxx_operator_plus;
      goto publish_spelling;
    case 4:
      operator_spelling = str_cxx_operator_minus;
      goto publish_spelling;
    case 5:
      operator_spelling = str_cxx_operator_and;
      goto publish_spelling;
    case 6:
      operator_spelling = str_cxx_operator_or;
      goto publish_spelling;
    case 7:
      operator_spelling = str_cxx_operator_multiply;
      goto publish_spelling;
    case 8:
      operator_spelling = str_cxx_operator_divide;
      goto publish_spelling;
    case 9:
      operator_spelling = str_cxx_operator_remainder;
      goto publish_spelling;
    case 10:
      operator_spelling = str_cxx_operator_xor;
      goto publish_spelling;
    case 11:
      operator_spelling = str_cxx_operator_assign;
      goto publish_spelling;
    case 12:
      operator_spelling = str_cxx_operator_logical_not;
      goto publish_spelling;
    case 13:
      operator_spelling = str_cxx_operator_call;
      goto publish_spelling;
    case 15:
      operator_spelling = str_cxx_operator_subscript;
      goto publish_spelling;
    case 17:
      operator_spelling = str_cxx_operator_less_equal;
      goto publish_spelling;
    case 18:
      operator_spelling = str_cxx_operator_greater_equal;
      goto publish_spelling;
    case 19:
      operator_spelling = str_cxx_operator_add_assign;
      goto publish_spelling;
    case 20:
      operator_spelling = str_cxx_operator_subtract_assign;
      goto publish_spelling;
    case 21:
      operator_spelling = str_cxx_operator_and_assign;
      goto publish_spelling;
    case 22:
      operator_spelling = str_cxx_operator_or_assign;
      goto publish_spelling;
    case 23:
      operator_spelling = str_cxx_operator_multiply_assign;
      goto publish_spelling;
    case 24:
      operator_spelling = str_cxx_operator_divide_assign;
      goto publish_spelling;
    case 25:
      operator_spelling = str_cxx_operator_remainder_assign;
      goto publish_spelling;
    case 26:
      operator_spelling = str_cxx_operator_xor_assign;
      goto publish_spelling;
    case 27:
      operator_spelling = str_cxx_operator_equal;
      goto publish_spelling;
    case 28:
      operator_spelling = str_cxx_operator_not_equal;
      goto publish_spelling;
    case 31:
      operator_spelling = str_cxx_operator_arrow;
      goto publish_spelling;
    case 33:
      operator_spelling = str_cxx_operator_left_shift;
      goto publish_spelling;
    case 34:
      operator_spelling = str_cxx_operator_right_shift;
      goto publish_spelling;
    case 35:
      operator_spelling = str_cxx_operator_increment;
      goto publish_spelling;
    case 36:
      operator_spelling = str_cxx_operator_decrement;
      goto publish_spelling;
    case 37:
      operator_spelling = str_cxx_operator_logical_and;
      goto publish_spelling;
    case 38:
      operator_spelling = str_cxx_operator_logical_or;
      goto publish_spelling;
    case 41:
      operator_spelling = str_cxx_operator_complement;
      goto publish_spelling;
    case 44:
      operator_spelling = str_cxx_operator_comma;
      goto publish_spelling;
    case 49:
      operator_spelling = str_cxx_operator_left_shift_assign;
      goto publish_spelling;
    case 50:
      operator_spelling = str_cxx_operator_right_shift_assign;
      goto publish_spelling;
    case 52:
      operator_spelling = str_cxx_operator_arrow_star;
      goto publish_spelling;
    case 114:
      operator_spelling = str_cxx_operator_delete;
      goto publish_spelling;
    case 117:
      operator_spelling = str_cxx_operator_new;
      goto publish_spelling;
    default:
      ccm_template_error(str_opname);
publish_spelling:
      lib_strcpy(&identifier_text, str_cxx_operator_prefix);
      cxx_append_identifier_component(operator_spelling);
      return;
  }
}
