/* 0047b9d1 tosssym (BINARY_PREFIX: strings tosssym - ...) */
#include "ccm1q_raw.h"
extern ccm1q_source_symbol_candidate *internal_symbol_head __asm__("DAT_004bcc28");
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeaderCandidate *type_header) __asm__("FUN_004857aa");
extern char __cdecl ccm_template_error(char *Source) __asm__("FUN_0048e300");
extern char str_tosssym_no_barg2[] __asm__("s_tosssym_-_no_barg2_004ae4a0");
extern int __cdecl report_warning_with_text(char *Format, int) __asm__("FUN_0048f820");
extern char ccm1q_ref_004ae4b4 __asm__("DAT_004ae4b4");
extern int __cdecl descriptor_count_applies(unsigned int flags_04) __asm__("FUN_004885c1");
extern int __cdecl header_is_function(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00485c39");
extern char *__cdecl format_number(char *Destination, unsigned int, int) __asm__("FUN_0048f510");
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream) __asm__("_fputs");
extern char str_fref[] __asm__("s_.FREF_004ae4d8");
extern FILE *asm_output __asm__("DAT_004a26c0");
extern int __cdecl put_label(char *Buffer) __asm__("FUN_00454b94");
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...) __asm__("FID_conflict:_fwprintf");
extern char ccm1q_ref_004ae4e0[] __asm__("DAT_004ae4e0");
extern char str_tosssym_no_barg[] __asm__("s_tosssym_-_no_barg_004ae4e8");
extern char str_tosssym_bad_barg[] __asm__("s_tosssym_-_bad_barg_004ae4fc");
extern unsigned int __cdecl unmark_parameters(SdsTypeHeaderCandidate *type_header) __asm__("FUN_00435880");
extern char opt_32 __asm__("DAT_004be672");
extern char str_tosssym[] __asm__("s_tosssym_004ae510");
extern char opt_34 __asm__("DAT_004be674");
_DWORD *__cdecl tosssym(void) __asm__("FUN_0047b9d1");

_DWORD *__cdecl tosssym(void)
{
    ccm1q_source_symbol_candidate *next;
    for (ccm1q_source_symbol_candidate *symbol = internal_symbol_head; symbol; symbol = next)
    {
        next = symbol->next_00;
        if (symbol->flags_08 & 8)
            continue;

        int symbol_class = symbol->record_class_14;
        SdsTypeHeaderCandidate *type_header = (SdsTypeHeaderCandidate *)&symbol->type_18;
        switch (symbol_class)
        {
            case 1:
                if (symbol->flags_08 & 2)
                {
                    if (header_is_function(type_header))
                    {
                        unsigned int descriptor = ccm_function_descriptor(type_header);
                        if (!descriptor)
                            ccm_template_error(str_tosssym_no_barg2);
                        if (!descriptor_count_applies(*(_DWORD *)(descriptor + 4)))
                            report_warning_with_text(&ccm1q_ref_004ae4b4, (int)symbol->name_30);
                    }
                }
                else
                {
                    if (symbol->flags_08 & 0x200000u)
                    {
                        char number_text[12];
                        format_number(number_text, symbol->payload_04, 1);
                        lib_fputs(str_fref, asm_output);
                        put_label(symbol->name_30);
                        lib_fprintf(asm_output, ccm1q_ref_004ae4e0, number_text);
                    }
                    symbol->flags_08 |= 8;
                }
                break;
            case 8:
            case 16:
                if (symbol->scope_id_10 || (symbol->flags_08 & 1))
                    goto scoped_symbol;
                if (opt_32 && header_is_function(type_header))
                {
                    unsigned int descriptor = ccm_function_descriptor(type_header);
                    if (!descriptor)
                        ccm_template_error(str_tosssym_no_barg);
                    if (!descriptor_count_applies(*(_DWORD *)(descriptor + 4)))
                        ccm_template_error(str_tosssym_bad_barg);
                    if (*(_BYTE *)(descriptor + 4) & 2)
                        unmark_parameters(type_header);
                }
                break;
            case 114:
            case 116:
            case 118:
            case 120:
                if (!opt_32)
                    symbol->flags_08 |= 8;
                break;
            default:
            scoped_symbol:
                if (opt_32 || symbol_class == 112 || (!symbol->scope_id_10 && (symbol->flags_08 & 1)))
                {
                    if (opt_34 && symbol_class >= 32 && symbol_class <= 79)
                    {
                        symbol->flags_08 |= 8;
                        if (symbol_class == 56 || symbol_class >= 64)
                        {
                            if (!next)
                                ccm_template_error(str_tosssym);
                            next->flags_08 |= 8;
                            next = next->next_00;
                        }
                    }
                }
                else
                    symbol->flags_08 |= 8;
                break;
        }
    }
    return nullptr;
}
