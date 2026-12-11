/* 0041b753. Scan pragma text, dispatch the recognized directive and return the scanner token
 * kind. */
/* Hex-Rays recovery with the original scanner's entire escaped 56-byte window. */
typedef unsigned int ccm_u32;
typedef unsigned short ccm_u16;
typedef struct ccm_pragma_token {
  unsigned char unknown_00[16];
  char spelling_10[40];
} ccm_pragma_token;
typedef struct ccm_pragma_entry {
  const char *keyword;
  int (__cdecl *handler)(void);
} ccm_pragma_entry;
typedef char token_size_56[(sizeof(ccm_pragma_token)==56)?1:-1];
typedef char spelling_offset_16[(__builtin_offsetof(ccm_pragma_token,spelling_10)==16)?1:-1];
typedef char entry_size_8[(sizeof(ccm_pragma_entry)==8)?1:-1];
extern ccm_pragma_entry ccm_pragma_entries[] __asm__("PTR_s_srcpath_004a3a60");
extern short __cdecl ccm_scan_token(ccm_pragma_token *,int) __asm__("FUN_0046c252");
extern int __cdecl ccm_compare(const char *,const char *) __asm__("_strcmp");
extern char __cdecl ccm_pragma_warning(char *) __asm__("FUN_00490030");
extern char ccm_ignored_pragma[] __asm__("s_ignored_pragma_004a3f24");
int __cdecl ccm_process_pragma(void) __asm__("FUN_0041b753");
int __cdecl ccm_process_pragma(void)
{
  ccm_pragma_token token;
  ccm_pragma_entry *entry=ccm_pragma_entries;
  ccm_u16 kind=(ccm_u16)ccm_scan_token(&token,2);
  if(kind==57) {
    while(entry->keyword) {
      if(ccm_compare(entry->keyword,token.spelling_10)==0) {
        kind=(ccm_u16)entry->handler();
        goto consume_remainder;
      }
      ++entry;
    }
  }
  ccm_pragma_warning(ccm_ignored_pragma);
consume_remainder:
  while(kind!=55)kind=(ccm_u16)ccm_scan_token(&token,2);
  return (int)kind;
}
