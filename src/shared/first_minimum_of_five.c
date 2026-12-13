#include "compiler_abi.h"

int first_minimum_of_five(int first, int second, int third, int fourth, int fifth)
{
  const int values[] = {first, second, third, fourth, fifth};
  int best = 0;
  for (int index = 1; index < 5; ++index)
  {
    if (values[index] < values[best])
      best = index;
  }
  return best + 1;
}
