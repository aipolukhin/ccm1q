/* 00489843 find_declared_symbol (READ: the internal symbol of identifier_text with flags 1 (ccm_find_internal_symbol); C++ (opt_50) the class scopes, 004308cc, typedefs) */
#include "ccm1q_raw.h"
extern int __cdecl ccm_find_internal_symbol(char) __asm__("FUN_0047b644");
extern char opt_50_dialect __asm__("DAT_004be690");
extern int scope_stack_top __asm__("DAT_004bcc24");
extern int cxx_class_depth[] __asm__("DAT_004bcc30");
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount) __asm__("_strncmp");
extern char identifier_text __asm__("DAT_004be4e0");
extern unsigned __int16 symbol_length_limit __asm__("DAT_004a2764");
extern SdsNominalRecordCandidate *__cdecl cxx_find_nested_tag(SdsNominalRecordCandidate *cursor, char) __asm__("FUN_004308cc");
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern BOOL nominal_record_unflagged() __asm__("FUN_0042a0a9");
extern int __cdecl find_typedef_symbol(int) __asm__("FUN_004897c9");
int __cdecl find_declared_symbol(int type_token, int storage_class) __asm__("FUN_00489843");

int __cdecl find_declared_symbol(int type_token, int storage_class)
{
  int tag_address; // [esp+Ch] [ebp-4h]
  int nested_tag_address; // [esp+Ch] [ebp-4h]

  if ( !opt_50_dialect )
    return ccm_find_internal_symbol(1);
  tag_address = 0;
  if ( *(_WORD *)(scope_stack_top + 2) )
    tag_address = ccm_find_internal_symbol(5);
  if ( !tag_address
    && LOWORD(cxx_class_depth[0])
    && !lib_strncmp((const char *)(cxx_class_depth[SLOWORD(cxx_class_depth[0])] + 48), &identifier_text, symbol_length_limit) )
  {
    tag_address = cxx_class_depth[SLOWORD(cxx_class_depth[0])];
  }
  if ( !tag_address )
  {
    if ( cxx_current_class )
    {
      nested_tag_address = (int)cxx_find_nested_tag(cxx_current_class, 1);
      if ( nested_tag_address )
        return nested_tag_address;
    }
    if ( type_token == 32 && (nominal_record_unflagged() && storage_class != 115 || !nominal_record_unflagged() && *(_WORD *)(scope_stack_top + 2)) )
      return 0;
    tag_address = ccm_find_internal_symbol(1);
  }
  if ( !tag_address )
    return find_typedef_symbol(0);
  return tag_address;
}
