/* Checks the next record for the same name and the companion type code 0x22. */
#include "compiler_abi.h"
extern int lib_strcmp(const char *, const char *);
SdsSymbol *cxx_find_temporary_companion(const SdsSymbol *temporary)
{
  SdsSymbol *companion = temporary->next;
  if ( companion && !lib_strcmp(temporary->name, companion->name)
    && (unsigned char)companion->type_header.kind_qualifiers == 0x22 )
    return companion;
  return 0;
}
