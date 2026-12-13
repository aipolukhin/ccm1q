#include "compiler_abi.h"

extern char ccm_template_error(char *message);
void out_align(int alignment)
{
    (void)alignment;
    ccm_template_error("out_align");
}
