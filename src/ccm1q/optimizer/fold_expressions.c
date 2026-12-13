#include "compiler_abi.h"
#include "options_file.h"
#include "compiler_operators.h"
extern int __cdecl bbc_hascode(int);
extern unsigned int __cdecl lv_repair_block(int *);
extern unsigned int __cdecl sole_definition_reference(unsigned int *);
extern unsigned int __cdecl item_tree(int);
extern unsigned int __cdecl fold_constants(unsigned int *, int, int, unsigned int *);
extern unsigned int __cdecl find_fold_use(unsigned int *, int, int *, int);
extern unsigned int __cdecl fold_exp(int *, unsigned int *, int);
extern unsigned int __cdecl fold_last(int *, unsigned int *, int);
extern int __cdecl copy_ian_asn(int, void *source_context);
extern unsigned int __cdecl refresh_moved_objects(int *, unsigned int *, int);
extern unsigned int __cdecl foldable_constant_definition(unsigned int *, int);
extern unsigned int __cdecl fold_intermediate(int *, unsigned int *, int, int, unsigned int *);
extern unsigned int __cdecl can_fold_complex(int *, unsigned int *, int, int *);
extern unsigned int __cdecl fold_complex(int *, unsigned int *, int, int, unsigned int *);
extern unsigned int __cdecl is_fold_inter(int *, unsigned int *, int, int *);
int __cdecl fold_expressions(int *block_list, int fold_mode, unsigned int *changed_word, int allow_uses);

int __cdecl fold_expressions(int *block_list, int fold_mode, unsigned int *changed_word, int allow_uses)
{
  int definition_tree;
  int constants_folded;
  int use_kind;
  char next_kind;
  int fold_target;
  int next_item;
  int next_tree;
  int use_record;
  int folded_use;
  int use_item;
  int definition_node;
  int sole_use;
  unsigned int *definition_item;
  int block_changed;
  int *fold_block;
  int any_changed;

  *changed_word = 0;
  any_changed = 0;
  if ( !compiler_options.optimize_expressions )
    return any_changed;
  fold_block = block_list;
examine_next_block:
  if ( fold_block )
  {
    block_changed = 0;
    for ( definition_item = (unsigned int *)fold_block[6]; ; definition_item = (unsigned int *)definition_item[1] )
    {
      if ( !definition_item )
      {
        if ( block_changed )
        {
          bbc_hascode((int)fold_block);
          lv_repair_block(fold_block);
        }
        any_changed |= block_changed;
        fold_block = (int *)*fold_block;
        goto examine_next_block;
      }
      sole_use = sole_definition_reference(definition_item);
      if ( sole_use )
      {
        if ( foldable_constant_definition(definition_item, sole_use) )
        {
          definition_tree = item_tree(definition_item);
          constants_folded = fold_constants(definition_item, sole_use, definition_tree, changed_word);
          block_changed |= constants_folded;
        }
        else if ( allow_uses )
        {
          use_kind = find_fold_use(definition_item, sole_use, &use_record, fold_mode);
          if ( use_kind == 1 )
          {
            folded_use = fold_exp(fold_block, definition_item, use_record);
          }
          else if ( use_kind == 4 )
          {
            folded_use = fold_mode ? fold_last(fold_block, definition_item, use_record) : 0;
          }
          else
          {
            folded_use = 0;
          }
          if ( folded_use )
          {
            use_item = *(unsigned int *)(use_record + 4);
            if ( fold_mode )
              copy_ian_asn(use_item, definition_item);
            else
              refresh_moved_objects(fold_block, definition_item, use_item);
            block_changed |= folded_use;
          }
        }
      }
      else if ( allow_uses )
      {
        definition_node = item_tree(definition_item);
        if ( definition_node )
        {
          if ( (backend_opcode_class_flags[*(char *)(definition_node + 10)] & EXPR_CLASS_CHANGES_OPERAND) != 0 )
          {
            for ( next_item = definition_item[1]; next_item; next_item = *(unsigned int *)(next_item + 4) )
            {
              next_tree = item_tree(next_item);
              if ( next_tree )
                break;
            }
            if ( next_item )
            {
              next_kind = *(unsigned char *)(*(unsigned int *)(next_item + 16) + 21);
              if ( next_kind == 23 && is_fold_inter(fold_block, definition_item, definition_node, &fold_target) )
              {
                fold_intermediate(fold_block, definition_item, definition_node, fold_target, changed_word);
                block_changed |= 1u;
                if ( fold_mode )
                  goto copy_assignment_state;
                refresh_moved_objects(fold_block, definition_item, fold_block[7]);
              }
              else
              {
                for ( next_item = definition_item[1]; fold_mode; next_item = *(unsigned int *)(next_item + 4) )
                {
                  if ( !next_item )
                    break;
                  next_tree = item_tree(next_item);
                  if ( next_tree )
                    break;
                }
                if ( next_item )
                  next_kind = *(unsigned char *)(*(unsigned int *)(next_item + 16) + 21);
                if ( next_kind == 23 && can_fold_complex(fold_block, definition_item, definition_node, &fold_target) && fold_complex(fold_block, definition_item, definition_node, fold_target, changed_word) )
                {
                  block_changed |= 1u;
                  if ( fold_mode )
                  {
copy_assignment_state:
                    copy_ian_asn(fold_block[7], definition_item);
                    continue;
                  }
                  refresh_moved_objects(fold_block, definition_item, fold_block[7]);
                }
              }
            }
          }
        }
      }
    }
  }
  return any_changed;
}
