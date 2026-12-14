#ifndef CCM1Q_CXX_RECORD_TYPES_H
#define CCM1Q_CXX_RECORD_TYPES_H

#include "../compiler_records.h"

SdsTypeDescriptor *cxx_underlying_class_descriptor(const SdsTypeHeader *type);
void cxx_reference_to_pointer_type(const SdsTypeHeader *source, SdsTypeHeader *destination);
void cxx_append_virtual_base_initializers(SdsExpression **sequence, SdsExpression *object,
                                          SdsSymbol *descriptor, SdsSymbol *current_base, int offset);
void cxx_append_virtual_base_pointer_assignment(SdsExpression **sequence, SdsExpression *object,
                                               SdsSymbol *descriptor, const SdsTypeHeader *base_type,
                                               unsigned int offset);
void cxx_check_class_initialization(SdsSymbol *class_record, int completing_class);
SdsExpression *cxx_call_or_synthesize_constructor(SdsExpression *object_expression,
                                                  SdsTypeHeader *type, unsigned int mode);
SdsExpression *cxx_build_virtual_cast_thunk_body(SdsTypeHeader *type, int thunk_kind, SdsSymbol *method);
int cxx_build_vector_destructor(const void *object, SdsTypeHeader *type, int destructor_flags);

#endif
