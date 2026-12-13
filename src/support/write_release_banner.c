/* Write the default notices, optional notices in their original
 * order, and the release line before calling the extension hook. */
#include "compiler_abi.h"
extern const char *write_paged_message_list(const char *const *, const char *, const char *);
extern int write_pager_format(const char *, const char *, const char *);
extern int write_single_pager_format(const char *, const char *);
extern const char *const release_notices[];
extern const char *release_notice_first;
extern const char *release_notice_second;
extern const char *release_notice_third;
extern const char *release_notice_fourth;
extern const char *release_version;
extern const char *release_date;
extern const char release_with_date[];
extern const char release_without_date[];
extern int (*release_banner_hook)(void);
int write_release_banner(void);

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
