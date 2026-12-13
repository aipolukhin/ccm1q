#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_trkenr[];
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern SdsReuseEntry *reuse_entries;
extern int __cdecl types_compatible(SdsTypeHeader *first, SdsTypeHeader *second);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern FILE *asm_output;
extern char str_trkenr_r_rdmem_used[];
extern char *register_names;
extern void __cdecl dump_assembly_expression(const SdsExpression *);
extern int __cdecl flush_stream(FILE *Stream);
extern SdsExpression *__cdecl backend_clone_expression_form(unsigned int *, int);
SdsExpression *__cdecl trkenr_value(int register_node);

SdsExpression *__cdecl trkenr_value(int register_node)
{
  SdsExpression *clone;
  SdsReuseEntry *found_entry;
  SdsTypeHeader node_type;
  SdsReuseEntry *entry;
  unsigned int *node_words;
  int node_register;

  node_words = (unsigned int *)register_node;
  if ( *(unsigned char *)(register_node + 10) != 10 )
    ccm_template_error(str_trkenr);
  node_register = node_words[7];
  copy_words8(&node_type, node_words);
  for ( entry = reuse_entries; ; entry = entry->next )
  {
    if ( !entry )
      return 0;
    found_entry = entry;
    if ( entry->register_id == node_register && entry->expression->opcode != EXPR_REGISTER && types_compatible(&node_type, &entry->expression->type_header) )
      break;
  }
  if ( compiler_options.trace_register_value_reuse )
  {
    lib_fprintf(asm_output, str_trkenr_r_rdmem_used, (&register_names)[found_entry->register_id], found_entry->memory_class, found_entry->dependency_mask);
    dump_assembly_expression(found_entry->expression);
    flush_stream(asm_output);
  }
  clone = backend_clone_expression_form(&found_entry->expression->type_header.kind_qualifiers, 1);
  if ( clone )
    copy_words8(clone, &node_type);
  return clone;
}
