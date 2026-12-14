#include "compiler_abi.h"
#include "symbol_kinds.h"
#include "options_file.h"

int lib_printf(const char *const Format, ...);
extern char str_allocating[];
int print_hex_word(FILE *Stream, int);
extern FILE debug_output_file;
extern char str_reg[];
extern const char *register_names[25];
extern char str_offset[];
int append_allocation(int);
int record_allocation(int binding, char binding_class, int binding_value)
{
  int result;

  result = compiler_options.dump_function_passes;
  if ( compiler_options.dump_function_passes )
  {
    lib_printf(str_allocating);
    print_hex_word(&debug_output_file, binding);
    if ( binding_class == SDS_SYMBOL_REGISTER_OBJECT )
      result = lib_printf(str_reg, register_names[binding_value]);
    else
      result = lib_printf(str_offset, binding_value);
  }
  if ( binding )
  {
    SdsSourceBinding *entry = (SdsSourceBinding *)binding;
    entry->binding_flags |= 1u;
    entry->location_class = binding_class;
    entry->location_value = binding_value;
    return append_allocation(binding);
  }
  return result;
}
