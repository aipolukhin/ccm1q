#ifndef CCM1Q_DECLARATOR_TYPES_H
#define CCM1Q_DECLARATOR_TYPES_H

#include "../compiler_records.h"

int parse_declared_type(const SdsTypeHeader *specifier, SdsTypeHeader *declared, int flags);
int parse_parameter_type(const SdsTypeHeader *specifier, SdsTypeHeader *declared, int flags);
int encode_class_name(SdsSymbol *symbol, char *buffer, int position, int buffer_size);
void decay_parameter_type(SdsSymbol *symbol);
int class_register_free(SdsTypeHeader *type_header);

#endif
