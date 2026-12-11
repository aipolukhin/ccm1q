/* Inverse of repl_local (004054bc), from its code: an action's variable (+0x18 word, the
   template error for none) of class 102 with a location (+4): the action's kind (+0x15)
   20, the value the action; else kind 10 and the subtype (+0x18 byte, over the variable
   word's low byte): 1 with the register (+0x1c) for class 97, 2 with the negated offset
   for one, else 4; the variable's name (+0x30) copied to +0x20 (allocate_action_bytes,
   strcpy), the value the copy.  So the action after gives the variable: kind 20 its word;
   kind 10 one of the 256 words with the after's upper 24 bits (*variable_high: the family,
   the low byte any) whose class, location and name the subtype, +0x1c and the copy tell.
   inv_repl_local_holds reads one variable (a member) against the action and the value:
   1, or 0. */
#include "ccm1q_raw.h"
#include "inverse.h"

int inv_repl_local_holds(const unsigned char *action, const void *value, const unsigned char *variable, unsigned int *variable_high)
{
  unsigned int word = *(const unsigned int *)(action + 0x18);
  int location = *(const int *)(variable + 4), subtype;
  const char *copy = *(const char *const *)(action + 0x20);
  if ( (signed char)variable[20] == 102 && location )
    return *variable_high = word, action[0x15] == 20 && value == action && word == (unsigned int)variable;
  *variable_high = word & ~0xffu;
  if ( action[0x15] != 10 || (word & ~0xffu) != ((unsigned int)variable & ~0xffu) )
    return 0;
  subtype = (signed char)variable[20] == 97 ? 1 : location ? 2 : 4;
  if ( (int)(word & 0xff) != subtype || (subtype == 1 && *(const int *)(action + 0x1c) != location)
       || (subtype == 2 && *(const int *)(action + 0x1c) != -location) )
    return 0;
  return copy && value == copy && !strcmp(copy, (const char *)variable + 48);
}
