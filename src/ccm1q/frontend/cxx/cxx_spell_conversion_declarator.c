/* Spells pointer, reference, array and function derivations in the conversion operator encoding. */
#include "compiler_abi.h"
extern int __cdecl ccm_derivation_kind(SdsTypeHeader *type_header);
extern void __cdecl cxx_prepend_conversion_indirection(char *, const char *, const char *, char);
extern char str_cxx_conversion_pointer_owner_empty[];
extern char str_cxx_conversion_pointer[];
extern char str_cxx_conversion_reference_owner_empty[];
extern char str_cxx_conversion_reference[];
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern char *__cdecl cxx_class_name_text(SdsSymbol *class_record);
extern char str_cxx_conversion_member_pointer[];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char str_cxx_conversion_array_group_open[];
extern void __cdecl cxx_append_conversion_spelling(char *, const char *);
extern char str_cxx_conversion_array_group_close[];
extern void __cdecl ccm_header_base_step(SdsTypeHeader *source, SdsTypeHeader *destination);
extern unsigned int __cdecl ccm_header_mode_word(SdsTypeHeader *type_header);
extern int __cdecl backend_type_size_bytes(SdsTypeHeader *type_header);
extern char str_cxx_conversion_function_group_open[];
extern char str_cxx_conversion_function_group_close[];
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern void __cdecl cxx_spell_conversion_formals(char *Destination, SdsSymbol *cursor);
extern char str_cxx_conversion_member_prefix_separator[];
void __cdecl cxx_spell_conversion_declarator(char *spelling, SdsTypeHeader *type_header);

void __cdecl cxx_spell_conversion_declarator(char *spelling, SdsTypeHeader *type_header)
{
  SdsTypeDescriptor *class_descriptor;
  char *class_name;
  signed int array_size;
  SdsSymbol *parameters;
  char pointer_qualifiers;
  int standalone_declarator;
  int digit_cursor;
  int open_bracket;
  unsigned int element_count;
  SdsTypeHeader element_type;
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
      class_name = cxx_class_name_text((SdsSymbol *)class_descriptor);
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
      parameters = (SdsSymbol *)ccm_function_descriptor(type_header);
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
