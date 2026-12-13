/* Separate JSONL channel for the optional native compiler decision trace. */
#define _GNU_SOURCE
#include <fcntl.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/uio.h>
#include <unistd.h>

#include "../../include/ccm1q_types.h"
#include "../../include/host/compiler_operators.h"

static int trace_fd = -2;
static unsigned long trace_sequence;
static const void *assembly_stream;
static char assembly_line[8192];
static size_t assembly_length;
static int assembly_overflow;
static unsigned matcher_depth;
static uintptr_t node_registry[65536];
static unsigned char node_snapshotted[65536];
static uint32_t source_snapshotted[65536];
static uint32_t source_epoch;
static const char *source_phase = "ACTION";
static unsigned char prelower_valid[65536];
static unsigned char prelower_raw[65536][48];
static void source_graph_snapshot(const char *, int, uintptr_t, uintptr_t,
                                  uintptr_t, unsigned);
/* Compiler data symbol. The value points to the node pool descriptor. */
extern void *ccm_node_pool __asm__("ccm_link_node_pool");

void ccm_tracef(const char *, const char *, int, const char *, ...);
static int output_fd(void);

static unsigned node_slot(uintptr_t address) {
    unsigned slot = (unsigned)((address >> 4) * 2654435761u) & 65535u;
    for (unsigned probe = 0; probe < 65536u; ++probe) {
        if (!node_registry[slot] || node_registry[slot] == address) return slot;
        slot = (slot + 1) & 65535u;
    }
    return 65536u;
}

void ccm_trace_alloc_node(const char *function, int line, const void *node) {
    if (node) {
        unsigned slot = node_slot((uintptr_t)node);
        if (slot < 65536u) {
            node_registry[slot] = (uintptr_t)node;
            node_snapshotted[slot] = 0;
            source_snapshotted[slot] = 0;
            prelower_valid[slot] = 0;
        }
    }
    ccm_tracef("node_alloc", function, line,
        "\"node\":%u,\"bytes\":48", (unsigned)(uintptr_t)node);
}

void ccm_trace_alloc_site(const char *function, int line, const void *node,
                          const void *caller) {
    ccm_tracef("node_alloc_site", function, line,
               "\"node\":%u,\"caller\":%u",
               (unsigned)(uintptr_t)node, (unsigned)(uintptr_t)caller);
}

static void hex_bytes(char *out, const void *address, size_t count) {
    const unsigned char *bytes = address;
    static const char digits[] = "0123456789abcdef";
    for (size_t i = 0; i < count; ++i) {
        out[2 * i] = digits[bytes[i] >> 4];
        out[2 * i + 1] = digits[bytes[i] & 15];
    }
    out[2 * count] = 0;
}

static int safe_read(const void *address, void *destination, size_t count) {
    if ((uintptr_t)address < 65536u || output_fd() < 0) return 0;
    struct iovec local = { destination, count };
    struct iovec remote = { (void *)address, count };
    return process_vm_readv(getpid(), &local, 1, &remote, 1, 0) == (ssize_t)count;
}

void ccm_trace_raw_node(const char *function, int line, const void *node) {
    unsigned char bytes[48];
    char raw[97];
    if (!safe_read(node, bytes, sizeof(bytes))) return;
    hex_bytes(raw, bytes, sizeof(bytes));
    ccm_tracef("node_raw_alloc", function, line,
               "\"node\":%u,\"raw48\":\"%s\"",
               (unsigned)(uintptr_t)node, raw);
}

void ccm_trace_pool_reset(const char *function, int line,
                          const void *descriptor, unsigned target) {
    unsigned char bytes[40];
    char raw[81];
    if (!safe_read(descriptor, bytes, sizeof(bytes))) return;
    hex_bytes(raw, bytes, sizeof(bytes));
    ccm_tracef("pool_reset", function, line,
               "\"descriptor\":%u,\"target\":%u,\"descriptor_raw40\":\"%s\"",
               (unsigned)(uintptr_t)descriptor, target, raw);
}

static void trace_function_entry(const char *symbol) {
    unsigned char descriptor[40], first[48], right[64];
    char descriptor_hex[81], first_hex[97], right_hex[129];
    uint32_t page = 0, next = 0;
    uint16_t offset = 0;
    uint16_t valid = 0;
    if (!safe_read(ccm_node_pool, descriptor, sizeof(descriptor))) return;
    memcpy(&page, descriptor + 28, 4);
    memcpy(&offset, descriptor + 22, 2);
    if (page && !safe_read((void *)(uintptr_t)page, &next, 4)) return;
    next += offset;
    if (!safe_read((void *)(uintptr_t)next, first, sizeof(first))) return;
    for (unsigned i = 0; i < 16; ++i) {
        uint32_t value = 0;
        if (safe_read((void *)(uintptr_t)(next + 32u + 48u * i), &value, 4))
            valid |= (uint16_t)(1u << i);
        memcpy(right + 4u * i, &value, 4);
    }
    hex_bytes(descriptor_hex, descriptor, sizeof(descriptor));
    hex_bytes(first_hex, first, sizeof(first));
    hex_bytes(right_hex, right, sizeof(right));
    ccm_tracef("function_entry_state", "linux_trace_v1.c", 0,
               "\"symbol\":\"%s\",\"node_pool\":%u,\"next_slot\":%u,\"next_slot_raw48\":\"%s\",\"next_16_right_raw\":\"%s\",\"next_16_valid_mask\":%u,\"descriptor_raw40\":\"%s\"",
               symbol, (unsigned)(uintptr_t)ccm_node_pool, next,
               first_hex, right_hex, valid, descriptor_hex);
}

