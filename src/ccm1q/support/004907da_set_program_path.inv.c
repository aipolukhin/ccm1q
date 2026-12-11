/* Inverse of set_program_path (004907da), from its code: an absolute program name
   (is_absolute_path) with a base name (basename_offset not 0) is the program path; else the
   name is found on PATH (environment_value, find_executable into found_program_path), then
   in the working directory (the C library's getcwd, find_executable): a found absolute path
   with a base name is the program path (program_path, program_base_offset); then the name's
   stem is cut (stem_end_offset: its byte made 0) and its base name returned
   (path_basename).  So the trace (the tests', the offsets', the searches' records, the
   found buffer's byte read between them) and the state after give the name; the cut byte
   before is any (inv_set_program_path_member: 1, or 0). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char str_path_variable_program[] __asm__("DAT_004b5870");
extern char found_program_path_program[] __asm__("DAT_004bb938");
extern unsigned int program_path_program __asm__("DAT_004b586c");
extern int program_base_offset_program __asm__("DAT_004bb930");

/* a found path tried: its absolute test and base offset (*set when it became the program
   path); a buffer left empty has no test (allowed only where the buffer is not read after) */
static int found_tried(const InvDriverCall *calls, int count, int *k, int *set, int empty_allowed)
{
  unsigned int found = (unsigned int)found_program_path_program;
  if ( *k >= count || calls[*k].kind != INV_DRIVER_IS_ABSOLUTE || calls[*k].a != found )
    return empty_allowed;
  if ( !calls[(*k)++].value )
    return 1;
  if ( *k >= count || calls[*k].kind != INV_DRIVER_BASENAME_OFFSET || calls[*k].a != found )
    return 0;
  if ( calls[(*k)++].value )
    *set = 1;
  return 1;
}

int inv_set_program_path_member(const char *program_name, const char *value, const InvDriverCall *calls, int count)
{
  unsigned int name = (unsigned int)program_name, found = (unsigned int)found_program_path_program;
  int k = 1, set = 0, offset = 0;
  if ( count < 1 || calls[0].kind != INV_DRIVER_IS_ABSOLUTE || calls[0].a != name )
    return 0;
  if ( calls[0].value )
  {
    if ( count < 2 || calls[1].kind != INV_DRIVER_BASENAME_OFFSET || calls[1].a != name )
      return 0;
    k = 2;
    if ( (offset = (int)calls[1].value) )
      set = 2;
  }
  if ( !set )
  {
    if ( k + 1 >= count || calls[k].kind != INV_DRIVER_ENV_VALUE || calls[k].a != (unsigned int)str_path_variable_program || calls[k + 1].kind != INV_DRIVER_FIND_EXECUTABLE
         || calls[k + 1].a != name || calls[k + 1].b != calls[k].value || calls[k + 1].c != found || calls[k + 1].d != 1026 )
      return 0;
    k += 2;
    if ( !found_tried(calls, count, &k, &set, 1) )   /* (the first search's buffer: overwritten by the second) */
      return 0;
    if ( !set )
    {
      if ( k >= count || calls[k].kind != INV_DRIVER_FIND_EXECUTABLE || calls[k].a != name || calls[k].c != found || calls[k].d != 1026 )
        return 0;
      ++k;
      if ( found_program_path_program[0] && !found_tried(calls, count, &k, &set, 0) )
        return 0;
    }
    if ( set )
      offset = (int)calls[k - 1].value;
  }
  if ( set == 2 ? program_path_program != name || program_base_offset_program != offset
                : set && (program_path_program != found || program_base_offset_program != offset) )
    return 0;
  if ( k + 1 >= count || calls[k].kind != INV_DRIVER_STEM_END || calls[k].a != name || program_name[calls[k].value] || calls[k + 1].kind != INV_DRIVER_BASENAME
       || calls[k + 1].a != name || calls[k + 1].value != (unsigned int)value )
    return 0;
  return count == k + 2;
}
