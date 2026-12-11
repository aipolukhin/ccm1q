/* 0046b4e3. Terminate the token and attach its final continuation cell. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern SdsScannedTokenText *current_token __asm__("DAT_004bd134");
extern char *token_text_end __asm__("DAT_004bd12c");
extern size_t __cdecl lib_strlen(const char *text) __asm__("_strlen");
extern char token_spill_buffer[252] __asm__("DAT_004bd144");
extern _DWORD *__cdecl allocate_sized_block(int size, _DWORD *slot) __asm__("FUN_0041b262");
extern SdsTokenTextFragment *last_token_text_cell __asm__("DAT_004bd138");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern int using_token_spill_buffer __asm__("DAT_004bd240");
char *__cdecl finish_token_text(__int16 code) __asm__("FUN_0046b4e3");

char *__cdecl finish_token_text(__int16 code)
{
    current_token->code = (unsigned short)code;
    char *end = token_text_end;
    *end = '\0';
    if (!using_token_spill_buffer)
        return end;

    size_t tail_length = lib_strlen(token_spill_buffer);
    _DWORD fragment_address;
    /* The native pool request uses seven extra bytes for the final cell. */
    allocate_sized_block(tail_length + 7, &fragment_address);
    SdsTokenTextFragment *fragment = (SdsTokenTextFragment *)fragment_address;
    if (last_token_text_cell)
        last_token_text_cell->next = fragment;
    else
        current_token->suffix = fragment;
    last_token_text_cell = fragment;
    fragment->next = nullptr;
    return lib_strcpy(fragment->text, token_spill_buffer);
}
