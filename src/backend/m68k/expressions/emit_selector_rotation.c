#include "compiler_abi.h"
#include "type_queries.h"
#include "driver_diagnostics.h"
#include "register_text.h"
#include "driver_streams.h"
#include "switch_strategy.h"

int lib_fprintf(FILE *stream, const char *format, ...);
extern char str_t_gror_1[];
extern char str_ror_b[];
extern char str_ro_w[];
extern char str_swap[];
extern char str_ro_l[];
extern char str_t_gror_2[];

void emit_selector_rotation(SdsExpression *selector, int count)
{
  unsigned int selector_class = backend_type_class(&selector->type_header);
  int width = class_size_bytes(selector_class);
  const char *name = register_names[selector->register_id];

  if (8 * width <= count)
    report_internal_error(str_t_gror_1);
  switch (width) {
    case 1:
      lib_fprintf(asm_output, str_ror_b, count, name);
      return;
    case 2:
      if (count <= 8)
        lib_fprintf(asm_output, str_ro_w, 'R', count, name);
      else
        lib_fprintf(asm_output, str_ro_w, 'L', 16 - count, name);
      return;
    case 4:
      if (count <= 8) {
        lib_fprintf(asm_output, str_ro_l, 'R', count, name);
      } else if (count < 24) {
        lib_fprintf(asm_output, str_swap, name);
        if (count < 16)
          lib_fprintf(asm_output, str_ro_l, 'L', 16 - count, name);
        else if (count > 16)
          lib_fprintf(asm_output, str_ro_l, 'R', count - 16, name);
      } else {
        lib_fprintf(asm_output, str_ro_l, 'L', 32 - count, name);
      }
      return;
    default:
      report_internal_error(str_t_gror_2);
  }
}
