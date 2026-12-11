/* 00434985 fcnargmrg (BINARY_PREFIX: strings fcnargmrg - ...) */
/* IDA 00434985. The argument merge clears bit 1 in the descriptor flags at +0x08 when processing case 4. */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_fcnargmrg_no_barg1[] __asm__("s_fcnargmrg_-_no_barg1_004a5da0");
extern char str_fcnargmrg_no_barg2[] __asm__("s_fcnargmrg_-_no_barg2_004a5db8");
extern _DWORD __cdecl descriptor_class_code(unsigned int) __asm__("FUN_00434d44");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern char identifier_text __asm__("DAT_004be4e0");
extern char str_fcnargmrg_xxxcbp[] __asm__("s_fcnargmrg_-_xxxCBp_004a5dd0");
extern _DWORD __cdecl parameter_bytes(SdsFunctionDescriptorCandidate *) __asm__("FUN_00488125");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char ccm1q_ref_004b4ab8 __asm__("DAT_004b4ab8");
extern char str_fcnargmrg_bad_category[] __asm__("s_fcnargmrg_-_bad_category_004a5de4");
void __cdecl fcnargmrg(SdsTypeHeaderCandidate *first_header, SdsTypeHeaderCandidate *second_header) __asm__("FUN_00434985");

void __cdecl fcnargmrg(SdsTypeHeaderCandidate *first_header, SdsTypeHeaderCandidate *second_header)
{
  int category; // eax
  int parameter_size; // eax
  unsigned int flags_and_argument_count_04; // [esp+10h] [ebp-18h]
  SdsFunctionDescriptorCandidate *descriptor; // [esp+14h] [ebp-14h]
  int first_descriptor_word; // [esp+18h] [ebp-10h]
  unsigned int first_descriptor; // [esp+1Ch] [ebp-Ch]
  int first_class; // [esp+24h] [ebp-4h]

  first_descriptor = ccm_function_descriptor(first_header);
  descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(second_header);
  if ( !first_descriptor )
    ccm_template_error(str_fcnargmrg_no_barg1);
  if ( !descriptor )
    ccm_template_error(str_fcnargmrg_no_barg2);
  first_descriptor_word = *(_DWORD *)(first_descriptor + 4);
  first_class = descriptor_class_code(first_descriptor_word);
  flags_and_argument_count_04 = descriptor->flags_and_argument_count_04;
  category = descriptor_class_code(flags_and_argument_count_04) | (8 * first_class);
  switch ( category )
  {
    case 0:
    case 1:
    case 8:
    case 9:
    case 36:
    case 39:
    case 54:
      return;
    case 4:
      *(_DWORD *)descriptor->unknown_08 &= ~2u;
      ccm_set_descriptor_count(descriptor, 0, &identifier_text, 1);
      break;
    case 6:
    case 14:
    case 38:
    case 62:
      ccm_template_error(str_fcnargmrg_xxxcbp);
      break;
    case 7:
    case 12:
    case 15:
      descriptor->flags_and_argument_count_04 &= ~2u;
      ccm_set_descriptor_count(descriptor, 0, &identifier_text, 1);
      break;
    case 32:
      descriptor->flags_and_argument_count_04 = 2;
      break;
    case 33:
      descriptor->flags_and_argument_count_04 |= 2u;
      parameter_size = parameter_bytes(descriptor);
      ccm_set_descriptor_count(descriptor, parameter_size, &identifier_text, 1);
      break;
    case 48:
      descriptor->flags_and_argument_count_04 = 2;
      ccm_set_descriptor_count(descriptor, (*(_DWORD *)(first_descriptor + 4) & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    case 49:
      if ( parameter_bytes(descriptor) != (first_descriptor_word & 0x1FFFCu) >> 2 )
        report_error_with_text(&ccm1q_ref_004b4ab8, (int)&identifier_text);
      goto LABEL_14;
    case 52:
      ccm_set_descriptor_count(descriptor, (*(_DWORD *)(first_descriptor + 4) & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    case 55:
    case 63:
      if ( (flags_and_argument_count_04 & 0x1FFFC) != (first_descriptor_word & 0x1FFFC) )
        report_error_with_text(&ccm1q_ref_004b4ab8, (int)&identifier_text);
      break;
    case 56:
    case 57:
LABEL_14:
      descriptor->flags_and_argument_count_04 |= 2u;
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    case 60:
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & 0x1FFFCu) >> 2, &identifier_text, 1);
      break;
    default:
      ccm_template_error(str_fcnargmrg_bad_category);
      break;
  }
}
