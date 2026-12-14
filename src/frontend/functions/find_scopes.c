#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "frontend_scope.h"
#include "ir_action_codes.h"

SdsBitmapChunk *bv_new(unsigned int bit_extent, int fill_ones);
extern unsigned int statement_count;
int bv_count_bits(unsigned int *);
unsigned int bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
void bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern char str_find_scopes_6[];
extern char str_find_scopes_unknown_action[];
SdsBasicBlock *find_scopes(SdsBasicBlock *first_block)
{
  SdsBasicBlock *result;
  SdsBitmapChunk *parent_bitmap;
  SdsBlockScope *next_sibling;
  SdsBitmapChunk *function_bitmap;
  SdsSourceStatement *statement;
  SdsAction *action;
  SdsBitmapChunk *bitmap;
  SdsBasicBlock *block;
  SdsBlockScope *scope;

  copy_first_child_links(function_block_scope);
  scope = function_block_scope;
  bitmap = bv_new(statement_count, statement_count == 1);
  scope->statements = bitmap;
  scope->statement_count = bv_count_bits((unsigned int *)bitmap);
  result = first_block;
  for ( block = first_block; block; block = block->next )
  {
    for ( action = block->first_action; action; action = action->next )
    {
      statement = action->source_statement;
      if ( statement )
      {
        statement->statement_context_storage = (unsigned int)outer_of_function_scope(scope);
        bv_set(bitmap, statement->statement_index, 1);
        if ( scope )
          ++scope->statement_count;
      }
      switch ( action->kind )
      {
        case SDS_ACTION_EXPRESSION:
        case SDS_ACTION_INLINE_ASSEMBLY:
        case SDS_ACTION_SOURCE_LABEL:
        case SDS_ACTION_LISTING_OPEN:
        case SDS_ACTION_LISTING_SUSPEND:
        case SDS_ACTION_LISTING_RESUME:
        case SDS_ACTION_LISTING_LINES:
        case SDS_ACTION_VARIABLE_HOME:
        case SDS_ACTION_DATA_STRING:
        case SDS_ACTION_DATA_INTEGER:
        case SDS_ACTION_DATA_FLOAT:
        case SDS_ACTION_DATA_PADDING:
        case SDS_ACTION_DATA_ADDRESS:
        case SDS_ACTION_DATA_LABEL:
        case SDS_ACTION_DATA_SPACE:
        case SDS_ACTION_DECLARE_LOCAL:
        case SDS_ACTION_DECLARE_PARAMETER:
        case SDS_ACTION_NO_OP:
        case SDS_ACTION_CONVERT_PARAMETER:
        case SDS_ACTION_BLOCK_TAIL:
        case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
        case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
        case SDS_ACTION_COLLAPSED_INCREMENT:
        case SDS_ACTION_ELIDED_EXPRESSION:
        case SDS_ACTION_FUNCTION_ENTRY:
          continue;
        case SDS_ACTION_SCOPE_BEGIN:
          if ( scope )
          {
            function_bitmap = function_block_scope == scope ? bitmap : 0;
            scope = scope->next_child;
            if ( scope )
            {
              bitmap = bv_new(statement_count, statement_count == 1);
              if ( function_bitmap )
                bv_or(bitmap, function_bitmap);
              scope->statements = bitmap;
              scope->statement_count = bv_count_bits((unsigned int *)bitmap);
            }
          }
          break;
        case SDS_ACTION_SCOPE_END:
          if ( scope && scope->parent )
          {
            next_sibling = scope->next_sibling;
            scope = scope->parent;
            scope->next_child = next_sibling;
            if ( !scope )
              report_internal_error(str_find_scopes_6);
            parent_bitmap = scope->statements;
            bv_or(parent_bitmap, bitmap);
            bitmap = parent_bitmap;
            scope->statement_count = bv_count_bits((unsigned int *)parent_bitmap);
          }
          break;
        default:
          report_internal_error(str_find_scopes_unknown_action);
          break;
      }
    }
    result = block->next;
  }
  return result;
}
