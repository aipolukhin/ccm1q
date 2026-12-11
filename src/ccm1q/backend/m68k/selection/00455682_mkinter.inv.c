/* Inverse of mkinter (00455682), from its code: the temporary count (DAT_004a7b7c) one
   more names "_t_%d"; DAT_004bd6c0 set: the template error "mkinter"; the frame word v7:
   +4 of DAT_004be880 when it is DAT_004be878, else DAT_004be878; an internal symbol of
   class 96 (ccm_create_internal_symbol, not hashed), its flags +8 0x40010a, at +0x18 the
   type (a1's header with clear_qualifiers 0xc0/3 on a copy), +0x2c v7.  With a return label
   and a current function the symbol is moved: the tail before back (its link 0), and when
   the function symbol's first word is a symbol, inserted after it.  So the symbol gives:
   the count before (the name's number less one), the type before (inv_clear_qualifiers of
   +0x18: a1's header; a1 is not changed), whether it moved, the tail before (moved: the
   tail as it is, its link before any; else the symbol's predecessor — on the head's list, or
   off it whose link is this one — or none) and, moved
   into the function's list, that symbol's link before (the moved one's link).  1, or 0 when
   the symbol is not the call's. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern int temporaries_count_mkinter __asm__("DAT_004a7b7c");
extern int frame_base_mkinter __asm__("DAT_004be880");
extern int frame_mark_mkinter __asm__("DAT_004be878");
extern unsigned int *internal_symbol_tail_mkinter __asm__("DAT_004bc81c");
extern unsigned int *internal_symbol_head_mkinter __asm__("DAT_004bcc28");
extern int return_label_mkinter __asm__("DAT_004bd6ac");
extern unsigned int **current_function_symbol_mkinter __asm__("DAT_004bd6a8");
extern unsigned short *scope_stack_top_mkinter __asm__("DAT_004bcc24");
extern unsigned char current_storage_class_mkinter __asm__("DAT_004bdc14");
long strtol(const char *text, char **end, int base);

int inv_mkinter(unsigned int *symbol, InvMkinter *before)
{
  const unsigned char *bytes = (const unsigned char *)symbol;
  char name[24];
  long number;
  int v7 = frame_base_mkinter && frame_mark_mkinter == frame_base_mkinter ? *(int *)(frame_base_mkinter + 4) : frame_mark_mkinter;
  const unsigned int *link;
  memset(before, 0, sizeof(*before));
  if ( strncmp((const char *)bytes + 48, "_t_", 3) )
    return 0;
  number = strtol((const char *)bytes + 51, 0, 10);
  snprintf(name, sizeof(name), "_t_%d", (int)number);
  if ( strcmp(name, (const char *)bytes + 48) || number != temporaries_count_mkinter )
    return 0;
  before->count = (int)number - 1;
  if ( symbol[1] || symbol[2] != 0x40010au || symbol[3] || ((const unsigned short *)symbol)[9] || ((const unsigned short *)symbol)[8] != *scope_stack_top_mkinter
       || bytes[20] != 96 || bytes[21] != current_storage_class_mkinter || symbol[8] || (int)symbol[11] != v7 )
    return 0;
  memcpy(&before->type, bytes + 24, sizeof(before->type));
  before->type_ways = inv_clear_qualifiers(&before->type, 0xc0, 3, before->indices, &before->index_count, &before->free_bits);
  if ( !before->type_ways )
    return 0;
  before->moved = return_label_mkinter && current_function_symbol_mkinter;
  if ( before->moved )
  {
    unsigned int *first = *current_function_symbol_mkinter;
    if ( !internal_symbol_tail_mkinter || *internal_symbol_tail_mkinter )
      return 0;   /* (the tail's link 0) */
    if ( first )
    {
      if ( *first != (unsigned int)symbol )
        return 0;
      before->first = first, before->first_link = symbol[0];
    }
    else if ( symbol[0] )
      return 0;
    return 1;
  }
  if ( internal_symbol_tail_mkinter != symbol || symbol[0] )
    return 0;
  if ( internal_symbol_head_mkinter == symbol )
    before->tail_none = 1;
  for ( link = internal_symbol_head_mkinter; link && link != symbol; link = (const unsigned int *)*link )
    if ( *link == (unsigned int)symbol )
    {
      before->predecessor = link;
      break;
    }
  if ( !before->tail_none && !before->predecessor )
    before->tail_off_list = 1;   /* (an internal symbol off the head's list whose link is this one) */
  return 1;
}
