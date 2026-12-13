/* Save operand text in a free fixed-size slot or on the heap. The byte before the
 * string records ownership. */
#include "compiler_abi.h"
extern size_t __cdecl lib_strlen(const char *Str);
extern unsigned char operand_text_slots[10 * 50];
extern int __cdecl malloc_or_fatal(size_t Size);
extern char *__cdecl lib_strcpy(char *Destination, const char *Source);
char *__cdecl backend_save_operand_text(char *source_text);

char *__cdecl backend_save_operand_text(char *source_text)
{
  unsigned char *heap_record;
  signed int record_bytes;
  int slot_index;
  char *slot;
  char *slot_text;
  char *heap_text;

  record_bytes = lib_strlen(source_text) + 2;
  if ( record_bytes > 50 )
    goto allocate_heap_text_record;
  slot = (char *)operand_text_slots;
  for ( slot_index = 0; slot_index < 10 && *slot; ++slot_index )
    slot += 50;
  if ( slot_index >= 10 )
  {
allocate_heap_text_record:
    heap_record = (unsigned char *)malloc_or_fatal(record_bytes);
    *heap_record = 2;
    heap_text = heap_record + 1;
    lib_strcpy(heap_record + 1, source_text);
    return heap_text;
  }
  else
  {
    *slot = 1;
    slot_text = slot + 1;
    lib_strcpy(slot_text, source_text);
    return slot_text;
  }
}
