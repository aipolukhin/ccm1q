#include "compiler_abi.h"
#include "compiler_operators.h"
#include "ir_action_codes.h"
#include "options_file.h"
#include "symbol_kinds.h"

int item_tree(int statement);
int push_diagnostic_position(int position);
int report_warning_with_text(char *format, int);
extern char unused_value_warning;
int pop_diagnostic_position(void);
int warning_enabled(int, const char *, ...);
int effects_of(int expression);
int refind_item_objects(void *, SdsExpression *);
int lib_printf(const char *const format, ...);
extern char str_deadcode_removal[];
int print_hex_word(FILE *stream, int);
extern FILE debug_output_file;
extern char newline_text[];
int bbc_hascode(int block);
void lv_repair_action(int statement);
int bv_test(unsigned int *, unsigned int);
int assigns_memory_result(int expression);
int lv_repair_block(int block);

int deadcode_removal(SdsSourceFlowBlock *block, unsigned int *block_emptied)
{
  int removed_any = 0;

  *block_emptied = 0;
  if ( !compiler_options.optimize_expressions && !compiler_options.discarded_code_warning_level )
    return 0;

  for ( ; block; block = block->next )
  {
    int block_changed = 0;

    for ( SdsSourceStatement *statement = block->first_statement; statement; statement = statement->next )
    {
      SdsAction *action;
      SdsSourceUseRecord *sole_definition = 0;
      int reference_count = 0;

      if ( !statement->statement_index )
        continue;

      action = statement->action_or_context;
      if ( action->kind != SDS_ACTION_EXPRESSION )
        continue;

      for ( SdsSourceUseRecord *reference = statement->first_use; reference; reference = reference->next )
      {
        if ( reference->alias_class )
        {
          if ( reference->alias_definition_count )
          {
            ++reference_count;
            sole_definition = 0;
          }
        }
        else if ( reference->definition_count && reference->multiplicity )
        {
          reference_count += reference->definition_count;
          sole_definition = reference;
        }
      }

      if ( reference_count != 1 || !sole_definition )
        continue;

      SdsExpression *expression = (SdsExpression *)item_tree((int)statement);
      if ( !(backend_opcode_class_flags[(signed char)expression->opcode] & EXPR_CLASS_CHANGES_OPERAND) )
        continue;

      const SdsSourceScopeOwner *defined_object = sole_definition->owner_identity;
      if ( bv_test((unsigned int *)statement->live_out, defined_object->membership_index)
        || assigns_memory_result((int)expression) )
        continue;

      SdsSymbol *defined_symbol = defined_object->source_analysis_or_payload;
      if ( warning_enabled(compiler_options.discarded_code_warning_level, &unused_value_warning)
        && defined_symbol && !(defined_symbol->flags & SDS_SYMBOL_TEMPORARY) && defined_symbol->name[0] )
      {
        push_diagnostic_position(statement->diagnostic_position);
        report_warning_with_text(&unused_value_warning, (int)defined_symbol->name);
        pop_diagnostic_position();
      }

      if ( !compiler_options.optimize_expressions )
        continue;

      SdsExpression *assignment = action->expression;
      const SdsExpression *destination = (const SdsExpression *)assignment->value_or_left;
      if ( destination->opcode == EXPR_INDIRECTION )
      {
        const SdsExpression *address = (const SdsExpression *)destination->value_or_left;
        if ( address->opcode == EXPR_VARIABLE )
        {
          SdsSymbol *variable = (SdsSymbol *)address->value_or_left;
          if ( (variable->flags & SDS_SYMBOL_TEMPORARY)
            && *(const unsigned int *)variable->nominal_linkage_data )
            variable->flags &= ~(SDS_SYMBOL_REFERENCED | SDS_SYMBOL_FREQUENCY_CANDIDATE);
        }
      }

      SdsExpression *side_effects = 0;
      if ( backend_opcode_class_flags[(signed char)expression->opcode] & EXPR_CLASS_BINARY )
        side_effects = (SdsExpression *)effects_of(assignment->high_word_or_right);
      statement->first_use = 0;
      if ( side_effects )
      {
        action->expression = side_effects;
        refind_item_objects(statement, side_effects);
      }
      else
      {
        action->kind = SDS_ACTION_ELIDED_EXPRESSION;
        if ( compiler_options.dump_function_passes )
        {
          lib_printf(str_deadcode_removal);
          print_hex_word(&debug_output_file, (int)action);
          lib_printf(newline_text);
        }
        if ( !bbc_hascode((int)block) )
          *block_emptied = 1;
      }
      lv_repair_action((int)statement);
      block_changed = 1;
    }

    if ( block_changed )
    {
      removed_any = 1;
      lv_repair_block((int)block);
    }
  }

  return removed_any;
}
