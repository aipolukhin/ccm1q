/* Allocate and link an internal symbol, then hash its name when requested. */
#include "compiler_abi.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern unsigned int __cdecl bufd_ptrs(void *, int);
extern void *symbol_pool;
extern int internal_symbol_tail;
extern int internal_symbol_head;
extern int scope_stack_top;
extern char current_storage_class;
extern int __cdecl identifier_hash(const char *identifier);
extern int identifier_buckets[256];
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol_out, char *name, char symbol_class, int hash_it);

unsigned int *__cdecl ccm_create_internal_symbol(unsigned int *symbol_out, char *name, char symbol_class, int hash_it)
{
  int allocated_address;
  int bucket;
  size_t symbol_bytes;
  int symbol;
  int symbol_flags;

  if ( name )
  {
    symbol_flags = 64;
    symbol_bytes = lib_strlen(name) + 52;
    allocated_address = bufd_ptrs(symbol_pool, symbol_bytes);
  }
  else
  {
    symbol_flags = 0;
    allocated_address = bufd_ptrs(symbol_pool, 24);
  }
  *symbol_out = allocated_address;
  if ( internal_symbol_tail )
    *(unsigned int *)internal_symbol_tail = *symbol_out;
  else
    internal_symbol_head = *symbol_out;
  internal_symbol_tail = *symbol_out;
  symbol = *symbol_out;
  *(unsigned int *)symbol = 0;
  *(unsigned int *)(symbol + 4) = 0;
  *(unsigned short *)(symbol + 16) = *(unsigned short *)scope_stack_top;
  *(unsigned int *)(symbol + 12) = 0;
  *(unsigned short *)(symbol + 18) = 0;
  *(unsigned char *)(symbol + 20) = symbol_class;
  *(unsigned char *)(symbol + 21) = current_storage_class;
  *(unsigned int *)(symbol + 8) = symbol_flags;
  if ( (symbol_flags & 0x40) != 0 )
  {
    *(unsigned char *)(symbol + 24) = 0;
    *(unsigned char *)(symbol + 25) = 0;
    *(unsigned short *)(symbol + 26) = 0;
    *(unsigned int *)(symbol + 32) = 0;
    if ( hash_it && *name )
    {
      bucket = identifier_hash(name);
      *(unsigned int *)(symbol + 32) = identifier_buckets[bucket];
      identifier_buckets[bucket] = *symbol_out;
    }
    lib_strcpy((char *)(symbol + 48), name);
  }
  return symbol_out;
}
