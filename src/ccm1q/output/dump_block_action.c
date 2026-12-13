/* Print an action using the payload layout of its action kind. */
#include "compiler_abi.h"
#include "driver_regions.h"
#include "ir_action_codes.h"
extern int lib_fprintf(FILE *, const char *, ...);
extern int __cdecl print_hex_word(FILE *, int);
extern const char *__cdecl print_dump_flag(FILE *, int, const char *, const char *);
struct SdsDumpSourceRecord;
extern int __cdecl print_action_source_record(FILE *, const struct SdsDumpSourceRecord *);
extern int __cdecl print_record_allocation(FILE *, const char *, void *);
extern int __cdecl dump_expression_node(int);
extern char *__cdecl format_dump_symbol_class(char *, char);
extern char __cdecl ccm_template_error(const char *);
int __cdecl dump_block_action(FILE *, const SdsAction *, const SdsBasicBlock *);

int __cdecl dump_block_action(FILE *stream, const SdsAction *action,
                              const SdsBasicBlock *block)
{
    lib_fprintf(stream, "\t");
    print_hex_word(stream, (int)action);
    lib_fprintf(stream, ": action type: 0x%02.2x, flags=", (unsigned int)action->kind);
    const char *separator = print_dump_flag(stream, action->flags & SDS_ACTION_DEBUG_SYMBOL, "", "AF_DBSYM");
    separator = print_dump_flag(stream, action->flags & SDS_ACTION_FOLD, separator, "AF_FOLD");
    print_dump_flag(stream, action->flags & SDS_ACTION_SPLIT, separator, "AF_SPLIT");
    const struct SdsDumpSourceRecord *source = (const struct SdsDumpSourceRecord *)action->source_statement;
    const unsigned int payload = action->payload;

    switch (action->kind) {
    case SDS_ACTION_EXPRESSION:
    case SDS_ACTION_COLLAPSED_INCREMENT:
        print_action_source_record(stream, source);
        lib_fprintf(stream, ", en: ");
        print_hex_word(stream, (int)payload);
        print_record_allocation(stream, ", ", (void *)source);
        dump_expression_node((int)payload);
        break;
    case SDS_ACTION_BIND_TEMPORARY:
    case SDS_ACTION_ASSIGN_PARAMETER:
        lib_fprintf(stream, ", en: ");
        print_hex_word(stream, (int)payload);
        lib_fprintf(stream, "\n");
        dump_expression_node((int)payload);
        break;
    case SDS_ACTION_INLINE_ASSEMBLY:
    case SDS_ACTION_ELIDED_EXPRESSION:
    case SDS_ACTION_FUNCTION_ENTRY:
        print_action_source_record(stream, source);
        break;
    case SDS_ACTION_SOURCE_LABEL: {
        char class_text[20];
        const SdsSymbol *symbol = (const SdsSymbol *)payload;
        lib_fprintf(stream, ",  sym: ");
        print_hex_word(stream, (int)symbol);
        lib_fprintf(stream, ", class: %s", format_dump_symbol_class(class_text, symbol->record_class));
        break;
    }
    case SDS_ACTION_LISTING_OPEN:
        lib_fprintf(stream, "\n\t\tname: %s", (const char *)payload);
        break;
    case SDS_ACTION_LISTING_SUSPEND:
    case SDS_ACTION_LISTING_RESUME:
    case SDS_ACTION_VARIABLE_HOME:
    case SDS_ACTION_DECLARE_LOCAL:
    case SDS_ACTION_DECLARE_PARAMETER:
    case SDS_ACTION_NO_OP:
    case SDS_ACTION_CONVERT_PARAMETER:
    case SDS_ACTION_SCOPE_BEGIN:
    case SDS_ACTION_SCOPE_END:
    case SDS_ACTION_SAVE_CODEGEN_CONTEXT:
    case SDS_ACTION_RESTORE_CODEGEN_CONTEXT:
        break;
    case SDS_ACTION_LISTING_LINES:
        lib_fprintf(stream, ",  lineno: %d", (int)payload);
        break;
    case SDS_ACTION_DATA_STRING:
        lib_fprintf(stream, ", region:%s, align:%d, label:%lo\n", section_names[payload],
                    (int)action->string_alignment, (unsigned long)action->sequence_or_payload);
        lib_fprintf(stream, "\ttext: \"%s\"", (const char *)action->data_text_address);
        break;
    case SDS_ACTION_DATA_INTEGER:
        lib_fprintf(stream, ", region:%s, size:%d, value:%ld", section_names[payload],
                    (int)action->sequence_or_payload, (long)action->integer_value);
        break;
    case SDS_ACTION_DATA_FLOAT:
        lib_fprintf(stream, ", region:%s, size:%d", section_names[payload], (int)action->float_size);
        break;
    case SDS_ACTION_DATA_PADDING:
        lib_fprintf(stream, ", region:%s, padsize:%ld", section_names[payload], (long)action->padding_bytes);
        break;
    case SDS_ACTION_DATA_ADDRESS:
        lib_fprintf(stream, ", region:%s, size:%d, tcode=%d\n", section_names[payload],
                    (int)action->address_size, (int)action->sequence_or_payload);
        lib_fprintf(stream, "\ttext: \"%s\"", (const char *)action->data_text_address);
        break;
    case SDS_ACTION_DATA_LABEL:
        lib_fprintf(stream, ", region:%s, align:%d, name:%s", section_names[payload],
                    (int)action->label_alignment, (const char *)action->sequence_or_payload);
        break;
    case SDS_ACTION_DATA_SPACE:
        lib_fprintf(stream, ", region:%s, align:%d, size:%ld, type=%s, name:%s\n", section_names[payload],
                    (int)action->sequence_or_payload, (long)action->space_size,
                    (action->space_export_word & 0xffu) ? "extern" : "static", (const char *)action->space_name_address);
        break;
    case SDS_ACTION_BLOCK_TAIL:
        print_action_source_record(stream, source);
        if (block->branch_kind == SDS_BRANCH_CONDITIONAL || block->branch_kind == SDS_BRANCH_JUMP_WITH_CONDITION
            || block->branch_kind == SDS_BRANCH_RETURN_VALUE || block->branch_kind == SDS_BRANCH_SWITCH) {
            /* The expression word follows the common prefix and reserved +0x2c. */
            int expression;
            __builtin_memcpy(&expression, (const char *)block + 0x30, sizeof(expression));
            print_record_allocation(stream, "\t", block->source_context);
            dump_expression_node(expression);
        }
        break;
    default:
        ccm_template_error("unknown action - 1");
        break;
    }
    return lib_fprintf(stream, "\n");
}
