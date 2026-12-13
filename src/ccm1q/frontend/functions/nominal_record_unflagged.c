#include "compiler_abi.h"
extern SdsSymbol *cxx_current_class;
int nominal_record_unflagged();

int nominal_record_unflagged()
{
  return cxx_current_class && !cxx_current_class->payload;
}
