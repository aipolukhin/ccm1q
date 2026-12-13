#include "compiler_abi.h"
extern int __cdecl compare_folded_n(unsigned char *, char *, int);
extern char ccm1q_ref_text_m32r[];
extern int __cdecl find_target_entry(char *);
extern char target_entry_family_bytes[];
extern char target_entry_option_bytes[];
extern short target_entry_magic_words[];
extern int __cdecl trgt_init(unsigned short, int n);
extern int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char target_name_buffer;
extern char str_option_3[];
extern int __cdecl report_fatal_with_two_texts(char *Format, int, int);
extern char str_unknown_target[];
int __cdecl parse_target_spec(int option, char *text);

int __cdecl parse_target_spec(int option, char *text)
{
  char *part_char;
  unsigned short magic;
  int entry;
  int processor;
  int m32r_text;
  char *part;
  char family;

  magic = 0;
  part = text;
  processor = -1;
  family = 0;
  m32r_text = compare_folded_n(text, ccm1q_ref_text_m32r, 4) == 0;
  while ( *part )
  {
    entry = find_target_entry(part);
    if ( entry < 0 || family && target_entry_family_bytes[12 * entry] != family )
      goto report_invalid_target_specification;
    family = target_entry_family_bytes[12 * entry];
    if ( !target_entry_option_bytes[12 * entry] )
    {
      if ( processor >= 0 )
        goto report_invalid_target_specification;
      processor = entry;
    }
    magic |= target_entry_magic_words[6 * entry];
    while ( *part )
    {
      part_char = part++;
      if ( *part_char == 47 && !m32r_text )
        break;
    }
  }
  if ( processor >= 0 )
    return trgt_init(magic, processor);
report_invalid_target_specification:
  if ( option )
    lib_sprintf(&target_name_buffer, str_option_3, option);
  else
    target_name_buffer = 0;
  return report_fatal_with_two_texts(str_unknown_target, (int)&target_name_buffer, (int)text);
}
