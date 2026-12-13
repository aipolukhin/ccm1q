#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl ccm_find_internal_symbol(char);
extern int scope_stack_top;
extern int cxx_class_depth[];
extern int __cdecl lib_strncmp(const char *Str1, const char *Str2, size_t MaxCount);
extern char identifier_text;
extern unsigned short symbol_length_limit;
extern SdsSymbol *__cdecl cxx_find_nested_tag(SdsSymbol *cursor, char);
extern SdsSymbol *cxx_current_class;
extern int nominal_record_unflagged();
extern int __cdecl find_typedef_symbol(int);
int __cdecl find_declared_symbol(int type_token, int storage_class);

int __cdecl find_declared_symbol(int type_token, int storage_class)
{
  int tag_address;
  int nested_tag_address;

  if ( !compiler_options.dialect )
    return ccm_find_internal_symbol(1);
  tag_address = 0;
  if ( *(unsigned short *)(scope_stack_top + 2) )
    tag_address = ccm_find_internal_symbol(5);
  if ( !tag_address
    && CCM1Q_LOW_U16(cxx_class_depth[0])
    && !lib_strncmp((const char *)(cxx_class_depth[CCM1Q_LOW_I16(cxx_class_depth[0])] + 48), &identifier_text, symbol_length_limit) )
  {
    tag_address = cxx_class_depth[CCM1Q_LOW_I16(cxx_class_depth[0])];
  }
  if ( !tag_address )
  {
    if ( cxx_current_class )
    {
      nested_tag_address = (int)cxx_find_nested_tag(cxx_current_class, 1);
      if ( nested_tag_address )
        return nested_tag_address;
    }
    if ( type_token == 32 && (nominal_record_unflagged() && storage_class != 115 || !nominal_record_unflagged() && *(unsigned short *)(scope_stack_top + 2)) )
      return 0;
    tag_address = ccm_find_internal_symbol(1);
  }
  if ( !tag_address )
    return find_typedef_symbol(0);
  return tag_address;
}
