/* Checks the target frame configuration and redirects initializer actions to the data space. */
#include "compiler_abi.h"
#include "driver_diagnostics.h"
#include "options_file.h"
#include "ir_action_codes.h"
#include "ir_data_actions.h"

extern int statement_kinds_seen;
extern char str_invalid_static_initializer_2[];
extern char second_frame_used;
extern char third_frame_used;
extern int second_frame_register;
extern int third_frame_register;
SdsAction *find_last_block_action_of_kind(int action_kind);
extern char str_bb_chgreg_type[];
extern int initializer_space_kind;
extern char str_bb_chgreg[];
extern int home_frames_off;

void redirect_static_initializer_actions(int action_kind)
{
    if (home_frames_off)
        return;

    statement_kinds_seen |= SDS_INLINE_BODY_OTHER_ACTION;
    if ((compiler_options.pc_relative_constants != 0) != (compiler_options.pc_relative_writable_data != 0)
        || (second_frame_used != 0) != (third_frame_used != 0)
        || (second_frame_used && third_frame_used && second_frame_register != third_frame_register)) {
        ccm_raw_template_message(str_invalid_static_initializer_2);
        return;
    }
    if (!action_kind)
        return;

    SdsAction *action = find_last_block_action_of_kind(action_kind);
    if (!action) {
        report_internal_error(str_bb_chgreg);
        return;
    }
    if (action_kind == SDS_ACTION_DATA_LABEL || action_kind == SDS_ACTION_DATA_SPACE) {
        action->payload = SDS_DATA_WRITABLE;
        for (; action; action = action->next) {
            if (action->kind >= SDS_ACTION_DATA_INTEGER && action->kind <= SDS_ACTION_DATA_ADDRESS)
                action->payload = SDS_DATA_WRITABLE;
        }
    } else {
        report_internal_error(str_bb_chgreg_type);
    }
    initializer_space_kind = SDS_DATA_WRITABLE;
}
