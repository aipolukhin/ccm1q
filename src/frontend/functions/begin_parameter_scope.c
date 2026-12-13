#include "compiler_abi.h"
#include "options_file.h"
#include "symbol_kinds.h"
extern int push_numbered_scope(void);
extern unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *, char *Source, char, int);
extern char ccm1q_ref_text_this_8[];
extern unsigned int __cdecl make_tagged_type(SdsTypeHeader *, SdsSymbol *);
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl allocate_member_offset(int *byte_count, SdsTypeHeader *type_header, int allocation_mode, void **diagnostic_context);
extern char str_dtor[];
extern char str_ctor[];
extern int cxx_lookup_pending;
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char identifier_text;
extern unsigned int __cdecl cxx_has_virtual_base(SdsSymbol *record);
extern int advance_counter(void);
extern int stack_top_mode(void);
int __cdecl begin_parameter_scope(SdsSymbol *owner_class);

int __cdecl begin_parameter_scope(SdsSymbol *owner_class)
{
  int byte_count;
  unsigned int parameter_flags;
  SdsTypeHeader type_header;
  int scope_start;
  int parameter_or_scope_end;

  byte_count = 0;
  push_numbered_scope();
  ccm_create_internal_symbol(&scope_start, 0, SDS_SYMBOL_FORMAL_LIST, 0);
  if ( owner_class )
  {
    ccm_create_internal_symbol(&parameter_or_scope_end, ccm1q_ref_text_this_8, SDS_SYMBOL_FRAME_OBJECT, 0);
    *(unsigned int *)(parameter_or_scope_end + 8) |= 0x200u;
    make_tagged_type(&type_header, owner_class);
    type_header.derivation_count = 1;
    type_header.derivation_index = -5;
    copy_words8((unsigned int *)(parameter_or_scope_end + 24), &type_header);
    allocate_member_offset(&byte_count, &type_header, 3, 0);
    if ( !lib_strcmp(&identifier_text, owner_class->name) && (cxx_lookup_pending || cxx_has_virtual_base(owner_class)) )
    {
      ccm_create_internal_symbol(&parameter_or_scope_end, &str_dtor[(str_ctor - str_dtor) & ((cxx_lookup_pending != 0) - 1)], SDS_SYMBOL_FRAME_OBJECT, 0);
      *(unsigned int *)(parameter_or_scope_end + 8) |= 0x200u;
      type_header.kind_qualifiers = CCM1Q_TYPE_KIND_INT;
      type_header.derivation_count = 0;
      copy_words8((unsigned int *)(parameter_or_scope_end + 24), &type_header);
      allocate_member_offset(&byte_count, &type_header, 3, 0);
    }
  }
  ccm_create_internal_symbol(&parameter_or_scope_end, 0, SDS_SYMBOL_FORMAL_END, 0);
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
    *(unsigned int *)(parameter_or_scope_end + 8) |= 8u;
    *(unsigned int *)(scope_start + 8) |= 8u;
    parameter_flags |= 0x80000000;
  }
  *(unsigned int *)(scope_start + 4) = parameter_flags;
  return scope_start;
}