void ccm_trace_symbol_alloc(const char *function, int line, const void *record) {
    unsigned char raw[48], name[240];
    if (!safe_read(record, raw, sizeof(raw))) return;
    unsigned length = 0;
    int complete = 0;
    for (; length < sizeof(name); ++length) {
        if (!safe_read((const unsigned char *)record + 48u + length,
                       &name[length], 1)) break;
        if (!name[length]) { complete = 1; break; }
    }
    char name_hex[481];
    hex_bytes(name_hex, name, length);
    ccm_tracef(strcmp(function, "ccm_create_internal_symbol") == 0 ? "symbol_alloc" :
               "source_symbol_reference", function, line,
        "\"record\":%u,\"record_class\":%u,\"name_hex\":\"%s\",\"name_complete\":%u",
        (unsigned)(uintptr_t)record, (unsigned)raw[20], name_hex, complete);
}

static void trace_function_parameters(const char *function, int line,
                                      uint32_t symbol, uint32_t signature) {
    unsigned char head[48];
    if (!safe_read((void *)(uintptr_t)signature, head, sizeof(head)) ||
        head[20] != 114) return;
    uint32_t cursor = 0;
    memcpy(&cursor, head, 4);
    for (unsigned ordinal = 0; ordinal < 32 && cursor >= 65536u; ++ordinal) {
        unsigned char record[48], name[240];
        if (!safe_read((void *)(uintptr_t)cursor, record, sizeof(record)) ||
            record[20] != 96) break;
        unsigned length = 0;
        int complete = 0;
        for (; length < sizeof(name); ++length) {
            if (!safe_read((void *)(uintptr_t)(cursor + 48u + length),
                           &name[length], 1)) break;
            if (!name[length]) { complete = 1; break; }
        }
        char raw_hex[97], name_hex[481], type_hex[17], entries_hex[257] = "";
        const char *status = "ABSENT";
        unsigned count = record[25], base = 0;
        int16_t index = 0;
        uint32_t table = 0;
        int inline_kind = 0;
        memcpy(&index, record + 26, 2);
        memcpy(&table, record + 28, 4);
        if (count && index < 0) {
            inline_kind = -(int)index;
            --count;
            status = "INLINE";
        } else if (count) base = (unsigned)index;
        if (count && count <= 16 && base <= 1024 && table >= 65536u) {
            unsigned char entries[128];
            if (safe_read((void *)(uintptr_t)(table + base * 8u), entries,
                          count * 8u)) {
                hex_bytes(entries_hex, entries, count * 8u);
                status = inline_kind ? "INLINE_PLUS_TABLE" : "OK";
            } else status = "UNREADABLE";
        } else if (count) status = "OUT_OF_RANGE";
        hex_bytes(raw_hex, record, sizeof(record));
        hex_bytes(name_hex, name, length);
        hex_bytes(type_hex, record + 24, 8);
        ccm_tracef("symbol_function_parameter", function, line,
            "\"symbol\":%u,\"signature\":%u,\"record\":%u,\"ordinal\":%u,\"record_raw48\":\"%s\",\"name_hex\":\"%s\",\"name_complete\":%u,\"type_raw8\":\"%s\",\"type_entries_raw\":\"%s\",\"type_entries_status\":\"%s\",\"type_entries_base_index\":%u,\"type_inline_kind\":%d",
            symbol, signature, cursor, ordinal, raw_hex, name_hex, complete,
            type_hex, entries_hex, status, base, inline_kind);
        memcpy(&cursor, record, 4);
    }
    if (cursor >= 65536u) {
        unsigned char terminator[48];
        if (safe_read((void *)(uintptr_t)cursor, terminator,
                      sizeof(terminator)) && terminator[20] == 115) {
            uint32_t flags = 0;
            memcpy(&flags, terminator + 4, 4);
            ccm_tracef("symbol_function_terminator", function, line,
                "\"symbol\":%u,\"signature\":%u,\"record\":%u,\"flags\":%u",
                symbol, signature, cursor, flags);
        }
    }
}

