#ifndef CCM1Q_LABEL_TEXT_H
#define CCM1Q_LABEL_TEXT_H

#include "../compiler_records.h"

char *format_internal_label(unsigned int number);
char *format_statement_label(unsigned int number);
char *ccm_symbol_text(SdsSymbol *symbol);

#endif
