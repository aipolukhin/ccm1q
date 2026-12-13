#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_ptokpush[];
extern int token_pushed_back;
extern char pushed_back_token;
extern int diagnostic_position;
extern int previous_token_line;
int __cdecl push_back_token(const void *token);

int __cdecl push_back_token(const void *token)
{
  if ( token_pushed_back )
    ccm_template_error(str_ptokpush);
  ccm_copy_bytes_forward(&pushed_back_token, token, 0x38u);
  token_pushed_back = 1;
  diagnostic_position = previous_token_line;
  return previous_token_line;
}