static void node_snapshot(const char *function, int line, const void *node) {
    char raw[97];
    char type_entries[257] = "";
    char type_base_entry[17] = "";
    const char *type_status = "ABSENT";
    const char *type_base_status = "ABSENT";
    int inline_kind = 0;
    unsigned base_index = 0;
    unsigned entry_count = 0;
    if (!node) return;
    unsigned slot = node_slot((uintptr_t)node);
    if (slot < 65536u && node_registry[slot] == (uintptr_t)node)
        node_snapshotted[slot] = 1;
    hex_bytes(raw, node, 48);
    unsigned count = ((const unsigned char *)node)[1];
    int16_t index = 0;
    memcpy(&index, (const unsigned char *)node + 2, 2);
    uint32_t table = 0;
    memcpy(&table, (const unsigned char *)node + 4, 4);
    /* a negative index encodes the first kind inline as -index.
       ccm_header_base_step then advances to table[0] for each remaining derivation. */
    if (count && index < 0) {
        inline_kind = -(int)index;
        entry_count = count - 1;
        type_status = "INLINE";
    } else if (count) {
        base_index = (unsigned)index;
        entry_count = count;
    }
    if (entry_count && entry_count <= 16 && base_index <= 1024 && table >= 65536u) {
        unsigned char entries[128];
        if (safe_read((void *)(uintptr_t)(table + base_index * 8u),
                      entries, entry_count * 8u)) {
            hex_bytes(type_entries, entries, entry_count * 8u);
            type_status = inline_kind ? "INLINE_PLUS_TABLE" : "OK";
        } else type_status = "UNREADABLE";
    } else if (entry_count) type_status = "OUT_OF_RANGE";
    /* ccm_header_base_step advances past each derivation, then struct_descriptor/ccm_function_descriptor read
       table[index] for the underlying nominal base type at count zero. */
    unsigned base_kind = ((const unsigned char *)node)[0] & 15u;
    int base_entry_index = index < 0 ? 0 : (int)index + (int)count;
    if (base_kind >= 9 && base_kind <= 12) {
        if ((count || index >= 0) && base_entry_index <= 1024 && table >= 65536u) {
            unsigned char entry[8];
            if (safe_read((void *)(uintptr_t)(table + (unsigned)base_entry_index * 8u), entry, 8)) {
                hex_bytes(type_base_entry, entry, 8);
                type_base_status = "OK";
            } else type_base_status = "UNREADABLE";
        } else type_base_status = "OUT_OF_RANGE";
    }
    ccm_tracef("node_snapshot", function, line,
        "\"node\":%u,\"raw48\":\"%s\",\"type_entries_raw\":\"%s\",\"type_entries_status\":\"%s\",\"type_entries_base_index\":%u,\"type_entries_count\":%u,\"type_inline_kind\":%d,\"type_base_entry_raw\":\"%s\",\"type_base_status\":\"%s\"",
        (unsigned)(uintptr_t)node, raw, type_entries, type_status,
        base_index, entry_count, inline_kind, type_base_entry, type_base_status);
    /* Node12 stores the symbol-record address at +0x1c. Some records are
       created outside the symbol-allocation hook, so capture the record at
       the use site as well. The spelling is at record+0x30. */
    if (((const unsigned char *)node)[10] == 12) {
        uint32_t record = 0;
        unsigned char symbol_raw[48], name[240];
        memcpy(&record, (const unsigned char *)node + 28, 4);
        if (record >= 65536u &&
            safe_read((const void *)(uintptr_t)record, symbol_raw, sizeof(symbol_raw))) {
            unsigned length = 0;
            int complete = 0;
            for (; length < sizeof(name); ++length) {
                if (!safe_read((const void *)(uintptr_t)(record + 48u + length),
                               &name[length], 1)) break;
                if (!name[length]) { complete = 1; break; }
            }
            char name_hex[481], record_hex[97], symbol_type_hex[17];
            char symbol_entries_hex[257] = "";
            char symbol_payload_hex[129] = "";
            uint32_t function_payload = 0;
            const char *symbol_type_status = "ABSENT";
            unsigned symbol_base_index = 0, symbol_entry_count = symbol_raw[25];
            int16_t symbol_index = 0;
            uint32_t symbol_table = 0;
            int symbol_inline_kind = 0;
            memcpy(&symbol_index, symbol_raw + 26, 2);
            memcpy(&symbol_table, symbol_raw + 28, 4);
            if (symbol_entry_count && symbol_index < 0) {
                symbol_inline_kind = -(int)symbol_index;
                --symbol_entry_count;
                symbol_type_status = "INLINE";
            } else if (symbol_entry_count) symbol_base_index = (unsigned)symbol_index;
            if (symbol_entry_count && symbol_entry_count <= 16 &&
                symbol_base_index <= 1024 && symbol_table >= 65536u) {
                unsigned char entries[128];
                if (safe_read((void *)(uintptr_t)(symbol_table +
                              symbol_base_index * 8u), entries,
                              symbol_entry_count * 8u)) {
                    hex_bytes(symbol_entries_hex, entries,
                              symbol_entry_count * 8u);
                    symbol_type_status = symbol_inline_kind ?
                                         "INLINE_PLUS_TABLE" : "OK";
                    if (entries[0] == 2 && !entries[1] && !entries[2] &&
                        !entries[3]) {
                        uint32_t payload = 0;
                        unsigned char payload_raw[64];
                        memcpy(&payload, entries + 4, 4);
                        function_payload = payload;
                        if (payload >= 65536u &&
                            safe_read((void *)(uintptr_t)payload,
                                      payload_raw, sizeof(payload_raw)))
                            hex_bytes(symbol_payload_hex, payload_raw,
                                      sizeof(payload_raw));
                    }
                } else symbol_type_status = "UNREADABLE";
            } else if (symbol_entry_count) symbol_type_status = "OUT_OF_RANGE";
            hex_bytes(name_hex, name, length);
            hex_bytes(record_hex, symbol_raw, sizeof(symbol_raw));
            hex_bytes(symbol_type_hex, symbol_raw + 24, 8);
            ccm_tracef("symbol_reference", function, line,
                "\"node\":%u,\"record\":%u,\"record_raw48\":\"%s\",\"record_class\":%u,\"name_hex\":\"%s\",\"name_complete\":%u,\"type_raw8\":\"%s\",\"type_entries_raw\":\"%s\",\"type_entries_status\":\"%s\",\"type_entries_base_index\":%u,\"type_inline_kind\":%d,\"type_payload_raw64\":\"%s\"",
                (unsigned)(uintptr_t)node, record,
                record_hex, (unsigned)symbol_raw[20], name_hex, complete,
                symbol_type_hex, symbol_entries_hex, symbol_type_status,
                symbol_base_index, symbol_inline_kind, symbol_payload_hex);
            if (function_payload)
                trace_function_parameters(function, line, record,
                                          function_payload);
        }
    }
}

static void snapshot_unseen_children(const char *function, int line,
                                     const void *node, unsigned depth) {
    if (!node || depth == 16) return;
    const unsigned char *bytes = node;
    for (unsigned offset = 28; offset <= 36; offset += 4) {
        uintptr_t child = 0;
        memcpy(&child, bytes + offset, 4);
        if (!child) continue;
        unsigned slot = node_slot(child);
        if (slot == 65536u || node_registry[slot] != child || node_snapshotted[slot])
            continue;
        node_snapshot(function, line, (const void *)child);
        snapshot_unseen_children(function, line, (const void *)child, depth + 1);
    }
}

void ccm_trace_node_snapshot(const char *function, int line, const void *node) {
    node_snapshot(function, line, node);
}

