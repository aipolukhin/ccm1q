/* Inverse of related_record_index (00461afe), from its code: the owner's first related
   record (+0x50) live (+0x14 byte) for the current handle (DAT_004b8790: its +0x0c, it) is
   reused; none: a new one (allocate_related_record, its index definition_index, the
   handle's word and the handle, the owner) pushed; its status 0; the value its index.  So
   the value gives the record (the owner's of the handle with that index) by ways: (1)
   reused (its status before nonzero, none live of the handle before it); (2) made (the
   owner's head, the definition list's last entry, the list before its next).  The ways. */
#include "ccm1q_raw.h"
#include "inverse.h"

extern unsigned int *current_handle_related __asm__("DAT_004b8790");
extern unsigned int definition_list_related[2] __asm__("DAT_004b85e8");
extern unsigned int definition_count_related __asm__("DAT_004bd644");

int inv_related_record_index(const unsigned char *owner, unsigned int value, const unsigned int **record)
{
  const unsigned int *at, *head = *(const unsigned int *const *)(owner + 0x50);
  int ways = 0, list_ways;
  *record = 0;
  for ( at = head; at; at = (const unsigned int *)at[0] )
  {
    if ( at[3] == current_handle_related[3] && (const unsigned int *)at[4] == current_handle_related && at[1] == value && !((const unsigned char *)at)[20] )
      break;
    if ( ((const unsigned char *)at)[20] && at[3] == current_handle_related[3] && (const unsigned int *)at[4] == current_handle_related )
      return 0;
  }
  if ( !at )
    return 0;
  *record = at, ways |= 1;
  /* (made: its index the definition count before, the definition list's last entry) */
  if ( at == head && (const unsigned char *)at[2] == owner && definition_count_related == value + 1 )
  {
    const unsigned char *predecessor;
    if ( (list_ways = inv_append_index_entry(definition_list_related, (unsigned int)at, &predecessor)) )
      ways |= 2;
  }
  return ways;
}
