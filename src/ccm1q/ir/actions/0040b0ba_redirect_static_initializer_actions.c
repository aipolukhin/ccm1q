/* 0040b0ba redirect_static_initializer_actions (READ: IDA. Checks the target frame configuration and redirects initializer actions to the data space. The native EAX value is discarded by all eventual callers.) */
#include "ccm1q_raw.h"
extern int statement_kinds_seen __asm__("DAT_004be7e0");
extern char __cdecl ccm_raw_template_message(char *Source) __asm__("FUN_0048e2a0");
extern char str_invalid_static_initializer_004a1998[] __asm__("s_invalid_static_initializer_004a1998");
extern char opt_1b __asm__("DAT_004be65b");
extern char opt_66 __asm__("DAT_004be6a6");
extern char second_frame_used __asm__("DAT_004a2798");
extern char third_frame_used __asm__("DAT_004a2794");
extern int second_frame_register __asm__("DAT_004bc7fc");
extern int third_frame_register __asm__("DAT_004bc76c");
extern SdsCompilerActionCandidate *__cdecl find_last_block_action_of_kind(int action_kind) __asm__("FUN_0040aa91");
extern int __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_bb_chgreg_type[] __asm__("s_bb_chgreg_-_type_004a19b4");
extern int initializer_space_kind __asm__("DAT_004bd638");
extern char str_bb_chgreg[] __asm__("s_bb_chgreg_004a19c8");
extern int home_frames_off __asm__("DAT_004be754");

void __cdecl redirect_static_initializer_actions(int action_kind) __asm__("FUN_0040b0ba");

void __cdecl redirect_static_initializer_actions(int action_kind)
{
    if (home_frames_off)
        return;

    statement_kinds_seen |= 0x200u;
    if ((opt_1b != 0) != (opt_66 != 0)
        || (second_frame_used != 0) != (third_frame_used != 0)
        || (second_frame_used && third_frame_used && second_frame_register != third_frame_register)) {
        ccm_raw_template_message(str_invalid_static_initializer_004a1998);
        return;
    }
    if (!action_kind)
        return;

    SdsCompilerActionCandidate *action = find_last_block_action_of_kind(action_kind);
    if (!action) {
        ccm_template_error(str_bb_chgreg);
        return;
    }
    if (action_kind == 16 || action_kind == 17) {
        action->polymorphic_payload_18 = 2;
        for (; action; action = action->next) {
            if (action->kind_15 >= 12 && action->kind_15 <= 15)
                action->polymorphic_payload_18 = 2;
        }
    } else {
        ccm_template_error(str_bb_chgreg_type);
    }
    initializer_space_kind = 2;
}
