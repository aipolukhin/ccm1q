/* Account for each message's format before printing it. Both
 * substitution arguments start over at the next array element. */
#include "compiler_abi.h"
extern int account_stdout_page(const char *, int);
extern int write_pager_format(const char *, const char *, const char *);
const char *write_paged_message_list(const char *const *messages, const char *first,
                                    const char *following);

const char *write_paged_message_list(const char *const *messages, const char *first, const char *following)
{
    for (; *messages; ++messages) {
        account_stdout_page(*messages, 0);
        write_pager_format(*messages, first, following);
    }
    return *messages;
}