static void source_graph_snapshot(const char *function, int line,
                                  uintptr_t pointer, uintptr_t action,
                                  uintptr_t owner_node,
                                  unsigned depth) {
    if (!pointer || depth >= 64) return;
    unsigned slot = node_slot(pointer);
    if (slot == 65536u || node_registry[slot] != pointer ||
        source_snapshotted[slot] == source_epoch) return;
    unsigned char raw[48];
    if (!safe_read((const void *)pointer, raw, sizeof(raw))) return;
    source_snapshotted[slot] = source_epoch;
    int emit_image = 1;
    if (source_phase[0] == 'P') {
        emit_image = !prelower_valid[slot] ||
                     memcmp(prelower_raw[slot], raw, sizeof(raw)) != 0;
        memcpy(prelower_raw[slot], raw, sizeof(raw));
        prelower_valid[slot] = 1;
    }
    char raw_hex[97];
    char entries_hex[257] = "";
    const char *entries_status = "ABSENT";
    unsigned entries_base = 0, entries_count = raw[1];
    int16_t type_index = 0;
    uint32_t type_table = 0;
    int inline_kind = 0;
    memcpy(&type_index, raw + 2, 2);
    memcpy(&type_table, raw + 4, 4);
    if (entries_count && type_index < 0) {
        inline_kind = -(int)type_index;
        --entries_count;
        entries_status = "INLINE";
    } else if (entries_count) entries_base = (unsigned)type_index;
    if (entries_count && entries_count <= 16 && entries_base <= 1024 &&
        type_table >= 65536u) {
        unsigned char entries[128];
        if (safe_read((void *)(uintptr_t)(type_table + entries_base * 8u),
                      entries, entries_count * 8u)) {
            hex_bytes(entries_hex, entries, entries_count * 8u);
            entries_status = inline_kind ? "INLINE_PLUS_TABLE" : "OK";
        } else entries_status = "UNREADABLE";
    } else if (entries_count) entries_status = "OUT_OF_RANGE";
    hex_bytes(raw_hex, raw, sizeof(raw));
    if (emit_image) ccm_tracef("source_node_snapshot", function, line,
               "\"node\":%u,\"action\":%u,\"owner_node\":%u,\"phase\":\"%s\",\"epoch\":%u,\"raw48\":\"%s\",\"type_entries_raw\":\"%s\",\"type_entries_status\":\"%s\",\"type_entries_base_index\":%u,\"type_inline_kind\":%d",
               (unsigned)pointer, (unsigned)action, (unsigned)owner_node,
               source_phase, source_epoch, raw_hex, entries_hex, entries_status, entries_base,
               inline_kind);
    if (emit_image && raw[10] == 12) {
        uint32_t record = 0;
        memcpy(&record, raw + 28, 4);
        /* This event connects the source Node12 to its symbol record before
           register allocation can rewrite the node to opcode 10. */
        ccm_trace_symbol_alloc(function, line, (const void *)(uintptr_t)record);
    }
    for (unsigned offset = 28; offset <= 36; offset += 4) {
        uint32_t child = 0;
        memcpy(&child, raw + offset, 4);
        if (child != pointer)
            source_graph_snapshot(function, line, child, action, owner_node,
                                  depth + 1);
    }
}

void ccm_trace_pre_lowering(const char *function, int line, const void *node) {
    if (!node || !++source_epoch) return;
    ccm_tracef("pre_lowering_root", function, line,
               "\"node\":%u,\"epoch\":%u",
               (unsigned)(uintptr_t)node, source_epoch);
    const char *before = source_phase;
    source_phase = "PRE_LOWERING";
    source_graph_snapshot(function, line, (uintptr_t)node, 0,
                          (uintptr_t)node, 0);
    source_phase = before;
}

