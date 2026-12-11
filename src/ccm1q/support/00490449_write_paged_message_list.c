/* 00490449. Account for each message's format before printing it. Both
 * substitution arguments start over at the next array element. */
#include "ccm1q_raw.h"
extern int account_stdout_page(const char *, int) __asm__("FUN_004900c0");
extern int write_pager_format(const char *, const char *, const char *) __asm__("FUN_004903b9");
const char *write_paged_message_list(const char *const *messages, const char *first,
                                    const char *following) __asm__("FUN_00490449");

const char *write_paged_message_list(const char *const *messages, const char *first, const char *following)
{
    for (; *messages; ++messages) {
        account_stdout_page(*messages, 0);
        write_pager_format(*messages, first, following);
    }
    return *messages;
}
