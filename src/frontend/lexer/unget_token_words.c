#include "compiler_abi.h"
extern int __cdecl ccm_template_error(char *Source);
extern char str_ungettok[];
extern char position_saved;
extern int scanned_token;
extern int spare_token;
int unget_token_words();

int unget_token_words()
{
  int last_scanned_token;

  if ( position_saved )
    ccm_template_error(str_ungettok);
  last_scanned_token = scanned_token;
  scanned_token = spare_token;
  spare_token = last_scanned_token;
  position_saved = 1;
  return last_scanned_token;
}
