#include "compiler_abi.h"

extern char ccm_template_error(char *message);
void out_token(unsigned int *token)
{
    (void)token;
    ccm_template_error("out_token");
}
