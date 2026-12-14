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
SdsExpression *cxx_build_vector_destructor(const void *object, SdsTypeHeader *type, int destructor_flags);

SdsExpression *cxx_allocate_single_object(SdsTypeHeader *type);
int cxx_probe_class_operator_new(SdsTypeHeader *type);
SdsExpression *cxx_call_operator_new(SdsExpression *arguments, SdsSymbol *class_record);
SdsExpression *cxx_call_operator_delete(SdsExpression *object, SdsSymbol *class_record);
SdsExpression *cxx_prepend_call_argument(SdsExpression *new_argument, SdsExpression *arguments);
SdsExpression *cxx_append_default_call_arguments(SdsExpression *arguments, int formal_index,
                                                int formal_count, SdsTypeHeader *type);
SdsExpression *cxx_build_base_object_argument(SdsExpression *object, SdsSymbol *derived,
                                             SdsSymbol *base);
SdsExpression *cxx_build_vector_new_delete_call(int destruction, SdsSymbol *class_record,
                                               SdsSymbol *method, SdsExpression *object,
                                               SdsExpression *extent, unsigned int flags);
SdsExpression *cxx_build_vector_constructor(SdsExpression *destination, SdsTypeHeader *type,
                                            int construction_mode, SdsExpression *arguments);
SdsExpression *cxx_default_construct_array(SdsExpression *destination, SdsTypeHeader *type,
                                           int construction_mode);
SdsExpression *cxx_synthesize_default_constructor(SdsSymbol *class_record, SdsExpression *object,
                                                  int constructor_mode);
SdsExpression *cxx_build_subobject_constructor(SdsExpression *object, SdsSymbol *member,
                                               SdsSymbol *base, int constructor_mode);
SdsExpression *cxx_build_subobject_copy(SdsExpression *destination, SdsExpression *source,
                                       SdsSymbol *member, SdsSymbol *base, unsigned int copy_flags,
                                       int assignment_operation);
SdsExpression *cxx_build_subobject_destructor(SdsExpression *object, SdsSymbol *member,
                                               SdsSymbol *base, unsigned int destructor_flags,
                                               unsigned int *cleanup_flags, int call_existing);
SdsExpression *cxx_call_or_synthesize_destructor(SdsExpression *object, SdsTypeHeader *type,
                                                  unsigned int destructor_flags, int call_existing,
                                                  unsigned int *cleanup_flags);
SdsExpression *cxx_synthesize_destructor(SdsSymbol *class_record, SdsExpression *object,
                                        char destructor_flags, int call_existing,
                                        unsigned int *cleanup_flags);
int cxx_is_array_of_constructed_type(SdsTypeHeader *type);
int cxx_has_virtual_base(SdsSymbol *class_record);
int cxx_class_requires_copy_assignment(SdsSymbol *class_record);
int cxx_type_can_copy_const(SdsTypeHeader *type, int assignment_operation);
int cxx_allocate_virtual_member_offset(int *next_offset, SdsTypeHeader *type);
int cxx_convert_class_value(SdsTypeHeader *source, SdsTypeHeader *target, SdsExpression **node);
int cxx_compare_base_conversion_types(SdsTypeHeader *candidate, SdsTypeHeader *target,
                                     SdsTypeHeader *previous, int rank_from_source);

#endif