void ccm_trace_action(const char *event, const char *function, int line,
                      const void *owner, const void *action) {
    char raw[89];
    if (!action) return;
    hex_bytes(raw, action, 44);
    ccm_tracef(event, function, line,
        "\"owner\":%u,\"action\":%u,\"raw44\":\"%s\"",
        (unsigned)(uintptr_t)owner, (unsigned)(uintptr_t)action, raw);
    uint32_t root = 0;
    memcpy(&root, (const unsigned char *)action + 24, 4);
    /* Action 5 owns a branch instruction record, not a Node.  Keep the
       parser-stage branch bytes at insertion, before label resolution and
       backend rewriting change this record in place. */
    if (((const unsigned char *)action)[21] == 5 && root >= 65536u) {
        unsigned char branch[32];
        char branch_hex[65];
        if (safe_read((void *)(uintptr_t)root, branch, sizeof(branch))) {
            hex_bytes(branch_hex, branch, sizeof(branch));
            ccm_tracef("action_branch", function, line,
                "\"action\":%u,\"branch\":%u,\"raw32\":\"%s\"",
                (unsigned)(uintptr_t)action, root, branch_hex);
        }
        unsigned char block[44];
        char block_hex[89];
        if (safe_read(owner, block, sizeof(block))) {
            hex_bytes(block_hex, block, sizeof(block));
            ccm_tracef("action_branch_owner", function, line,
                "\"action\":%u,\"owner\":%u,\"raw44\":\"%s\"",
                (unsigned)(uintptr_t)action, (unsigned)(uintptr_t)owner,
                block_hex);
        }
    }
    if (root >= 65536u && ++source_epoch) {
        const char *before = source_phase;
        source_phase = "ACTION";
        source_graph_snapshot(function, line, root,
                              (uintptr_t)action, 0, 0);
        source_phase = before;
    }
    /* new_data_string_action makes Action 11 for a string-data initializer. emit_string_data
       fills the buffer at +36 before insertion; keep its exact bytes in IR. */
    if (((const unsigned char *)action)[21] == 11) {
        uint32_t text_pointer = 0;
        unsigned char literal[1027];
        unsigned length = 0, complete = 0;
        char literal_hex[2053];
        memcpy(&text_pointer, (const unsigned char *)action + 36, 4);
        if (text_pointer >= 65536u) {
            for (; length < 1026u; ++length) {
                if (!safe_read((void *)(uintptr_t)(text_pointer + length),
                               literal + length, 1)) break;
                if (!literal[length]) { complete = 1; break; }
            }
            hex_bytes(literal_hex, literal, length);
            ccm_tracef("action_literal", function, line,
                "\"action\":%u,\"text_pointer\":%u,\"text_hex\":\"%s\",\"length\":%u,\"complete\":%u",
                (unsigned)(uintptr_t)action, text_pointer, literal_hex,
                length, complete);
        }
    }
    /* Action 18 (add_local_decl) owns a named declaration record. Its payload
       points to the binary symbol record, whose type is finalized before
       action insertion (external_declarations). Snapshot it now; symbol_alloc was early. */
    if (((const unsigned char *)action)[21] == 18) {
        uint32_t symbol = 0;
        unsigned char record[48], name[240], entries[128];
        memcpy(&symbol, (const unsigned char *)action + 24, 4);
        if (!safe_read((void *)(uintptr_t)symbol, record, sizeof(record))) return;
        unsigned length = 0, complete = 0;
        for (; length < sizeof(name); ++length) {
            if (!safe_read((void *)(uintptr_t)(symbol + 48u + length),
                           name + length, 1)) break;
            if (!name[length]) { complete = 1; break; }
        }
        char name_hex[481], type_hex[17], entries_hex[257] = "";
        hex_bytes(name_hex, name, length);
        hex_bytes(type_hex, record + 24, 8);
        unsigned count = record[25];
        int16_t index = 0;
        uint32_t table = 0;
        memcpy(&index, record + 26, 2);
        memcpy(&table, record + 28, 4);
        unsigned first = index < 0 ? 0u : (unsigned)index;
        unsigned remaining = count && index < 0 ? count - 1u : count;
        const char *status = count && index < 0 ? "INLINE" : "ABSENT";
        if (remaining && remaining <= 16 && first <= 1024 && table >= 65536u) {
            if (safe_read((void *)(uintptr_t)(table + first * 8u),
                          entries, remaining * 8u)) {
                hex_bytes(entries_hex, entries, remaining * 8u);
                status = index < 0 ? "INLINE_PLUS_TABLE" : "OK";
            } else status = "UNREADABLE";
        } else if (remaining) status = "OUT_OF_RANGE";
        ccm_tracef("action_declaration", function, line,
            "\"action\":%u,\"record\":%u,\"record_class\":%u,\"name_hex\":\"%s\",\"name_complete\":%u,\"type_raw8\":\"%s\",\"type_entries_raw\":\"%s\",\"type_entries_status\":\"%s\",\"type_entries_base_index\":%u,\"type_inline_kind\":%d",
            (unsigned)(uintptr_t)action, symbol, (unsigned)record[20],
            name_hex, complete, type_hex, entries_hex, status, first,
            index < 0 ? -(int)index : 0);
    }
}

static int output_fd(void) {
    if (trace_fd == -2) {
        const char *path = getenv("CCM1Q_TRACE_PATH");
        trace_fd = path && *path ? open(path, O_CREAT | O_TRUNC | O_WRONLY, 0644) : -1;
    }
    return trace_fd;
}

int ccm_trace_enabled(void) { return output_fd() >= 0; }

static void emit(const char *event, const char *function, int line,
                 const char *fields) {
    char buffer[12288];
    int n = snprintf(buffer, sizeof(buffer),
        "{\"seq\":%lu,\"event\":\"%s\",\"function\":\"%s\",\"line\":%d%s%s}\n",
        ++trace_sequence, event, function, line, *fields ? "," : "", fields);
    if (n > 0 && (size_t)n < sizeof(buffer))
        (void)write(trace_fd, buffer, (size_t)n);
}

void ccm_tracef(const char *event, const char *function, int line,
                const char *format, ...) {
    if (output_fd() < 0) return;
    char fields[11000];
    va_list ap;
    va_start(ap, format);
    int n = vsnprintf(fields, sizeof(fields), format, ap);
    va_end(ap);
    if (n >= 0 && (size_t)n < sizeof(fields)) emit(event, function, line, fields);
}

void *ccm_trace_node(const char *function, int line, int requested_opcode,
                     const void *left, const void *right, void *node) {
    uint16_t type = 0;
    uint16_t flags = 0;
    unsigned char opcode = 0;
    uint32_t value_or_left = 0, high_word_or_right = 0;
    if (node) {
        const char *bytes = node;
        memcpy(&type, bytes + offsetof(ccm1q_expression_view, type_header), sizeof(type));
        memcpy(&flags, bytes + offsetof(ccm1q_expression_view, flags), sizeof(flags));
        memcpy(&opcode, bytes + offsetof(ccm1q_expression_view, opcode), sizeof(opcode));
        memcpy(&value_or_left, bytes + offsetof(ccm1q_expression_view, value_or_left),
               sizeof(value_or_left));
        memcpy(&high_word_or_right, bytes + offsetof(ccm1q_expression_view, high_word_or_right),
               sizeof(high_word_or_right));
    }
    /* Keep the established JSON keys for trace consumers. */
    ccm_tracef("node_create", function, line,
        "\"node\":%u,\"requested_opcode\":%d,\"opcode\":%u,\"type\":%u,\"flags\":%u,\"left\":%u,\"right\":%u,\"field_1c\":%u,\"field_20\":%u",
        (unsigned)(uintptr_t)node, requested_opcode, (unsigned)opcode,
        (unsigned)type, (unsigned)flags, (unsigned)(uintptr_t)left,
        (unsigned)(uintptr_t)right, value_or_left, high_word_or_right);
    node_snapshot(function, line, node);
    /* Parser constructors may hand a child to the scheduler and free it
       before the next Action insertion. Preserve the graph at creation. */
    if (node && ++source_epoch) {
        const char *before = source_phase;
        source_phase = "CONSTRUCTOR";
        if (left) source_graph_snapshot(function, line, (uintptr_t)left, 0,
                                        (uintptr_t)node, 0);
        if (right) source_graph_snapshot(function, line, (uintptr_t)right, 0,
                                         (uintptr_t)node, 0);
        source_phase = before;
    }
    /* The comma constructor can consume a completed right operand without any
       later rule visit. Capture that operand while its initialized fields
       still belong to this allocation; the raw allocation precedes init. */
    if (requested_opcode == EXPR_COMMA) {
        const void *children[2] = {left, right};
        for (unsigned i = 0; i < 2; ++i) {
            uintptr_t child = (uintptr_t)children[i];
            unsigned slot = node_slot(child);
            if (slot < 65536u && node_registry[slot] == child &&
                !node_snapshotted[slot])
                node_snapshot(function, line, children[i]);
        }
    }
    return node;
}

