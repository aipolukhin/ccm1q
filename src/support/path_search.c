/* Find an executable along a compiler search path. */
#include "compiler_abi.h"
#include "driver_source.h"

size_t lib_strlen(const char *Str);
char *lib_strcpy(char *Destination, const char *Source);
char *lib_strncpy(char *Destination, const char *Source, size_t Count);
extern char search_path_directory_separator[];
char *lib_strcat(char *Destination, const char *Source);
char *lib_strchr(const char *Str, int Val);

void find_on_path(int access_mode, const char *name, const char *paths,
                  char *found_path, int path_size)
{
  const char *cursor = paths;
  int name_length = lib_strlen(name);

  if (is_absolute_path(name)) {
    if (file_accessible(name, access_mode) && name_length < path_size)
      lib_strcpy(found_path, name);
    else
      found_path[0] = 0;
    return;
  }

  while (cursor) {
    const char *element;
    unsigned int element_length;

    next_path_element(&cursor, &element, &element_length);
    found_path[0] = 0;
    if (element_length && (int)(element_length + 1) < path_size) {
      lib_strncpy(found_path, element, element_length);
      lib_strcpy(found_path + element_length, search_path_directory_separator);
    }
    if (lib_strlen(found_path) + name_length < path_size) {
      lib_strcat(found_path, name);
      if (file_accessible(found_path, access_mode))
        return;
    }
  }
  found_path[0] = 0;
}

void next_path_element(const char **cursor, const char **element, unsigned int *element_length)
{
  const char *separator;

  *element = *cursor;
  separator = lib_strchr(*cursor, ';');
  if ( separator )
  {
    *element_length = separator - *cursor;
    *cursor = separator + 1;
  }
  else
  {
    *element_length = lib_strlen(*cursor);
    *cursor = 0;
  }
}
