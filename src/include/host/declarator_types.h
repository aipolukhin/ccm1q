#ifndef CCM1Q_DECLARATOR_TYPES_H
#define CCM1Q_DECLARATOR_TYPES_H

#include "../compiler_records.h"

int parse_type_specifiers(SdsTypeHeader *type_header, unsigned char *storage_class,
                          unsigned char *inline_specifier, unsigned char *linkage);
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

#endif