void ccm_trace_rule_list(const char *function, int line, const void *node,
                         const void *list) {
    const uint32_t *const *records = list;
    ccm_tracef("rule_list", function, line,
        "\"node\":%u,\"records\":%u",
        (unsigned)(uintptr_t)node, (unsigned)(uintptr_t)list);
    if (!records) return;
    unsigned i = 0;
    for (; i < 128 && records[i]; ++i) {
        uint32_t left_list = records[i][2]; /* original record +8 */
        uint32_t first_nested_record = left_list ? *(const uint32_t *)(uintptr_t)left_list : 0;
        ccm_tracef("rule_candidate", function, line,
            "\"node\":%u,\"records\":%u,\"index\":%u,\"record\":%u,\"record_plus_8\":%u,\"arg1\":%u,\"first_nested_record\":%u",
            (unsigned)(uintptr_t)node, (unsigned)(uintptr_t)list, i,
            (unsigned)(uintptr_t)records[i], left_list, left_list, first_nested_record);
    }
    if (i == 128)
        ccm_tracef("rule_list_truncated", function, line,
            "\"records\":%u,\"limit\":128", (unsigned)(uintptr_t)list);
}

void ccm_trace_rule_event(const char *event, const char *function, int line,
                          const void *node, const void *record) {
    uint32_t left_list = record ? ((const uint32_t *)record)[2] : 0;
    uint32_t first_nested_record = left_list ? *(const uint32_t *)(uintptr_t)left_list : 0;
    ccm_tracef(event, function, line,
        "\"node\":%u,\"record\":%u,\"record_plus_8\":%u,\"arg1\":%u,\"first_nested_record\":%u",
        (unsigned)(uintptr_t)node, (unsigned)(uintptr_t)record,
        left_list, left_list, first_nested_record);
}

static uint32_t trace_nominal_type(const char *function, int line,
                                   uint32_t record, const unsigned char *header) {
    char raw8[17], entries_hex[257] = "", base_hex[17] = "";
    const char *entries_status = "ABSENT", *base_status = "ABSENT";
    unsigned count = header[1], base_kind = header[0] & 15u;
    int16_t index = 0;
    uint32_t table = 0, base_payload = 0;
    int inline_kind = 0;
    unsigned first = 0, entries_count = 0;
    memcpy(&index, header + 2, 2);
    memcpy(&table, header + 4, 4);
    hex_bytes(raw8, header, 8);
    if (count && index < 0) {
        inline_kind = -(int)index;
        entries_count = count - 1;
        entries_status = "INLINE";
    } else if (count) {
        first = (unsigned)index;
        entries_count = count;
    }
    if (entries_count && entries_count <= 16 && first <= 1024 && table >= 65536u) {
        unsigned char entries[128];
        if (safe_read((void *)(uintptr_t)(table + first * 8u),
                      entries, entries_count * 8u)) {
            hex_bytes(entries_hex, entries, entries_count * 8u);
            entries_status = inline_kind ? "INLINE_PLUS_TABLE" : "OK";
        } else entries_status = "UNREADABLE";
    } else if (entries_count) entries_status = "OUT_OF_RANGE";
    int base_index = index < 0 ? 0 : (int)index + (int)count;
    if (base_kind >= 9 && base_kind <= 12) {
        if ((count || index >= 0) && base_index <= 1024 && table >= 65536u) {
            uint32_t entry[2];
            if (safe_read((void *)(uintptr_t)(table + (unsigned)base_index * 8u),
                          entry, 8)) {
                hex_bytes(base_hex, entry, 8);
                if (base_kind != 11) base_payload = entry[1];
                base_status = "OK";
            } else base_status = "UNREADABLE";
        } else base_status = "OUT_OF_RANGE";
    }
    ccm_tracef("nominal_type", function, line,
        "\"record\":%u,\"raw8\":\"%s\",\"type_entries_raw\":\"%s\",\"type_entries_status\":\"%s\",\"type_entries_base_index\":%u,\"type_inline_kind\":%d,\"type_base_entry_raw\":\"%s\",\"type_base_status\":\"%s\",\"type_base_index\":%d",
        record, raw8, entries_hex, entries_status, first, inline_kind,
        base_hex, base_status, base_index);
    return base_payload;
}

static unsigned nominal_depth;
static uint32_t nominal_root_stack[17];

