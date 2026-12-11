/* 00418379 copy_region_names (READ: the region names PTR_DAT_004a2770 copied into the section names through the closing none; the value the closing slot) */
#include "ccm1q_raw.h"
extern char *section_names __asm__("DAT_004be5e0");
extern char *region_names __asm__("PTR_DAT_004a2770");
char **copy_region_names() __asm__("FUN_00418379");

char **copy_region_names()
{
  char **result; // eax
  char **written_slot; // [esp+Ch] [ebp-Ch]
  char **source_name; // [esp+10h] [ebp-8h]
  char **destination_slot; // [esp+14h] [ebp-4h]

  destination_slot = &section_names;
  source_name = &region_names;
  do
  {
    written_slot = destination_slot++;
    *written_slot = *source_name++;
    result = written_slot;
  }
  while ( *written_slot );
  return result;
}
