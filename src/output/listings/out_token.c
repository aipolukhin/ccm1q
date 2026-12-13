#include "compiler_abi.h"

extern char __cdecl ccm_template_error(char *message);
void __cdecl out_token(unsigned int *token);

void __cdecl out_token(unsigned int *token)
{
    (void)token;
    ccm_template_error("out_token");
}