static void trace_nominal_chain(const char *function, int line, const void *owner,
                                const char *owner_kind, uint32_t root,
                                const char *role, int entry_kind) {
    unsigned char first[24];
    if (!safe_read((void *)(uintptr_t)root, first, sizeof(first))) {
        ccm_tracef("nominal_root", function, line,
            "\"owner\":%u,\"owner_kind\":\"%s\",\"root\":%u,\"role\":\"%s\",\"entry_kind\":%d,\"status\":\"UNREADABLE\"",
            (unsigned)(uintptr_t)owner, owner_kind, root, role, entry_kind);
        return;
    }
    unsigned first_class = first[20];
    ccm_tracef("nominal_root", function, line,
        "\"owner\":%u,\"owner_kind\":\"%s\",\"root\":%u,\"role\":\"%s\",\"entry_kind\":%d,\"record_class\":%u,\"status\":\"OK\"",
        (unsigned)(uintptr_t)owner, owner_kind, root, role, entry_kind, first_class);
    for (unsigned i = 0; i < nominal_depth; ++i)
        if (nominal_root_stack[i] == root) return;
    nominal_root_stack[nominal_depth] = root;
    uint32_t cursor = root;
    uint32_t visited[256];
    unsigned nesting = 0;
    for (unsigned ordinal = 0; ordinal < 256 && cursor; ++ordinal) {
        for (unsigned i = 0; i < ordinal; ++i) if (visited[i] == cursor) return;
        visited[ordinal] = cursor;
        unsigned char raw[48] = {0};
        if (!safe_read((void *)(uintptr_t)cursor, raw, 24)) {
            ccm_tracef("nominal_chain_stop", function, line,
                "\"root\":%u,\"record\":%u,\"ordinal\":%u,\"reason\":\"UNREADABLE\"",
                root, cursor, ordinal);
            return;
        }
        uint32_t next = 0;
        memcpy(&next, raw, 4);
        unsigned klass = raw[20];
        unsigned extent = (raw[8] & 0x40u) ? 48u : 24u;
        if (extent == 48 && !safe_read((void *)(uintptr_t)cursor, raw, 48)) {
            ccm_tracef("nominal_chain_stop", function, line,
                "\"root\":%u,\"record\":%u,\"ordinal\":%u,\"reason\":\"UNREADABLE_NAMED_HEADER\"",
                root, cursor, ordinal);
            return;
        }
        char raw_hex[97], name_hex[481];
        unsigned char name[240];
        unsigned name_length = 0;
        int name_complete = extent == 24;
        if (extent == 48) {
            for (; name_length < sizeof(name); ++name_length) {
                if (!safe_read((void *)(uintptr_t)(cursor + 48u + name_length),
                               &name[name_length], 1)) break;
                if (!name[name_length]) { name_complete = 1; break; }
            }
        }
        hex_bytes(raw_hex, raw, extent);
        hex_bytes(name_hex, name, name_length);
        ccm_tracef("nominal_record", function, line,
            "\"root\":%u,\"record\":%u,\"ordinal\":%u,\"next\":%u,\"record_class\":%u,\"raw\":\"%s\",\"extent_bytes\":%u,\"name_hex\":\"%s\",\"name_complete\":%u",
            root, cursor, ordinal, next, klass, raw_hex, extent, name_hex, name_complete);
        uint32_t nested = extent == 48 ? trace_nominal_type(function, line, cursor, raw + 24) : 0;
        if (nested && nested != cursor && nominal_depth < 16) {
            ++nominal_depth;
            trace_nominal_chain(function, line, (const void *)(uintptr_t)cursor,
                                "RECORD", nested, "FIELD_BASE", 0);
            --nominal_depth;
        }
        if (klass == 'r' || klass == 't' || klass == 'v' || klass == 'x') ++nesting;
        if (klass == 's' || klass == 'u' || klass == 'w' || klass == 'y') {
            if (!nesting || --nesting == 0) return;
        }
        if (!nesting && ordinal == 0) return;
        cursor = next;
    }
    ccm_tracef("nominal_chain_stop", function, line,
        "\"root\":%u,\"record\":%u,\"reason\":\"LIMIT_OR_NULL\"",
        root, cursor);
}

void ccm_trace_nominal_alias(const char *function, int line, const void *record) {
    trace_nominal_chain(function, line, record, "TYPEDEF",
                        (uint32_t)(uintptr_t)record, "TYPEDEF_ALIAS", 99);
}

void ccm_trace_field_type(const char *function, int line,
                          const void *destination) {
    uintptr_t address = (uintptr_t)destination;
    if (address < 65536u + 24u) return;
    uint32_t record = (uint32_t)(address - 24u);
    unsigned char raw[48], name[240];
    if (!safe_read((void *)(uintptr_t)record, raw, sizeof(raw)) ||
            raw[20] != 98) return;
    unsigned length = 0;
    int complete = 0;
    for (; length < sizeof(name); ++length) {
        if (!safe_read((void *)(uintptr_t)(record + 48u + length),
                       &name[length], 1)) break;
        if (!name[length]) { complete = 1; break; }
    }
    if (!complete) return;
    char raw_hex[97], name_hex[481];
    hex_bytes(raw_hex, raw, sizeof(raw));
    hex_bytes(name_hex, name, length);
    ccm_tracef("field_type_record", function, line,
        "\"record\":%u,\"record_class\":98,\"record_raw48\":\"%s\",\"name_hex\":\"%s\",\"name_complete\":1",
        record, raw_hex, name_hex);
    uint32_t base = trace_nominal_type(function, line, record, raw + 24u);
    if (base >= 65536u && nominal_depth < 16) {
        ++nominal_depth;
        trace_nominal_chain(function, line, (void *)(uintptr_t)record,
                            "FIELD_TYPE", base, "FIELD_TYPE_BASE",
                            raw[24] & 15u);
        --nominal_depth;
    }
}

