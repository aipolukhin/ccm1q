#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_lv_repair_action_action[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char lv_repair_action_trace_end[];
extern void __cdecl bv_clear(SdsBitmapChunk *destination);
extern int __cdecl ccm_template_error(char *Source);
extern char str_lv_repair_action[];
extern SdsBitmapChunk *__cdecl alias_class_owners(unsigned int class_index);
extern void __cdecl bv_or(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
extern unsigned int __cdecl bv_set(SdsBitmapChunk *head, unsigned int bit_index, int nonzero_value);
extern unsigned int alias_definition_index_limit;
extern void __cdecl bv_sub(SdsBitmapChunk *destination, const SdsBitmapChunk *source);
void __cdecl lv_repair_action(int flow_statement);

void __cdecl lv_repair_action(int flow_statement)
{
  int entry_index;
  int entry_count;
  unsigned int *chunk;
  unsigned int bit_index;
  const SdsBitmapChunk *owners;
  int *use_record;

  if ( compiler_options.track_scope_lifetimes )
  {
    if ( compiler_options.dump_function_passes )
    {
      lib_printf(str_lv_repair_action_action);
      print_hex_word(&debug_output_file, *(unsigned int *)(flow_statement + 16));
      lib_printf(lv_repair_action_trace_end);
    }
    if ( *(unsigned int *)(flow_statement + 60) )
    {
      bv_clear(*(SdsBitmapChunk **)(flow_statement + 60));
      bv_clear(*(SdsBitmapChunk **)(flow_statement + 56));
    }
    else
    {
      ccm_template_error(str_lv_repair_action);
    }
    if ( *(unsigned char *)(*(unsigned int *)(flow_statement + 12) + 36) != 7 || *(unsigned int *)(*(unsigned int *)(flow_statement + 12) + 28) != flow_statement )
    {
      for ( use_record = *(int **)(flow_statement + 28); use_record; use_record = (int *)*use_record )
      {
        if ( use_record[3] )
        {
          owners = alias_class_owners(use_record[3]);
          bv_or(*(SdsBitmapChunk **)(flow_statement + 56), owners);
        }
        else
        {
          bit_index = *(unsigned int *)(use_record[4] + 32);
          if ( bit_index != -1 )
          {
            if ( *((unsigned char *)use_record + 32) != *((unsigned char *)use_record + 34) )
              bv_set(*(SdsBitmapChunk **)(flow_statement + 56), bit_index, 1);
            if ( *((unsigned char *)use_record + 33) )
            {
              for ( chunk = (unsigned int *)use_record[7]; chunk; chunk = (unsigned int *)*chunk )
              {
                entry_count = chunk[1];
                for ( entry_index = 0; entry_index < entry_count; ++entry_index )
                {
                  if ( chunk[entry_index + 2] >= alias_definition_index_limit )
                    bv_set(*(SdsBitmapChunk **)(flow_statement + 60), bit_index, 1);
                }
              }
              bv_set(*(SdsBitmapChunk **)(flow_statement + 60), bit_index, 1);
            }
          }
        }
      }
      bv_sub(*(SdsBitmapChunk **)(flow_statement + 60), *(const SdsBitmapChunk **)(flow_statement + 56));
    }
  }
}
