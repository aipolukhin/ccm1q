/* 0041481f find_label_record (READ: the label record of a name in the function's label list (DAT label_list, by word 0, name at +4), a new 16-byte one first when none) */
#include "ccm1q_raw.h"
extern int label_list __asm__("DAT_004be7e8");
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2) __asm__("_strcmp");
extern _DWORD __cdecl alloc_pool_2b30_16(int *) __asm__("FUN_00429a1e");
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern _DWORD __cdecl allocate_action_bytes(char **, size_t) __asm__("FUN_00429a96");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
int __cdecl find_label_record(char *name) __asm__("FUN_0041481f");

int __cdecl find_label_record(char *name)
{
  size_t name_length; // eax
  char *name_copy; // [esp+Ch] [ebp-Ch] BYREF
  int new_record; // [esp+10h] [ebp-8h]
  int record; // [esp+14h] [ebp-4h] BYREF

  for ( record = label_list; record && lib_strcmp(name, *(const char **)(record + 4)); record = *(_DWORD *)record )
    ;
  if ( !record )
  {
    alloc_pool_2b30_16(&record);
    new_record = record;
    *(_DWORD *)record = label_list;
    *(_BYTE *)(new_record + 8) = 2;
    *(_DWORD *)(new_record + 12) = 0;
    name_length = lib_strlen(name);
    allocate_action_bytes(&name_copy, name_length + 1);
    lib_strcpy(name_copy, name);
    *(_DWORD *)(record + 4) = name_copy;
    label_list = record;
  }
  return record;
}
