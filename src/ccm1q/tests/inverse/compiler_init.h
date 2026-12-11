/* Initialization of the linked compiler for inverse tests: sds_main's startup calls,
   the options file, and the end of pass 1 (option finalization; 00439929 sets the
   global registers and 004681a0 the rule lists by opcode). */
#ifndef CCM1Q_COMPILER_INIT_H
#define CCM1Q_COMPILER_INIT_H
extern void (__cdecl *__cdecl ccm1q_ref_0048e360(void (__cdecl *)(int)))(int) __asm__("FUN_0048e360");
extern void __cdecl __noreturn ccm1q_ref_00417fe0(int a1) __asm__("FUN_00417fe0");
extern int __cdecl ccm1q_ref_00418d20(char *Str) __asm__("FUN_00418d20");
extern char str_cc68000[] __asm__("s_cc68000_004abf70");
extern int ccm1q_ref_00491670() __asm__("FUN_00491670");
extern _BYTE *ccm1q_ref_0041a5f0() __asm__("FUN_0041a5f0");
extern int ccm1q_ref_0048f310() __asm__("FUN_0048f310");
extern int ccm1q_ref_00467575() __asm__("FUN_00467575");
extern char **ccm1q_ref_00418379() __asm__("FUN_00418379");
extern __int16 __cdecl read_options_file(char *FileName) __asm__("FUN_00418554");
extern void __cdecl compile_pass(int, char *Source) __asm__("FUN_004183be");
extern void ccm1q_ref_004057e0(void) __asm__("FUN_004057e0");

static void compiler_init(const char *options_file)
{
  ccm1q_ref_0048e360((void (__cdecl *)(int))ccm1q_ref_00417fe0);
  ccm1q_ref_00418d20(str_cc68000);
  ccm1q_ref_00491670();
  ccm1q_ref_0041a5f0();
  ccm1q_ref_0048f310();
  ccm1q_ref_00467575();
  ccm1q_ref_00418379();
  read_options_file((char *)options_file);
  compile_pass(0, "inverse-test.c");
  compile_pass(0, 0);
  compile_pass(1, "inverse-test.c");
  compile_pass(1, 0);
  ccm1q_ref_004057e0();   /* begin_unit's reset of the internal label counter */
}
#endif
