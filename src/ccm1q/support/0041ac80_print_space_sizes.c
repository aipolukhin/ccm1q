/* 0041ac80 print_space_sizes (READ: under opt_5f the real sizes of the virtual spaces (tokens, symbols, nodes, ...) printed) */
#include "ccm1q_raw.h"
extern int lib_printf(const char *const Format, ...) __asm__("FID_conflict:_wprintf");
extern char str_virtual_space_real_size_in_bytes[] __asm__("s_Virtual_Space_Real_size_in_bytes_004a2c48");
extern char str_empty_004a2c70[] __asm__("s_=============_==================_004a2c70");
extern char str_v_tokens[] __asm__("s_v_tokens_%ld_004a2c98");
extern void *ccm1q_ref_004a2b20 __asm__("DAT_004a2b20");
extern char str_v_syms[] __asm__("s_v_syms_%ld_004a2cb0");
extern void *symbol_pool __asm__("DAT_004a2b24");
extern char str_v_enode[] __asm__("s_v_enode_%ld_004a2cc8");
extern void *node_pool __asm__("DAT_004a2b28");
extern char str_v_typev[] __asm__("s_v_typev_%ld_004a2ce0");
extern void *ccm1q_ref_004a2b2c __asm__("DAT_004a2b2c");
extern char str_v_block[] __asm__("s_v_block_%ld_004a2cf8");
extern void *ccm1q_ref_004a2b30 __asm__("DAT_004a2b30");
extern char str_v_func[] __asm__("s_v_func_%ld_004a2d10");
extern void *saved_token_pool __asm__("DAT_004a2b34");
extern char str_v_action[] __asm__("s_v_action_%ld_004a2d28");
extern void *ccm1q_ref_004a2b38 __asm__("DAT_004a2b38");
extern char str_v_preds[] __asm__("s_v_preds_%ld_004a2d40");
extern void *ccm1q_ref_004a2b3c __asm__("DAT_004a2b3c");
extern char str_v_index[] __asm__("s_v_index_%ld_004a2d58");
extern void *ccm1q_ref_004a2b40 __asm__("DAT_004a2b40");
extern char str_v_assigns[] __asm__("s_v_assigns_%ld_004a2d70");
extern void *ccm1q_ref_004a2b5c __asm__("DAT_004a2b5c");
extern char str_v_bvchunk[] __asm__("s_v_bvchunk_%ld_004a2d88");
extern void *ccm1q_ref_004a2b4c __asm__("DAT_004a2b4c");
extern char str_v_loop[] __asm__("s_v_loop_%ld_004a2da0");
extern void *ccm1q_ref_004a2b44 __asm__("DAT_004a2b44");
extern char str_v_members[] __asm__("s_v_members_%ld_004a2db8");
extern void *ccm1q_ref_004a2b48 __asm__("DAT_004a2b48");
extern char str_v_objects[] __asm__("s_v_objects_%ld_004a2dd0");
extern void *ccm_owner_pool __asm__("DAT_004a2b50");
extern char str_v_objrefs[] __asm__("s_v_objrefs_%ld_004a2de8");
extern void *ccm1q_ref_004a2b54 __asm__("DAT_004a2b54");
extern char str_v_tmrg[] __asm__("s_v_tmrg_%ld_004a2e00");
extern void *ccm1q_ref_004a2b58 __asm__("DAT_004a2b58");
extern char opt_5f __asm__("DAT_004be69f");
extern void __cdecl free_virtual_space(unsigned __int16 *Block) __asm__("FUN_0048f170");
extern char keep_output_flag __asm__("DAT_004a26ac");
void print_space_sizes() __asm__("FUN_0041ac80");

