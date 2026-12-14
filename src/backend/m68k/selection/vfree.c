#include "compiler_abi.h"
#include "memory_options.h"

int lib_sprintf(char *const buffer, const char *const format, ...);
extern char str_vfree_not_a_virtual_in_sp[];
extern char diagnostic_message;
extern char str_empty_36[];
char *lib_strchr(const char *text, int character);
extern char pool_release_context;
extern char vfree_trace_end[];
char report_virtual_memory_failure(void);

void vfree(SdsVirtualPool *pool, const void *mark)
{
  if (mark)
  {
    unsigned int group_bytes = pool->buffers_per_group * pool->buffer_bytes;
    unsigned short group;
    unsigned long base;
    unsigned long address = (unsigned long)mark;
    for ( group = 0; group < pool->group_capacity; ++group )
    {
      base = (unsigned long)pool->groups[group][0];
      if ( base <= address && base + group_bytes > address )
        break;
    }
    if ( group == pool->group_capacity )
    {
      char message_text[60];
      lib_sprintf(message_text, str_vfree_not_a_virtual_in_sp, address, pool);
      lib_sprintf(&diagnostic_message, str_empty_36, pool->tag);
      char *message_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(message_end, message_text, &pool_release_context);
      message_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(message_end, vfree_trace_end);
      report_virtual_memory_failure();
      return;
    }

    unsigned int group_offset = address - base;
    pool->current_group = group;
    pool->current_buffer = (int)group_offset >> pool->buffer_shift;
    pool->used_bytes = group_offset & pool->buffer_offset_mask;
  }
  else
  {
    pool->current_group = 0;
    pool->current_buffer = 0;
    pool->used_bytes = 0;
  }
  pool->cursor_flags = 0;
  pool->current_slot = &pool->groups[pool->current_group][pool->current_buffer];
}
