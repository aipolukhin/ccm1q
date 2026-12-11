/* 0045c0de cxx_static_member_value (READ: IDA. Create the opcode-12 member address and its opcode-19 lvalue from the active lookup owner.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
extern SdsNodeCandidate **__cdecl node_allocate(SdsNodeCandidate **output) __asm__("FUN_0042977c");
extern int __cdecl cxx_bind_member_function(SdsTypeHeaderCandidate *source_type, SdsTypeHeaderCandidate *target_type, SdsNominalRecordCandidate *owner) __asm__("FUN_0045bf99");
extern unsigned int __cdecl copy_words8(unsigned int *destination, const unsigned int *source) __asm__("FUN_004291da");
SdsNodeCandidate *__cdecl cxx_static_member_value(SdsNominalRecordCandidate *member) __asm__("FUN_0045c0de");

SdsNodeCandidate *__cdecl cxx_static_member_value(SdsNominalRecordCandidate *member)
{
    SdsNodeCandidate *address;
    SdsNodeCandidate *slot = *node_allocate(&address);
    slot->opcode = 12;
    /* The lookup index addresses 32-bit words from the depth header. */
    const unsigned int *scope_words = (const unsigned int *)&name_lookup_cache;
    SdsNominalRecordCandidate *owner = (SdsNominalRecordCandidate *)scope_words[name_lookup_cache.depth];
    cxx_bind_member_function(&member->type_header_18, &slot->type_header, owner);
    slot->value_or_left_1c = (unsigned int)member;
    slot->value_hi_or_right_20 = 0;

    SdsNodeCandidate *value;
    slot = *node_allocate(&value);
    slot->opcode = 19;
    copy_words8((unsigned int *)&slot->type_header, (const unsigned int *)&member->type_header_18);
    slot->value_or_left_1c = (unsigned int)address;
    return value;
}