void print_space_sizes()
{
  if ( opt_5f )
  {
    lib_printf(str_virtual_space_real_size_in_bytes);
    lib_printf(str_empty_004a2c70);
    lib_printf(
      str_v_tokens,
      (*((unsigned __int16 *)ccm1q_ref_004a2b20 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b20 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b20 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b20 + 5)
    + 40);
    lib_printf(
      str_v_syms,
      (*((unsigned __int16 *)symbol_pool + 6) + 4)
    * *((unsigned __int16 *)symbol_pool + 5)
    * *((unsigned __int8 *)symbol_pool + 8)
    + 4 * *((unsigned __int16 *)symbol_pool + 5)
    + 40);
    lib_printf(
      str_v_enode,
      (*((unsigned __int16 *)node_pool + 6) + 4)
    * *((unsigned __int16 *)node_pool + 5)
    * *((unsigned __int8 *)node_pool + 8)
    + 4 * *((unsigned __int16 *)node_pool + 5)
    + 40);
    lib_printf(
      str_v_typev,
      (*((unsigned __int16 *)ccm1q_ref_004a2b2c + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b2c + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b2c + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b2c + 5)
    + 40);
    lib_printf(
      str_v_block,
      (*((unsigned __int16 *)ccm1q_ref_004a2b30 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b30 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b30 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b30 + 5)
    + 40);
    lib_printf(
      str_v_func,
      (*((unsigned __int16 *)saved_token_pool + 6) + 4)
    * *((unsigned __int16 *)saved_token_pool + 5)
    * *((unsigned __int8 *)saved_token_pool + 8)
    + 4 * *((unsigned __int16 *)saved_token_pool + 5)
    + 40);
    lib_printf(
      str_v_action,
      (*((unsigned __int16 *)ccm1q_ref_004a2b38 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b38 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b38 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b38 + 5)
    + 40);
    lib_printf(
      str_v_preds,
      (*((unsigned __int16 *)ccm1q_ref_004a2b3c + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b3c + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b3c + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b3c + 5)
    + 40);
    lib_printf(
      str_v_index,
      (*((unsigned __int16 *)ccm1q_ref_004a2b40 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b40 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b40 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b40 + 5)
    + 40);
    lib_printf(
      str_v_assigns,
      (*((unsigned __int16 *)ccm1q_ref_004a2b5c + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b5c + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b5c + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b5c + 5)
    + 40);
    lib_printf(
      str_v_bvchunk,
      (*((unsigned __int16 *)ccm1q_ref_004a2b4c + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b4c + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b4c + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b4c + 5)
    + 40);
    lib_printf(
      str_v_loop,
      (*((unsigned __int16 *)ccm1q_ref_004a2b44 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b44 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b44 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b44 + 5)
    + 40);
    lib_printf(
      str_v_members,
      (*((unsigned __int16 *)ccm1q_ref_004a2b48 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b48 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b48 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b48 + 5)
    + 40);
    lib_printf(
      str_v_objects,
      (*((unsigned __int16 *)ccm_owner_pool + 6) + 4)
    * *((unsigned __int16 *)ccm_owner_pool + 5)
    * *((unsigned __int8 *)ccm_owner_pool + 8)
    + 4 * *((unsigned __int16 *)ccm_owner_pool + 5)
    + 40);
    lib_printf(
      str_v_objrefs,
      (*((unsigned __int16 *)ccm1q_ref_004a2b54 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b54 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b54 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b54 + 5)
    + 40);
    lib_printf(
      str_v_tmrg,
      (*((unsigned __int16 *)ccm1q_ref_004a2b58 + 6) + 4)
    * *((unsigned __int16 *)ccm1q_ref_004a2b58 + 5)
    * *((unsigned __int8 *)ccm1q_ref_004a2b58 + 8)
    + 4 * *((unsigned __int16 *)ccm1q_ref_004a2b58 + 5)
    + 40);
  }
  if ( !keep_output_flag )
  {
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b20);
    free_virtual_space((unsigned __int16 *)symbol_pool);
    free_virtual_space((unsigned __int16 *)node_pool);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b2c);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b30);
    free_virtual_space((unsigned __int16 *)saved_token_pool);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b38);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b3c);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b40);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b5c);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b4c);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b44);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b48);
    free_virtual_space((unsigned __int16 *)ccm_owner_pool);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b54);
    free_virtual_space((unsigned __int16 *)ccm1q_ref_004a2b58);
  }
}
