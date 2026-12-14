#include "compiler_abi.h"
#include "driver_source.h"
#include "ascii_text.h"

extern char fold_path_case;
int paths_differ(const char *first_path, const char *second_path)
{
  while ( *first_path )
  {
    if ( *first_path != *second_path )
    {
      if ( !fold_path_case || ascii_lower(*first_path) != ascii_lower(*second_path) )
      {
        if ( (*first_path != '/' || *second_path != '\\') && (*second_path != '/' || *first_path != '\\') )
          return 1;
      }
    }
    ++first_path;
    ++second_path;
  }
  return *second_path != 0;
}
