#include "compiler_abi.h"
extern int lib_errno;
extern int virtual_memory_limit;
extern int allocated_bytes;
extern void *__cdecl lib_realloc(void *reserve_probe, size_t new_size);
extern void *__cdecl checked_malloc(size_t new_size);
extern size_t allocation_reserve_size;
extern void __cdecl lib_free(void *reserve_probe);
extern int __cdecl lib_heapmin();
extern int lib_sprintf(char *const limit_message, const char *const Format, ...);
extern char str_not_enough_memory_for_specified[];
extern char diagnostic_message;
extern char str_empty_32[];
extern char *__cdecl lib_strchr(const char *Str, int Val);
extern char pool_allocation_limit_context;
extern char allocate_counted_trace_end[];
extern char __cdecl report_virtual_memory_failure(void);
void *__cdecl allocate_counted(const char *pool_tag, const char *allocation_tag, void *old_block, unsigned int old_size, size_t new_size);

void *__cdecl allocate_counted(const char *pool_tag, const char *allocation_tag, void *old_block, unsigned int old_size, size_t new_size)
{
  char *prefix_end;
  char *message_end;
  char limit_message[72];
  void *reserve_probe;
  void *allocated_block;

  lib_errno = 0;
  if ( virtual_memory_limit && old_size < new_size && (int)(allocated_bytes + new_size - old_size) > virtual_memory_limit )
    return 0;
  if ( old_block )
    allocated_block = lib_realloc(old_block, new_size);
  else
    allocated_block = checked_malloc(new_size);
  if ( allocated_block && !old_block && allocation_reserve_size )
  {
    reserve_probe = checked_malloc(allocation_reserve_size);
    if ( reserve_probe )
    {
      lib_free(reserve_probe);
    }
    else
    {
      lib_free(allocated_block);
      allocated_block = 0;
    }
    lib_heapmin();
  }
  else
  {
    reserve_probe = 0;
  }
  if ( allocated_block && (old_block || !allocation_reserve_size || reserve_probe) )
  {
    allocated_bytes += new_size - old_size;
  }
  else if ( virtual_memory_limit )
  {
    if ( pool_tag )
    {
      lib_sprintf(limit_message, str_not_enough_memory_for_specified, virtual_memory_limit);
      lib_sprintf(&diagnostic_message, str_empty_32, *pool_tag);
      prefix_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(prefix_end, limit_message, &pool_allocation_limit_context);
      message_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(message_end, allocate_counted_trace_end);
      report_virtual_memory_failure();
    }
  }
  lib_errno = 0;
  return allocated_block;
}
