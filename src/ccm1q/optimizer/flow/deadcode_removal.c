#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl item_tree(int);
extern int __cdecl push_diagnostic_position(int);
extern int __cdecl report_warning_with_text(char *Format, int);
extern char unused_value_warning;
extern int pop_diagnostic_position();
extern int warning_enabled(int, const char *, ...);
extern int __cdecl effects_of(int);
extern int __cdecl refind_item_objects(void *, SdsExpression *);
extern int lib_printf(const char *const Format, ...);
extern char str_deadcode_removal[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char newline_text[];
extern int __cdecl bbc_hascode(int);
extern void __cdecl lv_repair_action(int);
extern int __cdecl bv_test(unsigned int *, unsigned int);
extern int __cdecl assigns_memory_result(int);
extern int __cdecl lv_repair_block(int);
int __cdecl deadcode_removal(unsigned int *block, unsigned int *block_emptied);

int __cdecl deadcode_removal(unsigned int *block, unsigned int *block_emptied)
{
  int item_action;
  int action_tree;
  SdsExpression *side_effects;
  int target_variable;
  int target_node;
  int target_variable_node;
  int defined_symbol;
  int defined_object;
  int *reference;
  int reference_count;
  int item_expression;
  int *sole_definition;
  int lifetime_item;
  int block_changed;
  int removed_any;

  removed_any = 0;
  *block_emptied = 0;
  if ( compiler_options.optimize_expressions || compiler_options.discarded_code_warning_level )
  {
    while ( block )
    {
      block_changed = 0;
      for ( lifetime_item = block[6]; lifetime_item; lifetime_item = *(unsigned int *)(lifetime_item + 4) )
      {
        if ( *(unsigned int *)(lifetime_item + 24) && *(unsigned char *)(*(unsigned int *)(lifetime_item + 16) + 21) == 1 )
        {
          sole_definition = 0;
          reference_count = 0;
          for ( reference = *(int **)(lifetime_item + 28); reference; reference = (int *)*reference )
          {
            if ( !reference[3] && *((unsigned char *)reference + 33) && *((unsigned char *)reference + 36) )
            {
              reference_count += *((unsigned char *)reference + 33);
              sole_definition = reference;
            }
            else if ( reference[3] )
            {
              if ( *((unsigned char *)reference + 38) )
              {
                ++reference_count;
                sole_definition = 0;
              }
            }
          }
          if ( reference_count == 1 )
          {
            if ( sole_definition )
            {
              item_expression = item_tree(lifetime_item);
              if ( (backend_opcode_class_flags[*(char *)(item_expression + 10)] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
              {
                defined_object = sole_definition[4];
                if ( !bv_test(*(unsigned int **)(lifetime_item + 52), *(unsigned int *)(defined_object + 32)) && !assigns_memory_result(item_expression) )
                {
                  defined_symbol = *(unsigned int *)(defined_object + 36);
                  if ( warning_enabled(compiler_options.discarded_code_warning_level, &unused_value_warning)
                    && defined_symbol
                    && (*(unsigned char *)(defined_symbol + 10) & 0x40) == 0
                    && *(unsigned char *)(defined_symbol + 48) )
                  {
                    push_diagnostic_position(*(unsigned int *)lifetime_item);
                    report_warning_with_text(&unused_value_warning, defined_symbol + 48);
                    pop_diagnostic_position();
                  }
                  if ( compiler_options.optimize_expressions )
                  {
                    item_action = *(unsigned int *)(lifetime_item + 16);
                    action_tree = *(unsigned int *)(item_action + 24);
                    target_node = *(unsigned int *)(action_tree + 28);
                    if ( *(unsigned char *)(target_node + 10) == 19 )
                    {
                      target_variable_node = *(unsigned int *)(target_node + 28);
                      if ( *(unsigned char *)(target_variable_node + 10) == 9 )
                      {
                        target_variable = *(unsigned int *)(target_variable_node + 28);
                        if ( (*(unsigned int *)(target_variable + 8) & 0x400000) != 0 )
                        {
                          if ( *(unsigned int *)(target_variable + 36) )
                            *(unsigned int *)(target_variable + 8) &= 0xFFFDFFFD;
                        }
                      }
                    }
                    if ( (backend_opcode_class_flags[*(char *)(item_expression + 10)] & EXPR_CLASS_BINARY) != 0 )
                      side_effects = (SdsExpression *)effects_of(*(unsigned int *)(action_tree + 32));
                    else
                      side_effects = 0;
                    *(unsigned int *)(lifetime_item + 28) = 0;
                    if ( side_effects )
                    {
                      *(unsigned int *)(item_action + 24) = side_effects;
                      refind_item_objects((void *)lifetime_item, side_effects);
                    }
                    else
                    {
                      *(unsigned char *)(item_action + 21) = 29;
                      if ( compiler_options.dump_function_passes )
                      {
                        lib_printf(str_deadcode_removal);
                        print_hex_word(&debug_output_file, item_action);
                        lib_printf(newline_text);
                      }
                      if ( !bbc_hascode((int)block) )
                        *block_emptied = 1;
                    }
                    lv_repair_action(lifetime_item);
                    block_changed = 1;
                  }
                }
              }
            }
          }
        }
      }
      if ( block_changed )
      {
        removed_any = 1;
        lv_repair_block((int)block);
      }
      block = (unsigned int *)*block;
    }
  }
  return removed_any;
}
