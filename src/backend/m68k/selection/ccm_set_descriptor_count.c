/* Set a representable argument count or diagnose a conflict with an established
 * descriptor. */
#include "compiler_abi.h"
extern int __cdecl report_error_with_text(char *Format, int);
extern char differing_function_argument_size_warning;
extern int __cdecl report_warning_with_text(char *Format, int);
extern unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptor *descriptor);
extern int __cdecl descriptor_count_applies(unsigned int flags_and_parameter_count);
void __cdecl ccm_set_descriptor_count(SdsFunctionDescriptor *descriptor, int requested_count, const char *diagnostic_context, int diagnostic_mode);

void __cdecl ccm_set_descriptor_count(
        SdsFunctionDescriptor *descriptor,
        int requested_count,
        const char *diagnostic_context,
        int diagnostic_mode)
{
  if ( descriptor_count_applies(descriptor->flags_and_parameter_count) )
  {
    if ( (descriptor->flags_and_parameter_count & 2) != 0 )
    {
      if ( descriptor_argument_count(descriptor) != requested_count )
      {
        if ( diagnostic_mode )
          report_error_with_text(&differing_function_argument_size_warning, (int)diagnostic_context);
        else
          report_warning_with_text(&differing_function_argument_size_warning, (int)diagnostic_context);
      }
    }
    else
    {
      descriptor->flags_and_parameter_count &= 0xFFFE0003;
    }
  }
  else if ( requested_count && requested_count <= 0x7FFF )
  {
    descriptor->flags_and_parameter_count = (4 * requested_count) & 0x1FFFC
                                            | descriptor->flags_and_parameter_count & 0xFFFE0003;
  }
  else
  {
    descriptor->flags_and_parameter_count &= ~2u;
    descriptor->flags_and_parameter_count &= 0xFFFE0003;
  }
}
