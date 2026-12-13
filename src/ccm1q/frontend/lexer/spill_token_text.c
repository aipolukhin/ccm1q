/* Finish a full text block and start the next one with the new byte. */
#include "compiler_abi.h"
#include "scanner_text.h"

extern unsigned int *__cdecl allocate_sized_block(int size, unsigned int *slot);
extern SdsTokenTextFragment *last_token_text_cell;
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern char token_spill_buffer[252];
extern int using_token_spill_buffer;
char __cdecl spill_token_text(char byte);

char __cdecl spill_token_text(char byte)
{
    *token_text_cursor = '\0';
    if (using_token_spill_buffer)
    {
        unsigned int fragment_address;
        allocate_sized_block(256, &fragment_address);
        SdsTokenTextFragment *fragment = (SdsTokenTextFragment *)fragment_address;
        if (last_token_text_cell)
            last_token_text_cell->next = fragment;
        else
            current_token->suffix = fragment;
        last_token_text_cell = fragment;
        fragment->next = 0;
        lib_strcpy(fragment->text, token_spill_buffer);
    }
    /* The first spill terminates the inline text and opens the spill buffer. */
    using_token_spill_buffer = 1;
    token_spill_buffer[0] = byte;
    token_text_cursor = token_spill_buffer + 1;
    token_text_room = 249;
    return byte;
}
