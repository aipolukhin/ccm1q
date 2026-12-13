#include "compiler_abi.h"
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char __cdecl ccm_template_error(char *Source);
extern char str_zapreg_zap_bad_partition[];
extern char *__cdecl copy_register_name(const char *source, size_t count, char *destination, int buffer_size);
extern size_t __cdecl lib_strlen(const char *Str);
extern const char *register_names[];
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern char register_count;
extern void __cdecl backend_invalidate_register_mask(unsigned int mask);
extern unsigned int register_masks[24];
extern char __cdecl ccm_template_diagnostic(char *Format, int);
extern char str_zapreg_bad_zap[];
int __cdecl zapreg(char *text);

int __cdecl zapreg(char *text)
{
  int letter;
  size_t name_length;
  int register_index;
  char *close;
  char name_copy[20];
  char *name;

  name = lib_strchr(text, 123);
  if ( name )
  {
    close = lib_strchr(++name, 125);
    if ( !close )
      ccm_template_error(str_zapreg_zap_bad_partition);
    name = copy_register_name(name, close - name, name_copy, 20);
  }
  else
  {
    name = text;
  }
  name_length = lib_strlen(name);
  if ( *name == 38
    && (name[1] < 65 || name[1] >= 91 ? (letter = name[1] - 97) : (letter = name[1] - 65),
        (unsigned char)register_count > letter && name[2] == 38) )
  {
    if ( name[1] < 65 || name[1] >= 91 )
      register_index = name[1] - 97;
    else
      register_index = name[1] - 65;
  }
  else
  {
    for ( register_index = 0; register_names[register_index] && (lib_strlen(register_names[register_index]) != name_length || lib_strncmp(name, register_names[register_index], name_length)); ++register_index )
      ;
  }
  if ( register_names[register_index] )
  {
    backend_invalidate_register_mask(register_masks[register_index]);
    return 0;
  }
  return ccm_template_diagnostic(str_zapreg_bad_zap, (int)name);
}
