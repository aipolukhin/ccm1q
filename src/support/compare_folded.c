#include "ascii_text.h"

int compare_folded(const char *left, const char *right)
{
  for (;;) {
    int difference = ascii_lower(*left) - ascii_lower(*right);
    if (difference || !*left)
      return difference;
    ++left;
    ++right;
  }
}
