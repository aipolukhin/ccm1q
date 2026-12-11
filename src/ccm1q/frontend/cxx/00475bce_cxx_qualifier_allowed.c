/* 00475bce cxx_qualifier_allowed (READ: IDA. An explicit member qualifier is accepted when the indexed lookup word identifies the class currently being defined.) */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"
extern SdsNominalRecordCandidate *cxx_current_class __asm__("DAT_004bcc74");
extern SdsClassLookupState name_lookup_cache __asm__("DAT_004bdbc0");
BOOL cxx_qualifier_allowed(void) __asm__("FUN_00475bce");

BOOL cxx_qualifier_allowed(void)
{
    const int depth = name_lookup_cache.depth;
    if (!cxx_current_class || depth == -1)
        return 0;
    /* The original indexes 32-bit words from the start of the depth header. */
    if (!depth) {
        const unsigned int header_word = (unsigned int)name_lookup_cache.reserved << 16;
        return header_word == (unsigned int)cxx_current_class;
    }
    return name_lookup_cache.scopes[depth - 1] == cxx_current_class;
}
