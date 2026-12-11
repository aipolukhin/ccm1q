/* Inverse of sds_main (00418282), from its code: the errors and their total cleared; the
   poll hook installed (install_poll_hook of compiler_exit); the diagnostics named
   (init_diagnostics "cc68000"); the handles closed, the operand text slots cleared, the
   digit values and register placeholders set, the region names copied
   (close_all_handles, clear_operand_text_slots, init_digit_values,
   init_register_placeholders, copy_region_names); fewer than 3 arguments the usage
   message (refused); the options file read (read_options_file of argv[1]); three passes
   (0, 1, 2), each over the files (compile_pass of the pass and argv[2..]) and then without
   one (compile_pass of the pass, 0); the end (fatal_exit 0).  Checked at fatal_exit (the
   function does not return).  So the trace is a member when the code run on the
   arguments gives it (inv_sds_main_member: 1, or 0; -1 the usage message). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char str_cc68000_sm[] __asm__("s_cc68000_004abf70");
extern char compiler_exit_sm __asm__("FUN_00417fe0");

typedef struct { const InvDriverCall *calls; int count, k; } SmState;

#define SM_STEP(address) do { if ( s.k >= count || calls[s.k].kind != INV_DRIVER_FOLD_STEP || calls[s.k].a != (address) ) return 0; c = &calls[s.k++]; } while ( 0 )
#define SM_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

int inv_sds_main_member(int argc, const char **argv, const InvDriverCall *calls, int count)
{
  SmState s;
  const InvDriverCall *c;
  int pass, j;
  s.k = 0;
  SM_STEP(0x48e360);   /* (install_poll_hook) */
  SM_NEED(c->b == (unsigned int)&compiler_exit_sm);
  SM_STEP(0x418d20);   /* (init_diagnostics) */
  SM_NEED(c->b == (unsigned int)str_cc68000_sm);
  SM_STEP(0x491670);   /* (close_all_handles) */
  SM_STEP(0x41a5f0);   /* (clear_operand_text_slots) */
  SM_STEP(0x48f310);   /* (init_digit_values) */
  SM_STEP(0x467575);   /* (init_register_placeholders) */
  SM_STEP(0x418379);   /* (copy_region_names) */
  if ( argc < 3 )
    return -1;   /* (the usage message) */
  SM_STEP(0x418554);   /* (read_options_file) */
  SM_NEED(c->b == (unsigned int)argv[1]);
  for ( pass = 0; pass < 3; ++pass )
    for ( j = 2; j <= argc; ++j )
    {
      if ( s.k >= count || calls[s.k].kind != INV_DRIVER_COMPILE_PASS )
        return 0;
      c = &calls[s.k++];
      SM_NEED(c->a == (unsigned int)pass && c->b == (j < argc ? (unsigned int)argv[j] : 0));
    }
  SM_STEP(0x417fbb);   /* (fatal_exit) */
  SM_NEED(!c->b);
  return s.k == count;
}
