#include "compiler_abi.h"
extern char fold_path_case;
extern int __cdecl ascii_lower(int);
int __cdecl paths_differ(unsigned char *first_path, unsigned char *second_path);

int __cdecl paths_differ(unsigned char *first_path, unsigned char *second_path)
{
  int first_folded;

  while ( *first_path )
  {
    if ( *first_path != *second_path )
    {
      if ( !fold_path_case || (first_folded = ascii_lower((char)*first_path), first_folded != ascii_lower((char)*second_path)) )
      {
        if ( (*first_path != 47 || *second_path != 92) && (*second_path != 47 || *first_path != 92) )
          return 1;
      }
    }
    ++first_path;
    ++second_path;
  }
  return *second_path != 0;
}
