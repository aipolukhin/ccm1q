/* 004884d7. Set a representable argument count or diagnose a conflict with an established
 * descriptor. */
#include "ccm1q_raw.h"
extern int __cdecl report_error_with_text(char *Format, int) __asm__("FUN_0048e270");
extern char ccm1q_ref_004b4ab8 __asm__("DAT_004b4ab8");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptorCandidate *descriptor) __asm__("FUN_004884b0");
extern int __cdecl descriptor_count_applies(unsigned int flags_04) __asm__("FUN_004885c1");
void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptorCandidate *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode) __asm__("FUN_004884d7");

void __cdecl ccm_set_descriptor_count(
        SdsFunctionDescriptorCandidate *descriptor,
        int requested_count,
        const char *diagnostic_context,
        int diagnostic_mode)
{
  if ( descriptor_count_applies(descriptor->flags_and_argument_count_04) )
  {
    if ( (descriptor->flags_and_argument_count_04 & 2) != 0 )
    {
      if ( descriptor_argument_count(descriptor) != requested_count )
      {
        if ( diagnostic_mode )
          report_error_with_text(&ccm1q_ref_004b4ab8, (int)diagnostic_context);
        else
          report_warning_with_text(&ccm1q_ref_004b4ab8, (int)diagnostic_context);
      }
    }
    else
    {
      descriptor->flags_and_argument_count_04 &= 0xFFFE0003;
    }
  }
  else if ( requested_count && requested_count <= 0x7FFF )
  {
    descriptor->flags_and_argument_count_04 = (4 * requested_count) & 0x1FFFC
                                            | descriptor->flags_and_argument_count_04 & 0xFFFE0003;
  }
  else
  {
    descriptor->flags_and_argument_count_04 &= ~2u;
    descriptor->flags_and_argument_count_04 &= 0xFFFE0003;
  }
}
