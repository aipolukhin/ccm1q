/* Reverses a nonempty singly linked list of compiler blocks by changing the next pointers. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"

SdsNameListBlock *reverse_symbol_list_blocks(SdsNameListBlock *head)
{
  SdsNameListBlock *reversed = 0;
  do
  {
    SdsNameListBlock *next = head->next;
    head->next = reversed;
    reversed = head;
    head = next;
  }
  while ( head );
  return reversed;
}
