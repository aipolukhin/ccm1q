#include "compiler_abi.h"

extern char __cdecl ccm_template_error(char *message);
void __cdecl out_spaces(void);

void __cdecl out_spaces(void)
{
    ccm_template_error("out_spaces");
}
