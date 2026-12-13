/* Recognizes the indirection of a symbol named this with a matching type. */
#include "compiler_abi.h"
extern int __cdecl copy_words8(unsigned int *, unsigned int *);
extern int __cdecl lib_strcmp(const char *Str1, const char *Str2);
extern char ccm1q_ref_text_this[];
extern int __cdecl types_assignable(unsigned int *, unsigned int *, int);
int __cdecl cxx_is_this_indirection(int expression);

int __cdecl cxx_is_this_indirection(int expression)
{
  int result;
  unsigned int dereferenced_type[2];
  unsigned int *child;

  result = false;
  if ( expression )
  {
    child = (unsigned int *)expression;
    if ( *(unsigned char *)(expression + 10) == 19 )
    {
      copy_words8(dereferenced_type, child);
      child = (unsigned int *)child[7];
      if ( *((unsigned char *)child + 10) == 9
        && !lib_strcmp((const char *)(child[7] + 48), ccm1q_ref_text_this)
        && types_assignable(dereferenced_type, (unsigned int *)(child[7] + 24), 0) )
      {
        return true;
      }
    }
  }
  return result;
}
