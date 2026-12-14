#ifndef CCM1Q_DECLARATOR_TYPES_H
#define CCM1Q_DECLARATOR_TYPES_H

#include "../compiler_records.h"

int parse_declared_type(const SdsTypeHeader *specifier, SdsTypeHeader *declared, int flags);
int parse_parameter_type(const SdsTypeHeader *specifier, SdsTypeHeader *declared, int flags);
int class_register_free(SdsTypeHeader *type_header);

#endif
