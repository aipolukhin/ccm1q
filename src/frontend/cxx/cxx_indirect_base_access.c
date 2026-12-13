/* Walks direct bases to find the requested inherited base record and compute its access. */
#include "compiler_abi.h"
extern SdsSymbol *__cdecl next_base_class_record(SdsSymbol *record);
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern int __cdecl cxx_find_base_record_access(SdsSymbol *, SdsSymbol *, unsigned int *);
extern char __cdecl ccm_template_error(char *Source);
extern char str_getibclacc[];
int __cdecl cxx_indirect_base_access(int target_base_address, SdsSymbol *owner_class);

int __cdecl cxx_indirect_base_access(int target_base_address, SdsSymbol *owner_class)
{
  SdsSymbol *base_class;
  int inherited_access;
  SdsSymbol *base_scan;

  base_scan = owner_class;
  inherited_access = 0;
  while ( 1 )
  {
    base_scan = next_base_class_record(base_scan);
    if ( !base_scan )
      break;
    base_class = (SdsSymbol *)ccm_function_descriptor(&base_scan->type_header);
    if ( cxx_find_base_record_access((SdsSymbol *)target_base_address, base_class, (unsigned int *)&inherited_access) )
      return inherited_access;
  }
  /* The internal diagnostic uses code 0x229 and exits before returning. */
  return ccm_template_error(str_getibclacc);
}
