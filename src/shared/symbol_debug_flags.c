#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"

int lib_strcmp(const char *first, const char *second);
extern char main_debug_symbol_name[];

int symbol_debug_flags(const SdsSymbol *symbol, int kind, int check_name)
{
  unsigned int attributes = symbol->flags;
  int flags = attributes & 0x2000u ? 0x10 : 0;

  if (symbol->declared_linkage &&
      ((check_name && lib_strcmp(symbol->name, main_debug_symbol_name)) ||
       kind == SDS_SYMBOL_STRUCT_TAG))
    flags |= 8;
  if ((attributes & 0x10u) ||
      (kind == SDS_SYMBOL_FUNCTION_ENTRY && (attributes & SDS_SYMBOL_INTERNAL_LINKAGE)))
    flags |= 8;

  if (kind == SDS_SYMBOL_STRUCT_TAG || kind == SDS_SYMBOL_UNION_TAG) {
    if (attributes & SDS_CLASS_MULTIPLE_INHERITANCE)
      flags |= 0x10;
    else if (attributes & SDS_CLASS_VIRTUAL_INHERITANCE)
      flags |= 0x20;
  }
  if (kind == SDS_SYMBOL_BASE_CLASS || kind == SDS_SYMBOL_MEMBER) {
    if (attributes & SDS_MEMBER_PRIVATE)
      flags |= 8;
    else if (attributes & SDS_MEMBER_PROTECTED)
      flags |= 0x10;
    unsigned int storage_flag = kind == SDS_SYMBOL_MEMBER ? SDS_MEMBER_STATIC : SDS_BASE_VIRTUAL;
    if (attributes & storage_flag)
      flags |= 0x20;
  }
  if (kind == 'p' && compiler_options.dialect)
    flags |= 8;
  return flags;
}
