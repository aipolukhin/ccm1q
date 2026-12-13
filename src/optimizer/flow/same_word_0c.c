#include "compiler_abi.h"
int __cdecl same_word_0c(int first_record, int second_record);

int __cdecl same_word_0c(int first_record, int second_record)
{
  return *(unsigned int *)(second_record + 12) == *(unsigned int *)(first_record + 12);
}
