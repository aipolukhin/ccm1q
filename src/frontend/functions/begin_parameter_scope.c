#include "compiler_abi.h"
#include "declarator_types.h"
#include "symbol_lookup.h"
#include "type_queries.h"
#include "frontend_scope.h"
#include "options_file.h"
#include "symbol_kinds.h"

int push_numbered_scope(void);
extern char implicit_object_parameter_name[];
extern char str_dtor[];
extern char str_ctor[];
extern int cxx_lookup_pending;
int lib_strcmp(const char *Str1, const char *Str2);
extern char identifier_text;
unsigned int cxx_has_virtual_base(SdsSymbol *record);
int stack_top_mode(void);
int begin_parameter_scope(SdsSymbol *owner_class)
{
  int byte_count;
  unsigned int parameter_flags;
  SdsTypeHeader type_header;
  SdsFunctionDescriptor *scope_start;
  SdsSymbol *parameter_or_scope_end;

  byte_count = 0;
  push_numbered_scope();
  scope_start = (SdsFunctionDescriptor *)ccm_create_internal_symbol(0, SDS_SYMBOL_FORMAL_LIST, 0);
  if ( owner_class )
  {
    parameter_or_scope_end = ccm_create_internal_symbol(implicit_object_parameter_name, SDS_SYMBOL_FRAME_OBJECT, 0);
    parameter_or_scope_end->flags |= SDS_SYMBOL_FORMAL_PARAMETER;
    make_tagged_type(&type_header, owner_class);
    type_header.derivation_count = 1;
    type_header.derivation_index = -5;
    parameter_or_scope_end->type_header = type_header;
    allocate_member_offset(&byte_count, &type_header, SDS_LAYOUT_PARAMETER, 0);
    if ( !lib_strcmp(&identifier_text, owner_class->name) && (cxx_lookup_pending || cxx_has_virtual_base(owner_class)) )
    {
      parameter_or_scope_end = ccm_create_internal_symbol(&str_dtor[(str_ctor - str_dtor) & ((cxx_lookup_pending != 0) - 1)], SDS_SYMBOL_FRAME_OBJECT, 0);
      parameter_or_scope_end->flags |= SDS_SYMBOL_FORMAL_PARAMETER;
      type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
      type_header.derivation_count = 0;
      parameter_or_scope_end->type_header = type_header;
      allocate_member_offset(&byte_count, &type_header, SDS_LAYOUT_PARAMETER, 0);
    }
  }
  parameter_or_scope_end = ccm_create_internal_symbol(0, SDS_SYMBOL_FORMAL_END, 0);
  advance_counter();
  if ( stack_top_mode() )
    parameter_flags = 2;
  else
    parameter_flags = 0;
  if ( compiler_options.dialect )
  {
    if ( parameter_flags )
    {
      if ( byte_count )
        parameter_flags = parameter_flags & 0xFFFE0003 | (4 * byte_count) & 0x1FFFC;
      else
        parameter_flags = 0;
    }
    parameter_flags |= 1u;
  }
  else
  {
    parameter_or_scope_end->flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    scope_start->declaration_flags |= SDS_SYMBOL_SUPPRESS_OUTPUT;
    parameter_flags |= 0x80000000;
  }
  scope_start->flags_and_parameter_count = parameter_flags;
  return (int)scope_start;
}
