/* 00435539 fcnargtyp (BINARY_PREFIX: strings fcnargtyp - ...) */
#include "ccm1q_raw.h"
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_fcnargtyp_no_barg1[] __asm__("s_fcnargtyp_-_no_barg1_004a5e00");
extern char str_fcnargtyp_no_barg2[] __asm__("s_fcnargtyp_-_no_barg2_004a5e18");
extern int __cdecl descriptor_class_code(int a1) __asm__("FUN_00434d44");
extern char str_fcnargtyp_xxxcbp[] __asm__("s_fcnargtyp_-_xxxCBp_004a5e30");
extern void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");
extern char identifier_text __asm__("DAT_004be4e0");
extern _DWORD __cdecl parameter_bytes(SdsFunctionDescriptorCandidate *) __asm__("FUN_00488125");
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char ccm1q_ref_004b4ab8 __asm__("DAT_004b4ab8");
extern char str_fcnargtyp_bad_category[] __asm__("s_fcnargtyp_-_bad_category_004a5e44");
SdsTypeHeaderCandidate *__cdecl fcnargtyp(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *second_header) __asm__("FUN_00435539");

SdsTypeHeaderCandidate *__cdecl fcnargtyp(SdsTypeHeaderCandidate *type_header, SdsTypeHeaderCandidate *second_header)
{
  int case_code; // eax
  SdsTypeHeaderCandidate *result; // eax
  int argument_count; // eax
  int second_word; // [esp+10h] [ebp-18h]
  SdsFunctionDescriptorCandidate *descriptor; // [esp+14h] [ebp-14h]
  int first_descriptor_word; // [esp+18h] [ebp-10h]
  unsigned int first_descriptor; // [esp+1Ch] [ebp-Ch]
  int first_class; // [esp+24h] [ebp-4h]

  first_descriptor = ccm_function_descriptor(type_header);
  descriptor = (SdsFunctionDescriptorCandidate *)ccm_function_descriptor(second_header);
  if ( !first_descriptor )
    ccm_template_error(str_fcnargtyp_no_barg1);
  if ( !descriptor )
    ccm_template_error(str_fcnargtyp_no_barg2);
  first_descriptor_word = *(_DWORD *)(first_descriptor + 4);
  first_class = descriptor_class_code(first_descriptor_word);
  second_word = descriptor->flags_and_argument_count_04;
  case_code = descriptor_class_code(second_word) | (8 * first_class);
  switch ( case_code )
  {
    case 0:
      result = type_header;
      break;
    case 1:
      result = second_header;
      break;
    case 4:
      result = type_header;
      break;
    case 6:
    case 14:
    case 38:
    case 62:
      ccm_template_error(str_fcnargtyp_xxxcbp);
      goto LABEL_7;
    case 7:
      descriptor->flags_and_argument_count_04 &= ~2u;
      ccm_set_descriptor_count(descriptor, 0, &identifier_text, 1);
      result = second_header;
      break;
    case 8:
      result = type_header;
      break;
    case 9:
      result = second_header;
      break;
    case 12:
      result = type_header;
      break;
    case 15:
      result = type_header;
      break;
    case 32:
      result = type_header;
      break;
    case 33:
      descriptor->flags_and_argument_count_04 |= 2u;
      argument_count = parameter_bytes(descriptor);
      ccm_set_descriptor_count(descriptor, argument_count, &identifier_text, 1);
      result = second_header;
      break;
    case 36:
      result = type_header;
      break;
    case 39:
      result = second_header;
      break;
    case 48:
      result = type_header;
      break;
    case 49:
      if ( parameter_bytes(descriptor) != (first_descriptor_word & 0x1FFFCu) >> 2 )
        report_error_with_text(&ccm1q_ref_004b4ab8, (int)&identifier_text);
      descriptor->flags_and_argument_count_04 |= 2u;
      ccm_set_descriptor_count(descriptor, (first_descriptor_word & 0x1FFFCu) >> 2, &identifier_text, 1);
      result = second_header;
      break;
    case 52:
      result = type_header;
      break;
    case 54:
LABEL_7:
      result = type_header;
      break;
    case 55:
    case 63:
      if ( (first_descriptor_word & 0x1FFFC) != (second_word & 0x1FFFC) )
        report_error_with_text(&ccm1q_ref_004b4ab8, (int)&identifier_text);
      result = second_header;
      break;
    case 56:
      result = type_header;
      break;
    case 57:
      result = type_header;
      break;
    case 60:
      result = type_header;
      break;
    default:
      result = (SdsTypeHeaderCandidate *)ccm_template_error(str_fcnargtyp_bad_category);
      break;
  }
  return result;
}
