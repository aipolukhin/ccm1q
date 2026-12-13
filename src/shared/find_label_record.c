#include "compiler_abi.h"
extern int label_list;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern unsigned int __cdecl allocate_label_record(int *);
extern size_t __cdecl lib_strlen(const char *Str);
extern unsigned int __cdecl allocate_action_bytes(char **, size_t);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
int __cdecl find_label_record(char *name);

int __cdecl find_label_record(char *name)
{
  size_t name_length;
  char *name_copy;
  int new_record;
  int record;

  for ( record = label_list; record && lib_strcmp(name, *(const char **)(record + 4)); record = *(unsigned int *)record )
    ;
  if ( !record )
  {
    allocate_label_record(&record);
    new_record = record;
    *(unsigned int *)record = label_list;
    *(unsigned char *)(new_record + 8) = 2;
    *(unsigned int *)(new_record + 12) = 0;
    name_length = lib_strlen(name);
    allocate_action_bytes(&name_copy, name_length + 1);
    lib_strcpy(name_copy, name);
    *(unsigned int *)(record + 4) = name_copy;
    label_list = record;
  }
  return record;
}
