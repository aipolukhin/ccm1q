/* 0047238a. Print an action using the payload layout of its action kind. */
#include "ccm1q_raw.h"
extern int lib_fprintf(FILE *, const char *, ...) __asm__("FID_conflict:_fwprintf");
extern int __cdecl print_hex_word(FILE *, int) __asm__("FUN_0048f251");
extern const char *__cdecl print_dump_flag(FILE *, int, const char *, const char *) __asm__("FUN_00472af2");
struct SdsDumpSourceRecord;
extern int __cdecl print_action_source_record(FILE *, const struct SdsDumpSourceRecord *) __asm__("FUN_004729d4");
extern int __cdecl print_record_allocation(FILE *, const char *, void *) __asm__("FUN_00472966");
extern int __cdecl dump_expression_node(int) __asm__("FUN_004712b0");
extern char *__cdecl format_dump_symbol_class(char *, char) __asm__("FUN_00472919");
extern char __cdecl ccm_template_error(const char *) __asm__("FUN_0048e300");
extern const char *section_names[8] __asm__("DAT_004be5e0");
int __cdecl dump_block_action(FILE *, const SdsCompilerActionCandidate *, const SdsCompilerBlockCandidate *) __asm__("FUN_0047238a");

int __cdecl dump_block_action(FILE *stream, const SdsCompilerActionCandidate *action,
                              const SdsCompilerBlockCandidate *block)
{
    lib_fprintf(stream, "\t");
    print_hex_word(stream, (int)action);
    lib_fprintf(stream, ": action type: 0x%02.2x, flags=", (unsigned int)action->kind_15);
    const char *separator = print_dump_flag(stream, action->flags_14 & SDS_ACTION_DEBUG_SYMBOL, "", "AF_DBSYM");
    separator = print_dump_flag(stream, action->flags_14 & SDS_ACTION_FOLD, separator, "AF_FOLD");
    print_dump_flag(stream, action->flags_14 & SDS_ACTION_SPLIT, separator, "AF_SPLIT");
    const struct SdsDumpSourceRecord *source = (const struct SdsDumpSourceRecord *)action->polymorphic_0c;
    const unsigned int payload = action->polymorphic_payload_18;

    switch (action->kind_15) {
    case 1:
    case 0x1c:
        print_action_source_record(stream, source);
        lib_fprintf(stream, ", en: ");
        print_hex_word(stream, (int)payload);
        print_record_allocation(stream, ", ", (void *)source);
        dump_expression_node((int)payload);
        break;
    case 2:
    case 3:
        lib_fprintf(stream, ", en: ");
        print_hex_word(stream, (int)payload);
        lib_fprintf(stream, "\n");
        dump_expression_node((int)payload);
        break;
    case 4:
    case 0x1d:
    case 0x1e:
        print_action_source_record(stream, source);
        break;
    case 5: {
        char class_text[20];
        const SdsNominalRecordCandidate *symbol = (const SdsNominalRecordCandidate *)payload;
        lib_fprintf(stream, ",  sym: ");
        print_hex_word(stream, (int)symbol);
        lib_fprintf(stream, ", class: %s", format_dump_symbol_class(class_text, symbol->record_class_14));
        break;
    }
    case 6:
        lib_fprintf(stream, "\n\t\tname: %s", (const char *)payload);
        break;
    case 7:
    case 8:
    case 0xa:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x18:
    case 0x19:
    case 0x1a:
    case 0x1b:
        break;
    case 9:
        lib_fprintf(stream, ",  lineno: %d", (int)payload);
        break;
    case 0xb:
        lib_fprintf(stream, ", region:%s, align:%d, label:%lo\n", section_names[payload],
                    (int)action->string_alignment_1c, (unsigned long)action->sequence_or_payload_20);
        lib_fprintf(stream, "\ttext: \"%s\"", (const char *)action->data_text_address_24);
        break;
    case 0xc:
        lib_fprintf(stream, ", region:%s, size:%d, value:%ld", section_names[payload],
                    (int)action->sequence_or_payload_20, (long)action->integer_value_1c);
        break;
    case 0xd:
        lib_fprintf(stream, ", region:%s, size:%d", section_names[payload], (int)action->float_size_24);
        break;
    case 0xe:
        lib_fprintf(stream, ", region:%s, padsize:%ld", section_names[payload], (long)action->padding_bytes_1c);
        break;
    case 0xf:
        lib_fprintf(stream, ", region:%s, size:%d, tcode=%d\n", section_names[payload],
                    (int)action->address_size_1c, (int)action->sequence_or_payload_20);
        lib_fprintf(stream, "\ttext: \"%s\"", (const char *)action->data_text_address_24);
        break;
    case 0x10:
        lib_fprintf(stream, ", region:%s, align:%d, name:%s", section_names[payload],
                    (int)action->label_alignment_1c, (const char *)action->sequence_or_payload_20);
        break;
    case 0x11:
        lib_fprintf(stream, ", region:%s, align:%d, size:%ld, type=%s, name:%s\n", section_names[payload],
                    (int)action->sequence_or_payload_20, (long)action->space_size_24,
                    (action->space_export_word_1c & 0xffu) ? "extern" : "static", (const char *)action->space_name_address_28);
        break;
    case 0x17:
        print_action_source_record(stream, source);
        if (block->branch_kind_24 == 3 || block->branch_kind_24 == 7
            || block->branch_kind_24 == 4 || block->branch_kind_24 == 5) {
            /* The expression word follows the common prefix and reserved +0x2c. */
            int expression;
            __builtin_memcpy(&expression, (const char *)block + 0x30, sizeof(expression));
            print_record_allocation(stream, "\t", block->source_context_1c);
            dump_expression_node(expression);
        }
        break;
    default:
        ccm_template_error("unknown action - 1");
        break;
    }
    return lib_fprintf(stream, "\n");
}
