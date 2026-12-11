/* 0042a033 cxx_linkage_differs (READ: IDA. Compares the declaration linkage byte with the current linkage, with the original exception for function declarations carrying flag 0x40.) */
#include "ccm1q_raw.h"
extern signed char current_storage_class __asm__("DAT_004bdc14");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
BOOL __cdecl cxx_linkage_differs(SdsNominalRecordCandidate *symbol) __asm__("FUN_0042a033");

BOOL __cdecl cxx_linkage_differs(SdsNominalRecordCandidate *symbol)
{
  const signed char declared_linkage = symbol->declared_linkage_15;
  return declared_linkage != current_storage_class
      && current_storage_class != 1
      && (declared_linkage != 1 || ((symbol->flags_08 & 0x40) != 0
                                   && header_is_function(&symbol->type_header_18)));
}
