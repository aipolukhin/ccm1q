/* 0043ac1b. Synthesize a destructor call for a resolved destructor name
 * without a matching member. Then consume the empty argument list. */
#include "ccm1q_raw.h"
extern void __cdecl ccm_header_base_step(SdsTypeHeaderCandidate *, SdsTypeHeaderCandidate *) __asm__("FUN_00486a80");
extern SdsTypeDescriptorCandidate *__cdecl struct_descriptor(SdsTypeHeaderCandidate *) __asm__("FUN_00486495");
extern SdsNodeCandidate *__cdecl cxx_synthesize_destructor(SdsNominalRecordCandidate *, SdsNodeCandidate *, char, BOOL, _DWORD *) __asm__("FUN_0043c438");
extern SdsNodeCandidate *__cdecl make_int_constant(unsigned int) __asm__("FUN_0045535c");
extern int __cdecl expect_token(int) __asm__("FUN_0045519a");
SdsNodeCandidate *__cdecl cxx_member_fallback(SdsNodeCandidate *object) __asm__("FUN_0043ac1b");

SdsNodeCandidate *__cdecl cxx_member_fallback(SdsNodeCandidate *object)
{
    SdsTypeHeaderCandidate object_type;
    ccm_header_base_step(&object->type_header, &object_type);
    SdsNominalRecordCandidate *class_record = (SdsNominalRecordCandidate *)struct_descriptor(&object_type);
    SdsNodeCandidate *destructor = cxx_synthesize_destructor(class_record, object, 2, 0, 0);
    if (!destructor)
        destructor = make_int_constant(0);
    expect_token(13);
    expect_token(14);
    return destructor;
}
