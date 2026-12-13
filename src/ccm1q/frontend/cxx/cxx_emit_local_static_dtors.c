/* Walk pending local static objects in original order and queue a destructor expression conditional on each initialization guard. Whole-image caller discards EAX. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_static_destructor_list;
extern SdsNameListBlock *cxx_local_static_dtors;
extern SdsTypeHeader void_type_header;
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head);
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source);
extern int __cdecl ccm_qualifier_test(SdsTypeHeader *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask);
extern SdsTypeHeader *__cdecl clear_qualifiers(SdsTypeHeader *type_header, char qualifier_mask, int derived_kind_mask);
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset);
extern SdsExpression *__cdecl make_address_of_function(int value);
extern int __cdecl base_type_is_array(SdsTypeHeader *type_header);
extern int __cdecl cxx_build_vector_destructor(unsigned int *object_expression, SdsTypeHeader *type_header, int destructor_flags);
extern SdsTypeDescriptor *__cdecl struct_descriptor(SdsTypeHeader *type_header);
extern SdsSymbol *__cdecl cxx_find_class_destructor(SdsSymbol *class_record);
extern SdsExpression *__cdecl make_int_constant(unsigned int value);
extern SdsExpression *__cdecl cxx_copy_stable_object_expression(unsigned int *object_expression);
extern SdsExpression *__cdecl cxx_build_implicit_object_call(SdsSymbol *method_record, SdsExpression *object_expression, SdsExpression *argument_tree, unsigned int *result_flags_address);
extern int __cdecl check_const_assignments(int tree);
extern int __cdecl effects_of(int effects_expression);
extern SdsExpression *__cdecl cxx_synthesize_destructor(SdsSymbol *descriptor, SdsExpression *object_expression, char destructor_flags, int call_existing_destructor, unsigned int *cleanup_flags);
extern SdsExpression *__cdecl backend_convert_expression_type(SdsExpression *node, SdsTypeHeader *target_type);
extern SdsExpression *__cdecl make_conditional(unsigned char *condition, SdsExpression *first_value, SdsExpression *second_value);
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsSymbol *symbol, SdsNameListBlock **head);
void cxx_emit_local_static_dtors(void);

void cxx_emit_local_static_dtors(void)
{
    SdsNameListBlock *block = reverse_symbol_list_blocks(cxx_local_static_dtors);
    for (; block; block = block->next) {
        /* The queue stores an object and its initialization guard together. */
        for (int i = 0; i < block->count; i += 2) {
            SdsSymbol *object = block->records[i];
            SdsSymbol *guard = block->records[i + 1];
            SdsTypeHeader object_type;
            copy_words8((unsigned int *)&object_type, (const unsigned int *)&object->type_header);
            if (ccm_qualifier_test(&object_type, 0xc0, 3))
                clear_qualifiers(&object_type, (char)0xc0, 3);
            int object_value = make_symbol_value((int)object, (int)&object_type, 0);
            SdsExpression *object_address = make_address_of_function(object_value);
            SdsExpression *cleanup;
            if (base_type_is_array(&object_type)) {
                cleanup = (SdsExpression *)cxx_build_vector_destructor((unsigned int *)object_address, &object_type, 0);
            } else {
                unsigned int cleanup_flags = 0;
                SdsSymbol *owner = (SdsSymbol *)struct_descriptor(&object_type);
                SdsSymbol *destructor = cxx_find_class_destructor(owner);
                if (destructor) {
                    SdsExpression *destructor_flag = make_int_constant(2);
                    SdsExpression *receiver = cxx_copy_stable_object_expression((unsigned int *)object_address);
                    SdsExpression *call = cxx_build_implicit_object_call(destructor, receiver, destructor_flag, &cleanup_flags);
                    cleanup = (SdsExpression *)effects_of(check_const_assignments((int)call));
                } else {
                    SdsExpression *receiver = cxx_copy_stable_object_expression((unsigned int *)object_address);
                    cleanup = cxx_synthesize_destructor(owner, receiver, 0, 0, &cleanup_flags);
                }
                if (cleanup_flags && cleanup) {
                    SdsExpression *skip = backend_convert_expression_type(make_int_constant(0), &void_type_header);
                    cleanup = backend_convert_expression_type(cleanup, &void_type_header);
                    cleanup = make_conditional((unsigned char *)object_address, cleanup, skip);
                }
            }

            SdsExpression *skip = backend_convert_expression_type(make_int_constant(0), &void_type_header);
            cleanup = backend_convert_expression_type(cleanup, &void_type_header);
            int guard_value = make_symbol_value((int)guard, (int)&guard->type_header, 0);
            cleanup = make_conditional((unsigned char *)guard_value, cleanup, skip);
            append_symbol_to_block_list((SdsSymbol *)cleanup, &cxx_static_destructor_list);
        }
    }
}
