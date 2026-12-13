#include "compiler_abi.h"

extern char __cdecl ccm_template_error(char *message);
void __cdecl out_char(int character);

void __cdecl out_char(int character)
{
    (void)character;
    ccm_template_error("out_char");
}
