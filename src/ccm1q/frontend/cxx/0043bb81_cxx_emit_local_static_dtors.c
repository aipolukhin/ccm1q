/* 0043bb81 cxx_emit_local_static_dtors (READ: IDA. Walk pending local static objects in original order and queue a destructor expression conditional on each initialization guard. Whole-image caller discards EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNameListBlock *cxx_static_destructor_list __asm__("DAT_004bc464");
extern SdsNameListBlock *cxx_local_static_dtors __asm__("DAT_004bd6dc");
extern SdsTypeHeaderCandidate ccm1q_ref_004b4b40 __asm__("DAT_004b4b40");
extern SdsNameListBlock *__cdecl reverse_symbol_list_blocks(SdsNameListBlock *head) __asm__("FUN_0043208d");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
extern int __cdecl ccm_qualifier_test(SdsTypeHeaderCandidate *type_header, unsigned int qualifier_mask, unsigned int derived_kind_mask) __asm__("FUN_00485dc3");
extern SdsTypeHeaderCandidate *__cdecl clear_qualifiers(SdsTypeHeaderCandidate *type_header, char qualifier_mask, int derived_kind_mask) __asm__("FUN_0042fe77");
extern int __cdecl make_symbol_value(int symbol, int reference_type, int reference_offset) __asm__("FUN_0043e365");
extern SdsNodeCandidate *__cdecl make_address_of_function(int value) __asm__("FUN_0048b150");
extern int __cdecl type_base_code_is_768(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485d3e");
extern int __cdecl cxx_build_vector_destructor(_DWORD *object_expression, SdsTypeHeaderCandidate *type_header, int destructor_flags) __asm__("FUN_0043c9cb");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00486495");
extern SdsNominalRecordCandidate *__cdecl cxx_find_class_destructor(SdsNominalRecordCandidate *class_record) __asm__("FUN_0043ce36");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int value) __asm__("FUN_0045535c");
extern SdsNodeCandidate *__cdecl cxx_copy_stable_object_expression(_DWORD *object_expression) __asm__("FUN_0042c2b1");
extern SdsNodeCandidate *__cdecl cxx_build_implicit_object_call(SdsNominalRecordCandidate *method_record, SdsNodeCandidate *object_expression, SdsNodeCandidate *argument_tree, _DWORD *result_flags_address) __asm__("FUN_00414c88");
extern int __cdecl check_const_assignments(int tree) __asm__("FUN_00406bf0");
extern int __cdecl effects_of(int effects_expression) __asm__("FUN_0040b97b");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *descriptor, SdsNodeCandidate *object_expression, char destructor_flags, BOOL call_existing_destructor, _DWORD *cleanup_flags) __asm__("FUN_0043c438");
extern SdsNodeCandidate *__cdecl backend_convert_expression_type(SdsNodeCandidate *node, SdsTypeHeaderCandidate *target_type) __asm__("FUN_00489c3c");
extern SdsNodeCandidate *__cdecl make_conditional(_BYTE *condition, SdsNodeCandidate *first_value, SdsNodeCandidate *second_value) __asm__("FUN_004101bc");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
void cxx_emit_local_static_dtors(void) __asm__("FUN_0043bb81");

void cxx_emit_local_static_dtors(void)
{
    SdsNameListBlock *block = reverse_symbol_list_blocks(cxx_local_static_dtors);
    for (; block; block = block->next) {
        /* The queue stores an object and its initialization guard together. */
        for (int i = 0; i < block->count; i += 2) {
            SdsNominalRecordCandidate *object = block->records[i];
            SdsNominalRecordCandidate *guard = block->records[i + 1];
            SdsTypeHeaderCandidate object_type;
            copy_words8((unsigned int *)&object_type, (const unsigned int *)&object->type_header_18);
            if (ccm_qualifier_test(&object_type, 0xc0, 3))
                clear_qualifiers(&object_type, (char)0xc0, 3);
            int object_value = make_symbol_value((int)object, (int)&object_type, 0);
            SdsNodeCandidate *object_address = make_address_of_function(object_value);
            SdsNodeCandidate *cleanup;
            if (type_base_code_is_768(&object_type)) {
                cleanup = (SdsNodeCandidate *)cxx_build_vector_destructor((_DWORD *)object_address, &object_type, 0);
            } else {
                _DWORD cleanup_flags = 0;
                SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)struct_descriptor(&object_type);
                SdsNominalRecordCandidate *destructor = cxx_find_class_destructor(owner);
                if (destructor) {
                    SdsNodeCandidate *destructor_flag = make_int_constant(2);
                    SdsNodeCandidate *receiver = cxx_copy_stable_object_expression((_DWORD *)object_address);
                    SdsNodeCandidate *call = cxx_build_implicit_object_call(destructor, receiver, destructor_flag, &cleanup_flags);
                    cleanup = (SdsNodeCandidate *)effects_of(check_const_assignments((int)call));
                } else {
                    SdsNodeCandidate *receiver = cxx_copy_stable_object_expression((_DWORD *)object_address);
                    cleanup = cxx_synthesize_destructor(owner, receiver, 0, 0, &cleanup_flags);
                }
                if (cleanup_flags && cleanup) {
                    SdsNodeCandidate *skip = backend_convert_expression_type(make_int_constant(0), &ccm1q_ref_004b4b40);
                    cleanup = backend_convert_expression_type(cleanup, &ccm1q_ref_004b4b40);
                    cleanup = make_conditional((_BYTE *)object_address, cleanup, skip);
                }
            }

            SdsNodeCandidate *skip = backend_convert_expression_type(make_int_constant(0), &ccm1q_ref_004b4b40);
            cleanup = backend_convert_expression_type(cleanup, &ccm1q_ref_004b4b40);
            int guard_value = make_symbol_value((int)guard, (int)&guard->type_header_18, 0);
            cleanup = make_conditional((_BYTE *)guard_value, cleanup, skip);
            append_symbol_to_block_list((SdsNominalRecordCandidate *)cleanup, &cxx_static_destructor_list);
        }
    }
}
