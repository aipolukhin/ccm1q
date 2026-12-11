/* Inverse of compile_pass (004183be), from its code: pass 1 with a file counts it; pass 1
   without one (no file at all: a fatal message) settles the options (opt_1b sets opt_1a,
   opt_1d sets opt_1c, opt_34 or opt_33 set opt_32) and opens the token space, the listing
   output and the backend tables (open_token_space, open_listing_output,
   init_backend_tables); pass 2 with a file (-o with several files: a fatal message)
   compiles it under the abort jump: its output opened (ccm1q_open_output of the name and
   the mode), the pool and symbol tables reset (reset_pool_2b20, reset_symbol_tables), the
   source begun (begin_source_file of the stream, the name and opt_18), a unit begun
   unless the scanner already opened the translation unit's output (begin_unit of the name, 0), the unit compiled
   (compile_unit); then the source stacks released, the stream slot closed
   (close_stream_slot), the output finished (finish_output), the errors added to the
   total and cleared; other passes nothing.  So the trace and the states before and after
   are a member when the code run on them gives them (inv_compile_pass_member: 1, or 0; -1
   the fatal messages). */
#include "ccm1q_raw.h"
#include "inverse.h"
extern char output_file_given_cp __asm__("DAT_004a26b4");
extern char output_mode_cp[] __asm__("DAT_004b5624");
extern int stream_slot_cp __asm__("DAT_004a26a0");
extern char opt_18_cp __asm__("DAT_004be658");
extern char opt_1a_cp __asm__("DAT_004be65a");
extern char opt_1b_cp __asm__("DAT_004be65b");
extern char opt_1c_cp __asm__("DAT_004be65c");
extern char opt_1d_cp __asm__("DAT_004be65d");
extern char opt_32_cp __asm__("DAT_004be672");
extern char opt_33_cp __asm__("DAT_004be673");
extern char opt_34_cp __asm__("DAT_004be674");

typedef struct { const InvDriverCall *calls; int count, k; } CpState;

static const InvDriverCall *cp_take(CpState *s, int kind)
{
  return s->k < s->count && s->calls[s->k].kind == kind ? &s->calls[s->k++] : 0;
}

#define CP_TAKE(c, kind) do { if ( !((c) = cp_take(s, (kind))) ) return 0; } while ( 0 )
#define CP_STEP(c, address) do { CP_TAKE(c, INV_DRIVER_FOLD_STEP); CP_NEED(c->a == (address)); } while ( 0 )
#define CP_NEED(x) do { if ( !(x) ) return 0; } while ( 0 )

static int cp_pass(CpState *s, int pass, unsigned int source, const InvCompilePassState *before, const InvCompilePassState *after)
{
  const InvDriverCall *c;
  if ( pass == 1 )
  {
    if ( source )
      CP_NEED(after->file_count == before->file_count + 1);
    else
    {
      if ( !before->file_count )
        return -1;   /* (no input file specified: a fatal message) */
      CP_NEED((!opt_1b_cp || opt_1a_cp) && (!opt_1d_cp || opt_1c_cp) && (!(opt_34_cp || opt_33_cp) || opt_32_cp));
      CP_STEP(c, 0x41ac40);   /* (open_token_space) */
      CP_STEP(c, 0x419c40);   /* (open_listing_output) */
      CP_STEP(c, 0x439929);   /* (init_backend_tables) */
    }
    return 1;
  }
  if ( pass != 2 || !source )
    return 1;
  if ( output_file_given_cp && before->file_count > 1 )
    return -1;   /* (cannot use -o with multiple sources: a fatal message) */
  CP_TAKE(c, INV_DRIVER_OPEN_FILE);
  CP_NEED(c->a == source && c->b == (unsigned int)output_mode_cp);
  {
    unsigned int stream = c->value;
    CP_STEP(c, 0x41b228);   /* (reset_pool_2b20) */
    CP_STEP(c, 0x47b41a);   /* (reset_symbol_tables) */
    CP_STEP(c, 0x41b290);   /* (begin_source_file) */
    CP_NEED(c->b == stream && c->c == source && c->d == (unsigned int)(int)opt_18_cp);
    if ( !c->e )   /* (the final assembly stream after the initial token read) */
    {
      CP_TAKE(c, INV_DRIVER_BEGIN_UNIT);
      CP_NEED(c->a == source && !c->b);
    }
  }
  CP_TAKE(c, INV_DRIVER_COMPILE_UNIT);
  CP_STEP(c, 0x41b379);   /* (release_source_stacks) */
  CP_TAKE(c, INV_DRIVER_CLOSE_STREAM);
  CP_NEED(c->a == (unsigned int)&stream_slot_cp);
  CP_STEP(c, 0x418056);   /* (finish_output: the error count after it) */
  CP_NEED(after->error_total == before->error_total + (int)c->e && !after->error_count);
  return 1;
}

int inv_compile_pass_member(int pass, unsigned int source, const InvCompilePassState *before, const InvCompilePassState *after, const InvDriverCall *calls,
                            int count)
{
  CpState s;
  int status;
  s.calls = calls, s.count = count, s.k = 0;
  status = cp_pass(&s, pass, source, before, after);
  return status != 1 ? status : s.k == count;
}
