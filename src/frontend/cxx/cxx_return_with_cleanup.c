/* Prepares a reference or object return value, preserves it across temporary destruction, and emits the cleanups for scopes being left. */
#include "compiler_abi.h"
#include "compiler_operators.h"
extern char __cdecl ccm_raw_template_message(char *);
extern char str_returning_reference_to_temporary[];
extern char __cdecl report_message_0x12(char *);
extern char str_returning_reference_to_auto[];
extern int __cdecl derivation_has_kind8(SdsTypeHeader *);
extern SdsTypeHeader return_type;
extern int __cdecl cxx_passes_class_copy(const SdsTypeHeader *);
extern void __cdecl make_pointer_type(SdsTypeHeader *, SdsTypeHeader *);
extern int __cdecl make_temporary(SdsTypeHeader *);
extern int home_frames_off;
extern SdsExpression *__cdecl cxx_copy_construct(SdsExpression *, SdsExpression *);
extern unsigned short *__cdecl copy_expression_tree(unsigned int *);
extern SdsExpression *return_location;
extern SdsExpression *__cdecl make_assignment(int, unsigned char *, SdsExpression *);
extern int __cdecl make_comma_expression(int, unsigned char *, unsigned char *);
extern SdsAction *__cdecl add_statement_expression(int);
extern int __cdecl make_indirection(unsigned char *);
extern int return_in_memory;
extern SdsExpression *__cdecl cxx_destroy_temporaries(SdsExpression **, int);
extern void __cdecl add_or_note_expression(int);
extern int cxx_temporaries_pending;
extern void __cdecl cxx_emit_scope_destructors(int);
void __cdecl cxx_return_with_cleanup(SdsExpression **return_value, int scope_cleanups);

void __cdecl cxx_return_with_cleanup(SdsExpression **return_value, int scope_cleanups)
{
  if ( derivation_has_kind8(&return_type) )
  {
    SdsExpression *value = *return_value;
    while ( value->opcode == EXPR_COMMA )
      value = (SdsExpression *)value->high_word_or_right;
    SdsExpression *symbol_expression = value;
    if ( value->opcode == EXPR_ADD )
    {
      symbol_expression = (SdsExpression *)value->value_or_left;
      if ( symbol_expression->opcode != EXPR_VARIABLE )
        symbol_expression = (SdsExpression *)value->high_word_or_right;
    }
    if ( symbol_expression->opcode == EXPR_VARIABLE )
    {
      const SdsSymbol *symbol = (const SdsSymbol *)symbol_expression->value_or_left;
      if ( (symbol->flags & 0x400008) == 0x400008 )
        ccm_raw_template_message(str_returning_reference_to_temporary);
      else
        report_message_0x12(str_returning_reference_to_auto);
    }
  }
  if ( cxx_passes_class_copy(&return_type) )
  {
    SdsTypeHeader destination_type;
    make_pointer_type(&return_type, &destination_type);
    SdsExpression *destination = (SdsExpression *)make_temporary(&destination_type);
    if ( home_frames_off )
      destination = 0;
    SdsExpression *construction = cxx_copy_construct(destination, *return_value);
    if ( destination )
    {
      SdsExpression *return_location_copy = (SdsExpression *)copy_expression_tree((unsigned int *)return_location);
      unsigned char *destination_copy = (unsigned char *)copy_expression_tree((unsigned int *)destination);
      SdsExpression *address_assignment = make_assignment(EXPR_ASSIGN, destination_copy, return_location_copy);
      construction = (SdsExpression *)make_comma_expression(EXPR_COMMA, (unsigned char *)address_assignment, (unsigned char *)construction);
    }
    if ( !home_frames_off )
      add_statement_expression((int)construction);
    *return_value = 0;
  }
  else if ( return_in_memory )
  {
    if ( !home_frames_off )
    {
      SdsExpression *value = *return_value;
      unsigned char *return_location_copy = (unsigned char *)copy_expression_tree((unsigned int *)return_location);
      unsigned char *destination = (unsigned char *)make_indirection(return_location_copy);
      SdsExpression *assignment = make_assignment(EXPR_ASSIGN, destination, value);
      add_statement_expression((int)assignment);
    }
    *return_value = 0;
  }

  if ( (!home_frames_off && scope_cleanups) || cxx_temporaries_pending )
  {
    if ( cxx_temporaries_pending )
    {
      SdsExpression *preserved_value = *return_value;
      cxx_destroy_temporaries(return_value, 1);
      if ( preserved_value )
      {
        preserved_value = (SdsExpression *)(*return_value)->high_word_or_right;
        *return_value = (SdsExpression *)(*return_value)->value_or_left;
      }
      add_or_note_expression((int)*return_value);
      *return_value = preserved_value;
    }
    if ( scope_cleanups )
    {
      if ( !cxx_temporaries_pending && *return_value && (*return_value)->opcode != EXPR_CONSTANT && (*return_value)->opcode != EXPR_SYMBOL )
      {
        SdsExpression *temporary = (SdsExpression *)make_temporary(&(*return_value)->type_header);
        SdsExpression *value = *return_value;
        unsigned char *destination = (unsigned char *)copy_expression_tree((unsigned int *)temporary);
        SdsExpression *assignment = make_assignment(EXPR_ASSIGN, destination, value);
        add_or_note_expression((int)assignment);
        *return_value = temporary;
      }
      cxx_emit_scope_destructors(scope_cleanups);
    }
  }
}
