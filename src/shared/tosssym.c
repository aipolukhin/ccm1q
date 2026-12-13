#include "compiler_abi.h"
#include "options_file.h"
extern ccm1q_symbol_view *internal_symbol_head;
extern unsigned int __cdecl ccm_function_descriptor(SdsTypeHeader *type_header);
extern char __cdecl ccm_template_error(char *Source);
extern char str_tosssym_no_barg2[];
extern int __cdecl report_warning_with_text(char *Format, int);
extern char unknown_function_argument_size_warning;
extern int __cdecl descriptor_count_applies(unsigned int flags_and_parameter_count);
extern int __cdecl header_is_function(SdsTypeHeader *type_header);
extern char *__cdecl format_number(char *Destination, unsigned int, int);
extern int __cdecl lib_fputs(const char *Buffer, FILE *Stream);
extern char str_fref[];
extern FILE *asm_output;
extern int __cdecl put_label(char *Buffer);
extern int lib_fprintf(FILE *const Stream, const char *const Format, ...);
extern char ccm1q_ref_text_s_10[];
extern char str_tosssym_no_barg[];
extern char str_tosssym_bad_barg[];
extern unsigned int __cdecl unmark_parameters(SdsTypeHeader *type_header);
extern char str_tosssym[];
unsigned int *__cdecl tosssym(void);

unsigned int *__cdecl tosssym(void)
{
    ccm1q_symbol_view *next;
    for (ccm1q_symbol_view *symbol = internal_symbol_head; symbol; symbol = next)
    {
        next = symbol->next;
        if (symbol->flags & 8)
            continue;

        int symbol_class = symbol->record_class;
        SdsTypeHeader *type_header = (SdsTypeHeader *)&symbol->type_header;
        switch (symbol_class)
        {
            case 1:
                if (symbol->flags & 2)
                {
                    if (header_is_function(type_header))
                    {
                        unsigned int descriptor = ccm_function_descriptor(type_header);
                        if (!descriptor)
                            ccm_template_error(str_tosssym_no_barg2);
                        if (!descriptor_count_applies(*(unsigned int *)(descriptor + 4)))
                            report_warning_with_text(&unknown_function_argument_size_warning, (int)symbol->name);
                    }
                }
                else
                {
                    if (symbol->flags & 0x200000u)
                    {
                        char number_text[12];
                        format_number(number_text, symbol->payload, 1);
                        lib_fputs(str_fref, asm_output);
                        put_label(symbol->name);
                        lib_fprintf(asm_output, ccm1q_ref_text_s_10, number_text);
                    }
                    symbol->flags |= 8;
                }
                break;
            case 8:
            case 16:
                if (symbol->scope_id || (symbol->flags & 1))
                    goto scoped_symbol;
                if (compiler_options.emit_debug_info && header_is_function(type_header))
                {
                    unsigned int descriptor = ccm_function_descriptor(type_header);
                    if (!descriptor)
                        ccm_template_error(str_tosssym_no_barg);
                    if (!descriptor_count_applies(*(unsigned int *)(descriptor + 4)))
                        ccm_template_error(str_tosssym_bad_barg);
                    if (*(unsigned char *)(descriptor + 4) & 2)
                        unmark_parameters(type_header);
                }
                break;
            case 114:
            case 116:
            case 118:
            case 120:
                if (!compiler_options.emit_debug_info)
                    symbol->flags |= 8;
                break;
            default:
            scoped_symbol:
                if (compiler_options.emit_debug_info || symbol_class == 112 || (!symbol->scope_id && (symbol->flags & 1)))
                {
                    if (compiler_options.limit_debug_info && symbol_class >= 32 && symbol_class <= 79)
                    {
                        symbol->flags |= 8;
                        if (symbol_class == 56 || symbol_class >= 64)
                        {
                            if (!next)
                                ccm_template_error(str_tosssym);
                            next->flags |= 8;
                            next = next->next;
                        }
                    }
                }
                else
                    symbol->flags |= 8;
                break;
        }
    }
    return 0;
}
