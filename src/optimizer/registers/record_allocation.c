#include "compiler_abi.h"
#include "options_file.h"
extern int lib_printf(const char *const Format, ...);
extern char str_allocating[];
extern int __cdecl print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_reg[];
extern char *register_names;
extern char str_offset[];
extern int __cdecl append_allocation(int);
int __cdecl record_allocation(int binding, char binding_class, int binding_value);

int __cdecl record_allocation(int binding, char binding_class, int binding_value)
{
  int result;

  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_allocating);
    print_hex_word(&debug_output_file, binding);
    if ( binding_class == 97 )
      result = lib_printf(str_reg, (&register_names)[binding_value]);
    else
      result = lib_printf(str_offset, binding_value);
  }
  if ( binding )
  {
    *(unsigned char *)(binding + 48) |= 1u;
    *(unsigned char *)(binding + 92) = binding_class;
    *(unsigned int *)(binding + 88) = binding_value;
    return append_allocation(binding);
  }
  return result;
}
