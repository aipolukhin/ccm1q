/* 004884b0 descriptor_argument_count (READ: bits 2..16 of a function descriptor word) */
#include "ccm1q_raw.h"
unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptorCandidate *descriptor) __asm__("FUN_004884b0");

unsigned int __cdecl descriptor_argument_count(const SdsFunctionDescriptorCandidate *descriptor)
{
  return (descriptor->flags_and_argument_count_04 & 0x1FFFC) >> 2;
}
