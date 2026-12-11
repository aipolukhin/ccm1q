/* 0048ae77 take_address (READ: strings cannot take address of field / of register; INDIRECT(VARIABLE) marks the variable addressed) */
#include "ccm1q_raw.h"
extern int __cdecl type_base_code(_BYTE *) __asm__("FUN_0048593d");
extern int __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_cannot_take_address_of_field[] __asm__("s_cannot_take_address_of_field_004b4e38");
extern int __cdecl make_int_constant(int) __asm__("FUN_0045535c");
extern char str_cannot_take_address_of_register[] __asm__("s_cannot_take_address_of_register_004b4e18");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int __cdecl cxx_note_addressed_symbol(SdsNodeCandidate *, int) __asm__("FUN_0042e94b");
extern SdsNodeCandidate *__cdecl make_address_node(SdsTypeHeaderCandidate *source) __asm__("FUN_0048ae42");
extern char str_invalid_operand_to_take_address_o[] __asm__("s_invalid_operand_to_take_address_o_004b4df0");
extern char backend_opcode_class_flags[98] __asm__("DAT_004bd5a0");
SdsNodeCandidate *__cdecl take_address(int operand_address) __asm__("FUN_0048ae77");

SdsNodeCandidate *__cdecl take_address(int operand_address)
{
  int left_term; // [esp+Ch] [ebp-14h]
  int right_term; // [esp+10h] [ebp-10h]
  int variable_term; // [esp+14h] [ebp-Ch]
  int base_kind; // [esp+18h] [ebp-8h]
  int address_expression; // [esp+28h] [ebp+8h]

  base_kind = type_base_code((_BYTE *)operand_address);
  if ( base_kind == 11 )
  {
    ccm_raw_template_message(str_cannot_take_address_of_field);
    return (SdsNodeCandidate *)make_int_constant(0);
  }
  if ( *(_BYTE *)(operand_address + 10) == 19 )
  {
    address_expression = *(_DWORD *)(operand_address + 28);
    if ( *(_BYTE *)(address_expression + 10) == 9 || opt_50_dialect && (*(_BYTE *)(address_expression + 10) == 12 || *(_BYTE *)(address_expression + 10) == 13) )
    {
      if ( *(_BYTE *)(address_expression + 10) == 9 && (*(_BYTE *)(*(_DWORD *)(address_expression + 28) + 9) & 8) != 0 )
      {
        if ( !opt_50_dialect )
        {
LABEL_11:
          ccm_raw_template_message(str_cannot_take_address_of_register);
          return (SdsNodeCandidate *)make_int_constant(0);
        }
        *(_DWORD *)(*(_DWORD *)(address_expression + 28) + 8) &= ~0x800u;
      }
      if ( opt_50_dialect )
        cxx_note_addressed_symbol((SdsNodeCandidate *)address_expression, 0);
      else
        *(_DWORD *)(*(_DWORD *)(address_expression + 28) + 8) |= 0x400u;
    }
    else if ( *(_BYTE *)(address_expression + 10) == 72 )
    {
      left_term = *(_DWORD *)(address_expression + 28);
      right_term = *(_DWORD *)(address_expression + 32);
      variable_term = 0;
      if ( *(_BYTE *)(left_term + 10) == 9 && *(_BYTE *)(right_term + 10) == 8 )
      {
        variable_term = *(_DWORD *)(address_expression + 28);
      }
      else if ( *(_BYTE *)(right_term + 10) == 9 && *(_BYTE *)(left_term + 10) == 8 )
      {
        variable_term = *(_DWORD *)(address_expression + 32);
      }
      if ( variable_term )
      {
        if ( (*(_BYTE *)(*(_DWORD *)(variable_term + 28) + 9) & 8) != 0 )
        {
          if ( !opt_50_dialect )
            goto LABEL_11;
          *(_DWORD *)(*(_DWORD *)(variable_term + 28) + 8) &= ~0x800u;
        }
        if ( opt_50_dialect )
          cxx_note_addressed_symbol((SdsNodeCandidate *)variable_term, 0);
        else
          *(_DWORD *)(*(_DWORD *)(variable_term + 28) + 8) |= 0x400u;
      }
    }
    return (SdsNodeCandidate *)address_expression;
  }
  else if ( ((backend_opcode_class_flags[*(char *)(operand_address + 10)] & 2) != 0 || *(_BYTE *)(operand_address + 10) == 96 || *(_BYTE *)(operand_address + 10) == 97)
         && base_kind == 10
         || opt_50_dialect && cxx_note_addressed_symbol((SdsNodeCandidate *)operand_address, 1) )
  {
    return make_address_node((SdsTypeHeaderCandidate *)operand_address);
  }
  else
  {
    ccm_raw_template_message(str_invalid_operand_to_take_address_o);
    return (SdsNodeCandidate *)make_int_constant(0);
  }
}
