#include "compiler_abi.h"

char ccm_template_error(char *message);
void out_char(int character)
{
    (void)character;
    ccm_template_error("out_char");
}
