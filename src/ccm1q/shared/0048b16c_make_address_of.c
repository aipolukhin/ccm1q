/* 0048b16c make_address_of (READ: unary token 5 (&)) */
#include "ccm1q_raw.h"
extern _BYTE *__cdecl decay_operand(_BYTE *) __asm__("FUN_004899a0");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_need_pointer_operand_for_o_004b4f9c[] __asm__("s_need_pointer_operand_for_*,_->,_o_004b4f9c");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern int __cdecl header_is_pointer(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485bb3");
extern char str_cannot_take_address_of_register[] __asm__("s_cannot_take_address_of_register_004b4e18");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl cxx_note_addressed_symbol(SdsNodeCandidate *, int) __asm__("FUN_0042e94b");
int __cdecl make_address_of(_BYTE *operand) __asm__("FUN_0048b16c");

int __cdecl make_address_of(_BYTE *operand)
{
  SdsTypeHeaderCandidate *address_operand; // [esp+18h] [ebp+8h]

  address_operand = (SdsTypeHeaderCandidate *)decay_operand(operand);
  if ( !header_is_pointer(address_operand) )
  {
    ccm_raw_template_message(str_need_pointer_operand_for_o_004b4f9c);
    return make_int_constant(0);
  }
  if ( LOBYTE(address_operand[1].derivation_index) == 9
    || opt_50_dialect && (LOBYTE(address_operand[1].derivation_index) == 12 || LOBYTE(address_operand[1].derivation_index) == 13) )
  {
    if ( LOBYTE(address_operand[1].derivation_index) == 9 && (address_operand[3].derivation_table[1].kind_or_flags & 0x800) != 0 )
    {
      if ( !opt_50_dialect )
      {
        ccm_raw_template_message(str_cannot_take_address_of_register);
        return make_int_constant(0);
      }
      address_operand[3].derivation_table[1].kind_or_flags &= ~0x800u;
    }
    if ( opt_50_dialect )
      cxx_note_addressed_symbol((SdsNodeCandidate *)address_operand, 0);
    else
      address_operand[3].derivation_table[1].kind_or_flags |= 0x400u;
  }
  return (int)address_operand;
}
