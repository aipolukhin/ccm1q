#include "compiler_abi.h"
#include "target_profile.h"
extern const SdsTargetEntry target_table[];
extern char target_family_filter;
extern const unsigned short target_family_masks[TARGET_FAMILY_COUNT];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
extern char target_name_buffer;
extern char *__cdecl lib_strcat(char *Destination, const char *Source);
extern char target_name_path_separator[];
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_0x_unknown_target_magic[];
char *__cdecl target_name_text(unsigned short magic);

char *__cdecl target_name_text(unsigned short magic)
{
  const SdsTargetEntry *processor;
  const SdsTargetEntry *option;
  unsigned char family;

  for (processor = target_table; processor->name; ++processor)
  {
    if ((!target_family_filter || (processor->family_filter & (unsigned char)target_family_filter))
        && !processor->is_option
        && (magic & ~target_family_masks[processor->family]) == processor->magic)
      break;
  }
  if (processor->name)
  {
    lib_strcpy(&target_name_buffer, processor->name);
    family = processor->family;
    for (option = target_table; option->name; ++option)
    {
      if (option->is_option && option->family == family
          && (option->magic & magic)
          && (!target_family_filter || (option->family_filter & (unsigned char)target_family_filter)))
      {
        lib_strcat(&target_name_buffer, target_name_path_separator);
        lib_strcat(&target_name_buffer, option->name);
        magic &= ~option->magic;
      }
    }
  }
  else
  {
    lib_sprintf(&target_name_buffer, str_0x_unknown_target_magic, magic);
  }
  return &target_name_buffer;
}
