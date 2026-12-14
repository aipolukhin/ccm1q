#include "compiler_abi.h"
#include "scanner_text.h"
#include "scanner_token_source.h"
#include "driver_diagnostics.h"

extern char str_ungettok[];
extern char position_saved;
void unget_token_words(void)
{
  SdsScannedTokenText *last_scanned_token;

  if ( position_saved )
    report_internal_error(str_ungettok);
  last_scanned_token = scanned_token;
  scanned_token = spare_token;
  spare_token = last_scanned_token;
  position_saved = 1;
}
