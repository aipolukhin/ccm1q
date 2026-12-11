/* 0048e9b9 allocate_counted (READ: memory: malloc/realloc within a limit, allocated_bytes counted, a message when out of memory) */
#include "ccm1q_raw.h"
extern int lib_errno __asm__("DAT_004b6530");
extern int virtual_memory_limit __asm__("DAT_004b5da4");
extern int allocated_bytes __asm__("DAT_004bb910");
extern void *__cdecl ccm1q_ref_00498890(void *reserve_probe, size_t new_size) __asm__("FUN_00498890");
extern void *__cdecl checked_malloc(size_t new_size) __asm__("FUN_004905df");
extern size_t allocation_reserve_size __asm__("DAT_004b5da8");
extern void __cdecl ccm1q_ref_00497a60(void *reserve_probe) __asm__("FUN_00497a60");
extern int __cdecl ccm1q_ref_00498850() __asm__("FUN_00498850");
extern int lib_sprintf(char *const limit_message, const char *const Format, ...) __asm__("_sprintf");
extern char str_not_enough_memory_for_specified[] __asm__("s_Not_enough_memory_for_specified_-_004b5340");
extern char diagnostic_message __asm__("DAT_004beaa0");
extern char str_empty_004b5370[] __asm__("s_(%c)_004b5370");
extern char *__cdecl lib_strchr(const char *Str, int Val) __asm__("_strchr");
extern _UNKNOWN ccm1q_ref_004b5378 __asm__("DAT_004b5378");
extern char ccm1q_ref_004b537c[] __asm__("DAT_004b537c");
extern char __cdecl report_virtual_memory_failure(void) __asm__("FUN_00418e6f");
void *__cdecl allocate_counted(const char *pool_tag, const char *allocation_tag, void *old_block, unsigned int old_size, size_t new_size) __asm__("FUN_0048e9b9");

void *__cdecl allocate_counted(const char *pool_tag, const char *allocation_tag, void *old_block, unsigned int old_size, size_t new_size)
{
  char *prefix_end; // eax
  char *message_end; // eax
  char limit_message[72]; // [esp+Ch] [ebp-50h] BYREF
  void *reserve_probe; // [esp+54h] [ebp-8h]
  void *allocated_block; // [esp+58h] [ebp-4h]

  lib_errno = 0;
  if ( virtual_memory_limit && old_size < new_size && (int)(allocated_bytes + new_size - old_size) > virtual_memory_limit )
    return nullptr;
  if ( old_block )
    allocated_block = ccm1q_ref_00498890(old_block, new_size);
  else
    allocated_block = checked_malloc(new_size);
  if ( allocated_block && !old_block && allocation_reserve_size )
  {
    reserve_probe = checked_malloc(allocation_reserve_size);
    if ( reserve_probe )
    {
      ccm1q_ref_00497a60(reserve_probe);
    }
    else
    {
      ccm1q_ref_00497a60(allocated_block);
      allocated_block = nullptr;
    }
    ccm1q_ref_00498850();
  }
  else
  {
    reserve_probe = nullptr;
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
      lib_sprintf(&diagnostic_message, str_empty_004b5370, *pool_tag);
      prefix_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(prefix_end, limit_message, &ccm1q_ref_004b5378);
      message_end = lib_strchr(&diagnostic_message, 0);
      lib_sprintf(message_end, ccm1q_ref_004b537c);
      report_virtual_memory_failure();
    }
  }
  lib_errno = 0;
  return allocated_block;
}
