/* 0043208d reverse_symbol_list_blocks (READ: IDA. Reverses a nonempty singly linked list of compiler blocks by changing the next pointers.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head) __asm__("FUN_0043208d");

SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head)
{
  SdsNameListBlock *reversed = nullptr;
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
