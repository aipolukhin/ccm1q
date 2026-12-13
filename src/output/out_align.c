#include "compiler_abi.h"

extern char __cdecl ccm_template_error(char *message);
void __cdecl out_align(int alignment);

void __cdecl out_align(int alignment)
{
    (void)alignment;
    ccm_template_error("out_align");
}
