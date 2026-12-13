/* Terminate the token and attach its final continuation cell. */
#include "compiler_abi.h"
#include "scanner_text.h"

extern size_t __cdecl lib_strlen(const char *text);
extern char token_spill_buffer[252];
extern unsigned int *__cdecl allocate_sized_block(int size, unsigned int *slot);
extern SdsTokenTextFragment *last_token_text_cell;
extern char *__cdecl lib_strcpy(char *destination, const char *source);
extern int using_token_spill_buffer;
char *__cdecl finish_token_text(short code);

char *__cdecl finish_token_text(short code)
{
    current_token->code = (unsigned short)code;
    char *end = token_text_cursor;
    *end = '\0';
    if (!using_token_spill_buffer)
        return end;

    size_t tail_length = lib_strlen(token_spill_buffer);
    unsigned int fragment_address;
    /* The native pool request uses seven extra bytes for the final cell. */
    allocate_sized_block(tail_length + 7, &fragment_address);
    SdsTokenTextFragment *fragment = (SdsTokenTextFragment *)fragment_address;
    if (last_token_text_cell)
        last_token_text_cell->next = fragment;
    else
        current_token->suffix = fragment;
    last_token_text_cell = fragment;
    fragment->next = 0;
    return lib_strcpy(fragment->text, token_spill_buffer);
}
