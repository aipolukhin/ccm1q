/* 0047fe97 cxx_find_deferred_member_definition (READ: IDA. Extract the member name from the qualified definition spelling and match its type in the class member list.) */
#include "ccm1q_raw.h"
extern char cxx_deferred_destructor_name[] __asm__("DAT_004ae988");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern int __cdecl lib_strcmp(const char *left, const char *right) __asm__("_strcmp");
extern size_t __cdecl lib_strlen(const char *text) __asm__("_strlen");
extern SdsNominalRecordCandidate **__cdecl next_member_record(SdsNominalRecordCandidate **cursor, SdsNominalRecordCandidate **start) __asm__("FUN_00486f3a");
extern int __cdecl types_assignable(_DWORD *target_header, _DWORD *source_header, int mode) __asm__("FUN_004871ea");
SdsNominalRecordCandidate *__cdecl cxx_find_deferred_member_definition(SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate *function_record) __asm__("FUN_0047fe97");

SdsNominalRecordCandidate *__cdecl cxx_find_deferred_member_definition(SdsNominalRecordCandidate *owner, SdsNominalRecordCandidate *function_record)
{
    char spelling[256];
    lib_strcpy(spelling, function_record->name_prefix_30);
    int separator = (int)lib_strlen(spelling) - 1;
    while (separator > 0 && (spelling[separator] != ':' || spelling[separator - 1] != ':'))
        --separator;
    if (!separator)
        return nullptr;

    const char *member_name = spelling + separator + 1;
    if (!lib_strcmp(member_name, owner->name_prefix_30))
        member_name = "";
    else if (*member_name == '~')
        member_name = cxx_deferred_destructor_name;

    SdsNominalRecordCandidate *member = owner;
    for (;;) {
        next_member_record(&member, &member);
        if (!member || member->record_class_14 != 'b')
            return nullptr;
        if (!lib_strcmp(member_name, member->name_prefix_30) &&
            types_assignable((_DWORD *)&member->type_header_18, (_DWORD *)&function_record->type_header_18, 1))
            return member;
    }
}
