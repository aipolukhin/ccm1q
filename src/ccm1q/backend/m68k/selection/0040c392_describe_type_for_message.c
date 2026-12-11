/* 0040c392 describe_type_for_message (READ: a type's words for a warning, in the buffer DAT_004b70f8: a derived type by ccm_derivation_kind's bits (bit 4 a pointer: 'const ', 'volatile ' for bits 1, 2, then 'pointer'; another derivation '?'); a base type 'const ', 'volatile ', 'unsigned ' by qualifier bits 0x40, 0x80, 0x20, then base_type_names[kind & 0xf] (convert_for_assignment's casting warnings). Restored in Phase 3 (Hex-Rays export of an owned integrator IDB copy).) */
#include "ccm1q_raw.h"
extern char type_text_buffer __asm__("DAT_004b70f8");
extern int __cdecl ccm_derivation_kind(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004856d0");
extern char *__cdecl lib_strcat(char *Destination, const char *Source) __asm__("FUN_00496ef0");
extern char str_const_004a1ba4[] __asm__("s_const_004a1ba4");
extern char str_volatile_004a1bac[] __asm__("s_volatile_004a1bac");
extern char str_pointer[] __asm__("s_pointer_004a1bb8");
extern char ccm1q_ref_004a1bc0[] __asm__("DAT_004a1bc0");
extern char str_const_004a1bc4[] __asm__("s_const_004a1bc4");
extern char str_volatile_004a1bcc[] __asm__("s_volatile_004a1bcc");
extern char str_unsigned_004a1bd8[] __asm__("s_unsigned_004a1bd8");
extern const char *base_type_names[] __asm__("PTR_DAT_004b4eb0");
char *__cdecl describe_type_for_message(SdsTypeHeaderCandidate *type_header) __asm__("FUN_0040c392");

char *__cdecl describe_type_for_message(SdsTypeHeaderCandidate *type_header)
{
  char derivation_bits; // [esp+Ch] [ebp-4h]

  type_text_buffer = 0;
  if ( type_header->derivation_count )
  {
    derivation_bits = ccm_derivation_kind(type_header);
    if ( (derivation_bits & 4) != 0 )
    {
      if ( (derivation_bits & 1) != 0 )
        lib_strcat(&type_text_buffer, str_const_004a1ba4);
      if ( (derivation_bits & 2) != 0 )
        lib_strcat(&type_text_buffer, str_volatile_004a1bac);
      lib_strcat(&type_text_buffer, str_pointer);
    }
    else
    {
      lib_strcat(&type_text_buffer, ccm1q_ref_004a1bc0);
    }
  }
  else
  {
    if ( (type_header->kind_qualifiers & 0x40) != 0 )
      lib_strcat(&type_text_buffer, str_const_004a1bc4);
    if ( (type_header->kind_qualifiers & 0x80u) != 0 )
      lib_strcat(&type_text_buffer, str_volatile_004a1bcc);
    if ( (type_header->kind_qualifiers & 0x20) != 0 )
      lib_strcat(&type_text_buffer, str_unsigned_004a1bd8);
    lib_strcat(&type_text_buffer, base_type_names[type_header->kind_qualifiers & 0xF]);
  }
  return &type_text_buffer;
}
