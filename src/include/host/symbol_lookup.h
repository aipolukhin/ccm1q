#ifndef CCM1Q_SYMBOL_LOOKUP_H
#define CCM1Q_SYMBOL_LOOKUP_H

#include "../compiler_records.h"

extern SdsSymbol *current_function_symbol;
#ifndef CCM1Q_DATA_SECTION
extern SdsSymbol *internal_symbol_head;
extern SdsSymbol *internal_symbol_tail;
#endif

SdsSymbol *ccm_create_internal_symbol(const char *name, char symbol_class, int hash_name);
SdsSymbol *new_scoped_symbol(const char *name, char symbol_class);
void ccm_install_internal_symbol(SdsSymbol *symbol, int minimum_scope);
SdsSymbol *find_member_record(SdsSymbol *owner);
int parse_enum_body(SdsSymbol *tag);
SdsSymbol *add_member_symbol(SdsSymbol *owner, SdsTypeHeader *type, int member_flags);
int typedef_tag_type(SdsSymbol *typedef_record, SdsTypeHeader *type_header);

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
