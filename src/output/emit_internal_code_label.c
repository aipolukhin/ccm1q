#include "compiler_abi.h"
#include "register_reuse.h"
#include "assembly_output.h"

void emit_internal_code_label(unsigned int label)
{
  reuse_entries_clear(0);
  select_section(0);
  put_internal_label_line(label);
}