static void trace_node_nominals(const char *function, int line, const void *node) {
    if (!node) return;
    const unsigned char *raw = node;
    unsigned count = raw[1];
    int16_t index = 0;
    uint32_t table = 0;
    memcpy(&index, raw + 2, 2);
    memcpy(&table, raw + 4, 4);
    if (count && count <= 16) {
        unsigned first = index < 0 ? 0u : (unsigned)index;
        unsigned entries = index < 0 ? count - 1 : count;
        if (first <= 1024 && table >= 65536u) {
            for (unsigned i = 0; i < entries; ++i) {
                uint32_t entry[2];
                if (!safe_read((void *)(uintptr_t)(table + (first + i) * 8u), entry, 8)) break;
                if (entry[0] == 2 && entry[1])
                    trace_nominal_chain(function, line, node, "NODE", entry[1],
                                        "FUNCTION_PARAMETERS", 2);
            }
        }
    }
    int base_entry_index = index < 0 ? 0 : (int)index + (int)count;
    if (((raw[0] & 15u) == 9 || (raw[0] & 15u) == 10 ||
         (raw[0] & 15u) == 12) &&
        (count || index >= 0) && base_entry_index <= 1024 && table >= 65536u) {
        uint32_t entry[2];
        if (safe_read((void *)(uintptr_t)(table + (unsigned)base_entry_index * 8u), entry, 8)
            && entry[1])
            trace_nominal_chain(function, line, node, "NODE", entry[1],
                                "BASE_NOMINAL", (int)entry[0]);
    }
}

void ccm_trace_rule_choice(const char *function, int line, const void *node,
                           const void *record) {
    node_snapshot(function, line, node);
    snapshot_unseen_children(function, line, node, 0);
    trace_node_nominals(function, line, node);
    ccm_trace_rule_event("rule_selected", function, line, node, record);
}

void ccm_trace_match_enter(const char *function, int line,
                           const void *records, const void *node,
                           unsigned mask, int wanted_register, unsigned flags) {
    node_snapshot(function, line, node);
    ccm_tracef("matcher_call", function, line,
        "\"depth\":%u,\"records\":%u,\"node\":%u,\"operand_mask\":%u,\"wanted_register\":%d,\"flags\":%u",
        matcher_depth++, (unsigned)(uintptr_t)records,
        (unsigned)(uintptr_t)node, mask, wanted_register, flags);
}

int ccm_trace_match_return(int result, const char *function, int line,
                           const void *records, const void *node,
                           unsigned mask, int wanted_register, unsigned flags) {
    ccm_tracef("matcher_result", function, line,
        "\"depth\":%u,\"records\":%u,\"node\":%u,\"operand_mask\":%u,\"wanted_register\":%d,\"flags\":%u,\"result\":%d",
        matcher_depth ? --matcher_depth : 0,
        (unsigned)(uintptr_t)records, (unsigned)(uintptr_t)node,
        mask, wanted_register, flags, result);
    return result;
}

/* Map each source byte to the JSON character with the same code point.
 * The return value counts the source bytes represented in the output. */
static size_t escape_text(char *dest, size_t capacity, const char *src,
                          size_t length) {
    size_t i = 0, j = 0;
    for (; i < length && j + 7 < capacity; ++i) {
        unsigned char c = (unsigned char)src[i];
        if (c == '"' || c == '\\') { dest[j++] = '\\'; dest[j++] = c; }
        else if (c == '\t') { dest[j++] = '\\'; dest[j++] = 't'; }
        else if (c < 32 || c >= 127) {
            int n = snprintf(dest + j, capacity - j, "\\u%04x", (unsigned)c);
            j += (size_t)n;
        } else dest[j++] = c;
    }
    dest[j] = 0;
    return i;
}

void ccm_trace_template(const char *function, int line, const void *record,
                         const void *node, const char *source,
                         const char *expanded, unsigned expanded_bytes) {
    char raw[1600], result[7200];
    node_snapshot(function, line, node);
    snapshot_unseen_children(function, line, node, 0);
    escape_text(raw, sizeof(raw), source, source ? strnlen(source, 1000) : 0);
    escape_text(result, sizeof(result), expanded,
                expanded ? strnlen(expanded, expanded_bytes < 4096 ? expanded_bytes : 4096) : 0);
    ccm_tracef("template_expand", function, line,
        "\"record\":%u,\"node\":%u,\"template\":\"%s\",\"expanded\":\"%s\",\"expanded_bytes\":%u",
        (unsigned)(uintptr_t)record, (unsigned)(uintptr_t)node,
        raw, result, expanded_bytes);
}

void ccm_trace_set_asm_stream(const void *stream) { assembly_stream = stream; }

static void emit_assembly_line(void) {
    char escaped[10500];
    size_t consumed = escape_text(escaped, sizeof(escaped), assembly_line, assembly_length);
    ccm_tracef("asm_line", "linux_runtime_v1.c", 0,
        "\"text\":\"%s\",\"truncated\":%s", escaped,
        assembly_overflow || consumed < assembly_length ? "true" : "false");
    if (assembly_length > 1 && assembly_line[0] == '_' &&
        ((assembly_line[1] >= 'A' && assembly_line[1] <= 'Z') ||
         (assembly_line[1] >= 'a' && assembly_line[1] <= 'z'))) {
        size_t i;
        for (i = 2; i < assembly_length; ++i) {
            unsigned char c = (unsigned char)assembly_line[i];
            if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                  (c >= '0' && c <= '9') || c == '_' || c == '$')) break;
        }
        if (i == assembly_length) trace_function_entry(escaped);
    }
    assembly_length = 0;
    assembly_overflow = 0;
}

void ccm_trace_asm_char(const void *stream, int c) {
    if (!stream || stream != assembly_stream) return;
    if (c == '\n') { emit_assembly_line(); return; }
    if (assembly_length < sizeof(assembly_line))
        assembly_line[assembly_length++] = (char)c;
    else
        assembly_overflow = 1;
}

void ccm_trace_asm_close(const void *stream) {
    if (stream == assembly_stream) {
        if (assembly_length) emit_assembly_line();
        assembly_stream = NULL;
    }
}
