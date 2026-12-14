#ifndef CCM1Q_SYMBOL_LOOKUP_H
#define CCM1Q_SYMBOL_LOOKUP_H

#include "../compiler_records.h"

extern SdsSymbol *current_function_symbol;

enum SdsSymbolLookupFlags {
    SDS_LOOKUP_TAG = 1,
    SDS_LOOKUP_AT_OR_ABOVE_FLOOR = 4,
    SDS_LOOKUP_STOP_AT_FILE_SCOPE = 8,
    SDS_LOOKUP_FILE_SCOPE_ONLY = 16
};

SdsSymbol *ccm_find_internal_symbol(char lookup_flags);
SdsSymbol *declare_implicit_with_storage(SdsTypeHeader *type_header, int allow_local_redeclaration,
                                         int assign_internal_name, char storage_class);
SdsSymbol *find_symbol_of_type(unsigned int flags, const SdsTypeHeader *requested_type);
SdsSymbol *declare_implicit_symbol(SdsTypeHeader *type_header,
                                  int allow_local_redeclaration,
                                  int assign_internal_name);

#endif
