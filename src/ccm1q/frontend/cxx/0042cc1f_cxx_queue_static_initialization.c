/* 0042cc1f cxx_queue_static_initialization (READ: IDA. Builds the initializer assignment, appends temporary cleanup and queues the expression on the original initialization list. The native EAX value is discarded.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern unsigned int initializer_offset __asm__("DAT_004bd62c");
extern SdsNodeCandidate *__cdecl make_symbol_value(SdsDerivationEntryCandidate *, SdsTypeHeaderCandidate *, int) __asm__("FUN_0043e365");
extern SdsNominalRecordCandidate *initializer_symbol __asm__("DAT_004bd630");
extern SdsNodeCandidate *__cdecl make_address_of_function(int) __asm__("FUN_0048b150");
extern ccm1q_node_candidate *__cdecl cxx_make_offset_argument_pair(SdsNodeCandidate *first, unsigned int byte_offset, SdsTypeHeaderCandidate *offset_type) __asm__("FUN_0042c265");
extern SdsNodeCandidate *__cdecl make_indirection(SdsNodeCandidate *) __asm__("FUN_0048b806");
extern SdsNodeCandidate *__cdecl make_assignment(int, SdsNodeCandidate *, SdsNodeCandidate *node) __asm__("FUN_0040f033");
extern SdsNodeCandidate *__cdecl cxx_destroy_temporaries(SdsNodeCandidate **expression_slot, int preserve_value) __asm__("FUN_0043c070");
extern int cxx_temporaries_pending __asm__("DAT_004bd6ec");
extern int initializer_has_code __asm__("DAT_004bd634");
extern SdsNameListBlock *__cdecl append_symbol_to_block_list(SdsNominalRecordCandidate *symbol, SdsNameListBlock **head) __asm__("FUN_00431f0b");
extern SdsNameListBlock *initializer_pending_count __asm__("DAT_004bd624");
extern void __cdecl redirect_static_initializer_actions(int action_kind) __asm__("FUN_0040b0ba");
extern int initializer_space_kind __asm__("DAT_004bd638");
extern SdsNameListBlock *cxx_static_constructor_list __asm__("DAT_004bc468");
extern int initializer_not_file_scope __asm__("DAT_004bd628");

void __cdecl cxx_queue_static_initialization(SdsTypeHeaderCandidate *initializer_type, SdsNodeCandidate *initializer_value) __asm__("FUN_0042cc1f");

void __cdecl cxx_queue_static_initialization(
    SdsTypeHeaderCandidate *initializer_type, SdsNodeCandidate *initializer_value)
{
    SdsDerivationEntryCandidate *symbol = (SdsDerivationEntryCandidate *)initializer_symbol;
    SdsNodeCandidate *destination;
    if (initializer_offset) {
        unsigned int byte_offset = initializer_offset;
        SdsNodeCandidate *base = make_symbol_value(symbol, initializer_type, 0);
        SdsNodeCandidate *base_address = make_address_of_function((int)base);
        SdsNodeCandidate *member_address = (SdsNodeCandidate *)
            cxx_make_offset_argument_pair(base_address, byte_offset, initializer_type);
        destination = make_indirection(member_address);
    } else {
        destination = make_symbol_value(symbol, initializer_type, 0);
    }
    SdsNodeCandidate *assignment = make_assignment(51, destination, initializer_value);
    if (cxx_temporaries_pending)
        cxx_destroy_temporaries(&assignment, 0);

    /* The two initialization lists use different action kinds. */
    if (initializer_not_file_scope) {
        initializer_has_code = 1;
        append_symbol_to_block_list((SdsNominalRecordCandidate *)assignment, &initializer_pending_count);
        if (initializer_space_kind == 4)
            redirect_static_initializer_actions(16);
    } else {
        if (initializer_space_kind == 4)
            redirect_static_initializer_actions(17);
        append_symbol_to_block_list((SdsNominalRecordCandidate *)assignment, &cxx_static_constructor_list);
    }
}
