#ifndef CCM1Q_DECLARATOR_TYPES_H
#define CCM1Q_DECLARATOR_TYPES_H

#include "../compiler_records.h"

enum SdsDeclaratorFlags {
  SDS_DECLARATOR_NAMED = 1,
  SDS_DECLARATOR_ABSTRACT = 2,
  SDS_DECLARATOR_DIRECT_INIT = 4,
  SDS_DECLARATOR_PREFIX_ONLY = 8,
  SDS_DECLARATOR_VARIABLE_BOUND = 0x10,
  SDS_DECLARATOR_STOP_BEFORE_PARAMETERS = 0x20
};

#ifndef CCM1Q_DATA_SECTION
extern SdsExpression *variable_dimension;
#endif

SdsFunctionDescriptor *begin_parameter_scope(SdsSymbol *member_class);
void parse_declarator(SdsDerivationEntry *rows, int *row_count, int capacity, int flags);
SdsSymbol *find_typedef_symbol(int scope_prefixed);
SdsSymbol *find_declared_symbol(int following_token, int storage_class);
int parse_member_declarations(int allocation_mode, SdsSymbol *tag, SdsSymbol *friend_list,
                              int private_by_default, int base_list);
int parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *storage_class,
                          unsigned char *inline_specifier, unsigned char *linkage);
int slot_flag_or_empty(const SdsDerivationEntry *row);
int parse_declared_type(const SdsTypeHeader *specifier, SdsTypeHeader *declared, int flags);
int parse_parameter_type(const SdsTypeHeader *specifier, SdsTypeHeader *declared, int flags);
int encode_class_name(SdsSymbol *symbol, char *buffer, int position, int buffer_size);
void decay_parameter_type(SdsSymbol *symbol);
int class_register_free(SdsTypeHeader *type_header);
unsigned int parameter_bytes(const SdsFunctionDescriptor *descriptor);
int descriptor_class_code(unsigned int descriptor_flags);
int parameters_assignable(SdsSymbol *first, SdsSymbol *second, int flags);

enum SdsMemberLayout {
    SDS_LAYOUT_PARAMETER = 3,
    SDS_LAYOUT_STRUCT_MEMBER = 5,
    SDS_LAYOUT_UNION_MEMBER = 6
};

int allocate_member_offset(int *byte_count, SdsTypeHeader *type_header,
                           enum SdsMemberLayout layout, SdsSymbol *parameter);

enum SdsDeclarationScope {
  DECLARATION_FILE_SCOPE = 1,
  DECLARATION_REACHABLE_BLOCK = 2,
  DECLARATION_UNREACHABLE_BLOCK = 4
};

int external_declarations(int scope_kind, char default_storage,
                          int inside_linkage_block, int initializer_flags);
int parse_declaration_initializer(SdsSymbol *symbol, int scope_kind, int flags);

void close_initializer_braces(int braced);
int initialize_array(SdsTypeHeader *array_type);
int layout_initializer_type(SdsTypeHeader *type_header);

#endif
