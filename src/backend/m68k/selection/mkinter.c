#include "compiler_abi.h"
#include "symbol_kinds.h"

int lib_sprintf(char *const Buffer, const char *const Format, ...);
extern char str_t[];
extern int temporaries_count;
int ccm_template_error(char *Source);
extern char str_mkinter[];
extern char temporaries_closed;
extern int function_block_scope;
extern int current_block_scope;
extern SdsSymbol *internal_symbol_tail;
extern int return_label;
unsigned int *ccm_create_internal_symbol(unsigned int *, char *name, char, int);
SdsTypeHeader *clear_qualifiers(SdsTypeHeader *type_header, char, int);
int outer_of_function_scope(int scope);
extern SdsSymbol *current_function_symbol;
int mkinter(const SdsTypeHeader *source_header)
{
  SdsSymbol *first_local;
  char temporary_name[20];
  char move_to_function;
  SdsTypeHeader temporary_type;
  int frame_word;
  SdsSymbol *tail_before;
  SdsSymbol *temporary;

  lib_sprintf(temporary_name, str_t, ++temporaries_count);
  if ( temporaries_closed )
    ccm_template_error(str_mkinter);
  if ( function_block_scope && current_block_scope == function_block_scope )
    frame_word = outer_of_function_scope(current_block_scope);
  else
    frame_word = current_block_scope;
  if ( return_label )
  {
    move_to_function = 1;
    tail_before = internal_symbol_tail;
  }
  else
  {
    move_to_function = 0;
  }
  ccm_create_internal_symbol((unsigned int *)&temporary, temporary_name, SDS_SYMBOL_FRAME_OBJECT, 0);
  temporary->flags = SDS_SYMBOL_TEMPORARY | SDS_SYMBOL_LOCAL_OBJECT
                   | SDS_SYMBOL_REFERENCED | SDS_SYMBOL_SUPPRESS_OUTPUT;
  temporary_type = *source_header;
  clear_qualifiers(&temporary_type, (char)(CCM1Q_TYPE_CONST | CCM1Q_TYPE_VOLATILE), 3);
  temporary->type_header = temporary_type;
  temporary->declaration_block_scope = frame_word;
  if ( move_to_function )
  {
    if ( current_function_symbol )
    {
      tail_before->next = 0;
      internal_symbol_tail = tail_before;
      first_local = current_function_symbol->next;
      if ( first_local )
      {
        temporary->next = first_local->next;
        first_local->next = temporary;
      }
    }
  }
  return (int)temporary;
}
