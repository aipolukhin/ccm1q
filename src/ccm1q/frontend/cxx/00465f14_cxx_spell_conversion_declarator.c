/* 00465f14 cxx_spell_conversion_declarator (READ: IDA. Spells pointer, reference, array and function derivations in the conversion operator encoding.) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern void __cdecl cxx_prepend_conversion_indirection(char *, const char *, const char *, char) __asm__("FUN_0046623d");
extern char str_cxx_conversion_pointer_owner_empty[] __asm__("DAT_004a8c84");
extern char str_cxx_conversion_pointer[] __asm__("DAT_004a8c80");
extern char str_cxx_conversion_reference_owner_empty[] __asm__("DAT_004a8c8c");
extern char str_cxx_conversion_reference[] __asm__("DAT_004a8c88");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern char *__cdecl cxx_class_name_text(SdsNominalRecordCandidate *class_record) __asm__("FUN_0042f43f");
extern char str_cxx_conversion_member_pointer[] __asm__("DAT_004a8c90");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
extern char str_cxx_conversion_array_group_open[] __asm__("DAT_004a8c94");
extern void __cdecl cxx_append_conversion_spelling(char *, const char *) __asm__("FUN_004664dd");
extern char str_cxx_conversion_array_group_close[] __asm__("DAT_004a8c98");
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *source, SdsTypeHeaderCandidate *destination) __asm__("FUN_00486a80");
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857d4");
extern int __cdecl backend_type_size_bytes(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004866cd");
extern char str_cxx_conversion_function_group_open[] __asm__("DAT_004a8c9c");
extern char str_cxx_conversion_function_group_close[] __asm__("DAT_004a8ca0");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern void __cdecl cxx_spell_conversion_formals(char *Destination, SdsNominalRecordCandidate *cursor) __asm__("FUN_004662d0");
extern char str_cxx_conversion_member_prefix_separator[] __asm__("DAT_004a8ca4");
void __cdecl cxx_spell_conversion_declarator(char *spelling, SdsTypeHeaderCandidate *type_header) __asm__("FUN_00465f14");

void __cdecl cxx_spell_conversion_declarator(char *spelling, SdsTypeHeaderCandidate *type_header)
{
  SdsTypeDescriptorCandidate *class_descriptor;
  char *class_name;
  signed int array_size;
  SdsNominalRecordCandidate *parameters;
  char pointer_qualifiers;
  int standalone_declarator;
  int digit_cursor;
  int open_bracket;
  unsigned int element_count;
  SdsTypeHeaderCandidate element_type;
  char digit_buffer[256];
  unsigned int digit;
  unsigned int derivation_kind;
  int previous_indirection;

  *spelling = 0;
  standalone_declarator = 1;
  previous_indirection = 0;
  while ( 1 )
  {
    derivation_kind = ccm_derivation_kind(type_header);
    if ( !derivation_kind )
      break;
    if ( ((unsigned char)derivation_kind & 4) != 0 )
    {
      cxx_prepend_conversion_indirection(spelling, str_cxx_conversion_pointer_owner_empty, str_cxx_conversion_pointer, (unsigned char)derivation_kind);
      standalone_declarator = 0;
      previous_indirection = derivation_kind;
    }
    else if ( ((unsigned char)derivation_kind & 8) != 0 )
    {
      cxx_prepend_conversion_indirection(spelling, str_cxx_conversion_reference_owner_empty, str_cxx_conversion_reference, (unsigned char)derivation_kind);
      standalone_declarator = 0;
      previous_indirection = derivation_kind;
    }
    else if ( ((unsigned char)derivation_kind & 0x10) != 0 )
    {
      pointer_qualifiers = (unsigned char)derivation_kind;
      class_descriptor = struct_descriptor(type_header);
      class_name = cxx_class_name_text((SdsNominalRecordCandidate *)class_descriptor);
      cxx_prepend_conversion_indirection(spelling, class_name, str_cxx_conversion_member_pointer, pointer_qualifiers);
      standalone_declarator = 0;
      previous_indirection = derivation_kind;
    }
    else if ( derivation_kind == 3 )
    {
      if ( !standalone_declarator )
      {
        lib_strcpy(digit_buffer, spelling);
        lib_strcpy(spelling, str_cxx_conversion_array_group_open);
        cxx_append_conversion_spelling(spelling, digit_buffer);
        cxx_append_conversion_spelling(spelling, str_cxx_conversion_array_group_close);
      }
      ccm_header_base_step(type_header, &element_type);
      array_size = ccm_header_mode_word(type_header);
      element_count = array_size / backend_type_size_bytes(&element_type);
      digit_cursor = 16;
      /* The closing bracket in the original starts 16 bytes into the buffer. */
      lib_strcpy(digit_buffer + 16, "]");
      do
      {
        digit = element_count % 0xA;
        element_count /= 0xAu;
        digit_buffer[--digit_cursor] = digit + 48;
      }
      while ( element_count );
      open_bracket = digit_cursor - 1;
      digit_buffer[open_bracket] = 91;
      cxx_append_conversion_spelling(spelling, &digit_buffer[open_bracket]);
      standalone_declarator = 1;
    }
    else if ( derivation_kind == 2 )
    {
      if ( !standalone_declarator )
      {
        lib_strcpy(digit_buffer, spelling);
        lib_strcpy(spelling, str_cxx_conversion_function_group_open);
        cxx_append_conversion_spelling(spelling, digit_buffer);
        cxx_append_conversion_spelling(spelling, str_cxx_conversion_function_group_close);
      }
      parameters = (SdsNominalRecordCandidate *)ccm_function_descriptor(type_header);
      cxx_spell_conversion_formals(digit_buffer, parameters);
      cxx_append_conversion_spelling(spelling, digit_buffer);
      standalone_declarator = 1;
    }
    ccm_header_base_step(type_header, type_header);
  }
  if ( (previous_indirection & 0x10) != 0 )
  {
    lib_strcpy(digit_buffer, spelling);
    lib_strcpy(spelling, str_cxx_conversion_member_prefix_separator);
    cxx_append_conversion_spelling(spelling, digit_buffer);
  }
}
