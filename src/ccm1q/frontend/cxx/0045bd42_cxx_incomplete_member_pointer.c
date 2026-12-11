/* 0045bd42 cxx_incomplete_member_pointer (READ: IDA. Select the representation of a member pointer whose owner is incomplete and diagnose an incompatible -Tmptr option. The sole call in parse_declarator discards EAX.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsClassLookupState cxx_class_depth __asm__("DAT_004bcc30");
extern char opt_76 __asm__("DAT_004be6b6");
extern char cxx_incomplete_member_hint_pending __asm__("DAT_004a81e8");
extern char str_specified_tmptr_single_but_tmp[] __asm__("s_specified_-Tmptr=single_but_-Tmp_004a829c");
extern char str_specified_tmptr_single_but_tmp_004a82d8[] __asm__("s_specified_-Tmptr=single_but_-Tmp_004a82d8");
extern char str_specified_tmptr_multiple_but_t[] __asm__("s_specified_-Tmptr=multiple_but_-T_004a8314");
extern char str_pointer_to_member_of_incomplete_c[] __asm__("s_Pointer_to_member_of_incomplete_c_004a8354");
extern char str_try_using_tmptr_single_or_tmpt[] __asm__("s_Try_using_-Tmptr=single_or_-Tmpt_004a8398");
extern BOOL nominal_record_unflagged(void) __asm__("FUN_0042a0a9");
extern int __cdecl cxx_has_virtual_base(SdsNominalRecordCandidate *class_or_base) __asm__("FUN_0042fd14");
extern SdsNominalRecordCandidate *__cdecl next_base_class_record(SdsNominalRecordCandidate *record) __asm__("FUN_00430057");
extern char __cdecl report_error_with_text(char *format, int reported_text) __asm__("FUN_0048e270");
extern int __cdecl ccm_pragma_warning(char *message) __asm__("FUN_00490030");
void __cdecl cxx_incomplete_member_pointer(SdsNominalRecordCandidate *owner) __asm__("FUN_0045bd42");

void __cdecl cxx_incomplete_member_pointer(SdsNominalRecordCandidate *owner)
{
    int definition_open = 0;
    if (nominal_record_unflagged()) {
        for (int scope = 0; scope < cxx_class_depth.depth; ++scope) {
            if (cxx_class_depth.scopes[scope] == owner) {
                definition_open = 1;
                break;
            }
        }
    }

    if (!definition_open) {
        /* Without a definition in scope the option alone fixes the representation. */
        if (opt_76 == 1) {
            report_error_with_text(str_pointer_to_member_of_incomplete_c, (int)owner->name_prefix_30);
            if (cxx_incomplete_member_hint_pending) {
                ccm_pragma_warning(str_try_using_tmptr_single_or_tmpt);
                cxx_incomplete_member_hint_pending = 0;
            }
            owner->flags_08 |= 0x4000000;
        } else if (opt_76 == 3) {
            owner->flags_08 |= 0x2000000;
        } else if (opt_76 != 2) {
            owner->flags_08 |= 0x4000000;
        }
        return;
    }

    if (cxx_has_virtual_base(owner))
        owner->flags_08 |= 0x4000000;
    else if (next_base_class_record(owner))
        owner->flags_08 |= 0x2000000;

    switch (opt_76) {
    case 2:
        if (owner->flags_08 & 0x4000000)
            report_error_with_text(str_specified_tmptr_single_but_tmp, (int)owner->name_prefix_30);
        else if (owner->flags_08 & 0x2000000)
            report_error_with_text(str_specified_tmptr_single_but_tmp_004a82d8, (int)owner->name_prefix_30);
        break;
    case 3:
        if (owner->flags_08 & 0x4000000)
            report_error_with_text(str_specified_tmptr_multiple_but_t, (int)owner->name_prefix_30);
        else
            owner->flags_08 |= 0x2000000;
        break;
    case 4:
        owner->flags_08 &= ~0x2000000u;
        owner->flags_08 |= 0x4000000;
        break;
    }
}
