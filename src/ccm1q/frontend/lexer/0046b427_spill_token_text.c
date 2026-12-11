/* 0046b427. Finish a full text block and start the next one with the new byte. */
#include "ccm1q_raw.h"
#include "cxx_parse_state.h"

extern char *token_text_end __asm__("DAT_004bd12c");
extern _DWORD *__cdecl allocate_sized_block(int size, _DWORD *slot) __asm__("FUN_0041b262");
extern SdsTokenTextFragment *last_token_text_cell __asm__("DAT_004bd138");
extern SdsScannedTokenText *current_token __asm__("DAT_004bd134");
extern char *__cdecl lib_strcpy(char *destination, const char *source) __asm__("FUN_00496ee0");
extern char token_spill_buffer[252] __asm__("DAT_004bd144");
extern int using_token_spill_buffer __asm__("DAT_004bd240");
extern int token_text_room __asm__("DAT_004bd130");
char __cdecl spill_token_text(char byte) __asm__("FUN_0046b427");

char __cdecl spill_token_text(char byte)
{
    *token_text_end = '\0';
    if (using_token_spill_buffer)
    {
        _DWORD fragment_address;
        allocate_sized_block(256, &fragment_address);
        SdsTokenTextFragment *fragment = (SdsTokenTextFragment *)fragment_address;
        if (last_token_text_cell)
            last_token_text_cell->next = fragment;
        else
            current_token->suffix = fragment;
        last_token_text_cell = fragment;
        fragment->next = nullptr;
        lib_strcpy(fragment->text, token_spill_buffer);
    }
    /* The first spill terminates the inline text and opens the spill buffer. */
    using_token_spill_buffer = 1;
    token_spill_buffer[0] = byte;
    token_text_end = token_spill_buffer + 1;
    token_text_room = 249;
    return byte;
}
