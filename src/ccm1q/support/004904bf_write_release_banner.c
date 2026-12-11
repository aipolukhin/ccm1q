/* 004904bf. Write the default notices, optional notices in their original
 * order, and the release line before calling the extension hook. */
#include "ccm1q_raw.h"
extern const char *write_paged_message_list(const char *const *, const char *, const char *) __asm__("FUN_00490449");
extern int write_pager_format(const char *, const char *, const char *) __asm__("FUN_004903b9");
extern int write_single_pager_format(const char *, const char *) __asm__("FUN_0049042c");
extern const char *const release_notices[] __asm__("PTR_s_This_tool_is_the_property_of_Sof_004b5690");
extern const char *release_notice_first __asm__("DAT_004beca8");
extern const char *release_notice_second __asm__("DAT_004beca4");
extern const char *release_notice_third __asm__("DAT_004becb0");
extern const char *release_notice_fourth __asm__("DAT_004becac");
extern const char *release_version __asm__("PTR_DAT_004b55d8");
extern const char *release_date __asm__("PTR_s_14-Oct-1998_004b55dc");
extern const char release_with_date[] __asm__("s_[_Release_%s_(%s)_]_004b5824");
extern const char release_without_date[] __asm__("s_[_Release_%s_]_004b583c");
extern int (*release_banner_hook)(void) __asm__("DAT_004beca0");
int write_release_banner(void) __asm__("FUN_004904bf");

int write_release_banner(void)
{
    write_paged_message_list(release_notices, 0, 0);
    /* Reload each optional pointer after the previous output callbacks. */
    if (release_notice_first) {
        const char *message[] = { release_notice_first, 0 };
        write_paged_message_list(message, 0, 0);
    }
    if (release_notice_second) {
        const char *message[] = { release_notice_second, 0 };
        write_paged_message_list(message, 0, 0);
    }
    if (release_notice_third) {
        const char *message[] = { release_notice_third, 0 };
        write_paged_message_list(message, 0, 0);
    }
    if (release_notice_fourth) {
        const char *message[] = { release_notice_fourth, 0 };
        write_paged_message_list(message, 0, 0);
    }

    int result = release_date ? write_pager_format(release_with_date, release_version, release_date)
                              : write_single_pager_format(release_without_date, release_version);
    if (release_banner_hook)
        return release_banner_hook();
    return result;
}
