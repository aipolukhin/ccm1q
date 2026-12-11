/* 0041a62d. Save operand text in a free fixed-size slot or on the heap. The byte before the
 * string records ownership. */
#include "ccm1q_raw.h"
extern size_t __cdecl lib_strlen(const char *Str) __asm__("_strlen");
extern _BYTE operand_text_slots[10 * 50] __asm__("DAT_004b71d8");
extern int __cdecl malloc_or_fatal(size_t Size) __asm__("FUN_004924d0");
extern char *__cdecl lib_strcpy(char *Destination, const char *Source) __asm__("FUN_00496ee0");
char *__cdecl backend_save_operand_text(char *source_text) __asm__("FUN_0041a62d");

char *__cdecl backend_save_operand_text(char *source_text)
{
  _BYTE *heap_record; // eax
  signed int record_bytes; // [esp+Ch] [ebp-Ch]
  int slot_index; // [esp+10h] [ebp-8h]
  char *slot; // [esp+14h] [ebp-4h]
  char *slot_text; // [esp+14h] [ebp-4h]
  char *heap_text; // [esp+14h] [ebp-4h]

  record_bytes = lib_strlen(source_text) + 2;
  if ( record_bytes > 50 )
    goto LABEL_8;
  slot = (char *)operand_text_slots;
  for ( slot_index = 0; slot_index < 10 && *slot; ++slot_index )
    slot += 50;
  if ( slot_index >= 10 )
  {
LABEL_8:
    heap_record = (_BYTE *)malloc_or_fatal(record_bytes);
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
