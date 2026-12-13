/* An explicit member qualifier is accepted when the indexed lookup word identifies the class currently being defined. */
#include "compiler_abi.h"
#include "cxx_parse_state.h"
extern SdsSymbol *cxx_current_class;
extern SdsClassLookupState name_lookup_cache;
int cxx_qualifier_allowed(void);

int cxx_qualifier_allowed(void)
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
