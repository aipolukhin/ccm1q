/* Pool configuration and allocator diagnostics. */

static SdsVirtualPool *token_storage_pool_handle CCM1Q_DATA_AT(token_storage_pool_handle) = 0;
static SdsVirtualPool *symbol_pool CCM1Q_DATA_AT(symbol_pool) = 0;
static SdsVirtualPool *node_pool CCM1Q_DATA_AT(node_pool) = 0;
static SdsVirtualPool *type_part_pool CCM1Q_DATA_AT(type_part_pool) = 0;
static SdsVirtualPool *block_part_pool CCM1Q_DATA_AT(block_part_pool) = 0;
static SdsVirtualPool *saved_token_pool CCM1Q_DATA_AT(saved_token_pool) = 0;
static SdsVirtualPool *action_part_pool CCM1Q_DATA_AT(action_part_pool) = 0;
static SdsVirtualPool *predecessor_pool CCM1Q_DATA_AT(predecessor_pool) = 0;
static SdsVirtualPool *index_pool CCM1Q_DATA_AT(index_pool) = 0;
static SdsVirtualPool *loop_pool CCM1Q_DATA_AT(loop_pool) = 0;
static SdsVirtualPool *member_pool CCM1Q_DATA_AT(member_pool) = 0;
static SdsVirtualPool *bitmap_pool_storage CCM1Q_DATA_AT(bitmap_pool_storage) = 0;
static SdsVirtualPool *ccm_owner_pool CCM1Q_DATA_AT(ccm_owner_pool) = 0;
static SdsVirtualPool *object_reference_pool CCM1Q_DATA_AT(object_reference_pool) = 0;
static SdsVirtualPool *tail_merge_pool CCM1Q_DATA_AT(tail_merge_pool) = 0;
static SdsVirtualPool *assignment_pool CCM1Q_DATA_AT(assignment_pool) = 0;

/* Initial allocator pool configuration. */
static SdsVirtualPoolOptions default_pool_options[SDS_POOL_COUNT + 1] CCM1Q_DATA_AT(default_pool_options) = {
    [SDS_POOL_TOKEN] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    [SDS_POOL_SYMBOL] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 32 },
    [SDS_POOL_EXPRESSION] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 32 },
    [SDS_POOL_TYPE_PART] = { .block_size = 512, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_BLOCK_PART] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 8 },
    [SDS_POOL_SAVED_TOKEN] = { .block_size = 512, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_ACTION_PART] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 8 },
    [SDS_POOL_PREDECESSOR] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_INDEX] = { .block_size = 256, .buffers_per_set = 2, .set_count = 4 },
    [SDS_POOL_ASSIGNMENT] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    [SDS_POOL_BITMAP] = { .block_size = 2048, .buffers_per_set = 2, .set_count = 16 },
    [SDS_POOL_LOOP] = { .block_size = 256, .buffers_per_set = 2, .set_count = 4 },
    [SDS_POOL_MEMBER] = { .block_size = 256, .buffers_per_set = 2, .set_count = 4 },
    [SDS_POOL_OWNER] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    [SDS_POOL_OBJECT_REFERENCE] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 4 },
    [SDS_POOL_TAIL_MERGE] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_COUNT] = {0},
};
CCM1Q_ZERO_SPAN(2);

/* Fixed allocation used when minimum memory is requested. */
static SdsVirtualPoolOptions fixed_pool_options[SDS_POOL_COUNT + 1] CCM1Q_DATA_AT(fixed_pool_options) = {
    [SDS_POOL_TOKEN] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_SYMBOL] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_EXPRESSION] = { .block_size = 128, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_TYPE_PART] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_BLOCK_PART] = { .block_size = 512, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_SAVED_TOKEN] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_ACTION_PART] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_PREDECESSOR] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_INDEX] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_ASSIGNMENT] = { .block_size = 1024, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_BITMAP] = { .block_size = 2048, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_LOOP] = { .block_size = 128, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_MEMBER] = { .block_size = 128, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_OWNER] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_OBJECT_REFERENCE] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_TAIL_MERGE] = { .block_size = 256, .buffers_per_set = 2, .set_count = 2 },
    [SDS_POOL_COUNT] = {0},
};
CCM1Q_ZERO_SPAN(2);
static char text_too_many_definitions[24] CCM1Q_DATA_AT(text_too_many_definitions) = "too many definitions";
static char text_virtual_space_real_size_in_bytes[40] CCM1Q_DATA_AT(text_virtual_space_real_size_in_bytes) = "Virtual Space    Real size in bytes\n";
static char text_storage[40] CCM1Q_DATA_AT(text_storage) = "=============    ==================\n";
static char text_v_tokens_ld[24] CCM1Q_DATA_AT(text_v_tokens_ld) = "v_tokens         %ld\n";
static char text_v_syms_ld[24] CCM1Q_DATA_AT(text_v_syms_ld) = "v_syms           %ld\n";
static char text_v_enode_ld[24] CCM1Q_DATA_AT(text_v_enode_ld) = "v_enode          %ld\n";
static char text_v_typev_ld[24] CCM1Q_DATA_AT(text_v_typev_ld) = "v_typev          %ld\n";
static char text_v_block_ld[24] CCM1Q_DATA_AT(text_v_block_ld) = "v_block          %ld\n";
static char text_v_func_ld[24] CCM1Q_DATA_AT(text_v_func_ld) = "v_func           %ld\n";
static char text_v_action_ld[24] CCM1Q_DATA_AT(text_v_action_ld) = "v_action         %ld\n";
static char text_v_preds_ld[24] CCM1Q_DATA_AT(text_v_preds_ld) = "v_preds          %ld\n";
static char text_v_index_ld[24] CCM1Q_DATA_AT(text_v_index_ld) = "v_index          %ld\n";
static char text_v_assigns_ld[24] CCM1Q_DATA_AT(text_v_assigns_ld) = "v_assigns        %ld\n";
static char text_v_bvchunk_ld[24] CCM1Q_DATA_AT(text_v_bvchunk_ld) = "v_bvchunk        %ld\n";
static char text_v_loop_ld[24] CCM1Q_DATA_AT(text_v_loop_ld) = "v_loop           %ld\n";
static char text_v_members_ld[24] CCM1Q_DATA_AT(text_v_members_ld) = "v_members        %ld\n";
static char text_v_objects_ld[24] CCM1Q_DATA_AT(text_v_objects_ld) = "v_objects        %ld\n";
static char text_v_objrefs_ld[24] CCM1Q_DATA_AT(text_v_objrefs_ld) = "v_objrefs        %ld\n";
static char text_v_tmrg_ld[24] CCM1Q_DATA_AT(text_v_tmrg_ld) = "v_tmrg           %ld\n";
static uint8_t names_to_save CCM1Q_DATA_AT(names_to_save) = 1;
CCM1Q_ZERO_SPAN(3);
static SdsScannedTokenText *scanned_token CCM1Q_DATA_AT(scanned_token) = 0;
static struct CcmIncludeEntry *include_stack CCM1Q_DATA_AT(include_stack) = 0;
static uint32_t listing_stack CCM1Q_DATA_AT(listing_stack) = 0;
static uint32_t presumed_name_depth CCM1Q_DATA_AT(presumed_name_depth) = 0;
CCM1Q_ZERO_SPAN(4);
static char presumed_file_name_storage[SOURCE_NAME_STORAGE] CCM1Q_DATA_AT(presumed_file_name_storage) = {0};
static char source_file_name_storage[SOURCE_NAME_STORAGE] CCM1Q_DATA_AT(source_file_name_storage) = {0};
static char srcpath_directory_storage[1028] CCM1Q_DATA_AT(srcpath_directory) = {0};
static uint32_t listing_line_offset CCM1Q_DATA_AT(listing_line_offset) = 0;
static uint32_t listing_last_line CCM1Q_DATA_AT(listing_last_line) = 0;
static uint32_t source_listing_stream CCM1Q_DATA_AT(source_listing_stream) = 0;
static uint8_t source_listing_open CCM1Q_DATA_AT(source_listing_open) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t copy_source_spacing CCM1Q_DATA_AT(copy_source_spacing) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t copy_source_comments CCM1Q_DATA_AT(copy_source_comments) = 0;
CCM1Q_ZERO_SPAN(3);
static uint8_t scanning_header_name CCM1Q_DATA_AT(scanning_header_name) = 0;
CCM1Q_ZERO_SPAN(3);
static PragmaDirective pragma_dispatch_table[] CCM1Q_DATA_AT(pragma_dispatch_table) = {
    { ref_pragma_spelling_srcpath, ref_pragma_srcpath },
    { ref_pragma_spelling_srcfile, ref_pragma_srcfile },
    { ref_pragma_spelling_srcdiff, ref_pragma_srcdiff },
    { ref_pragma_spelling_interrupt, ref_parse_pragma_interrupt },
    { ref_pragma_spelling_maxalign, ref_pragma_maxalign },
    { ref_pragma_spelling_noreturn, ref_parse_pragma_noreturn },
    { ref_pragma_spelling_region, ref_pragma_region_name },
    { ref_pragma_spelling_function, ref_parse_pragma_function },
    { ref_pragma_spelling_stack_cleanup, ref_parse_pragma_stack_cleanup },
    { ref_pragma_spelling_switch, ref_parse_pragma_switch },
    { ref_pragma_spelling_asm_symbols, ref_parse_pragma_asm_symbols },
    { ref_pragma_spelling_minalign, ref_pragma_minalign },
    { 0, 0 }
};

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(token_storage_pool, token_storage_pool_handle, 0)
CCM1Q_DATA_ALIAS(symbol_pool, symbol_pool, 0)
CCM1Q_DATA_ALIAS(node_pool, node_pool, 0)
CCM1Q_DATA_ALIAS(type_part_pool, type_part_pool, 0)
CCM1Q_DATA_ALIAS(block_part_pool, block_part_pool, 0)
CCM1Q_DATA_ALIAS(saved_token_pool, saved_token_pool, 0)
CCM1Q_DATA_ALIAS(action_part_pool, action_part_pool, 0)
CCM1Q_DATA_ALIAS(predecessor_pool, predecessor_pool, 0)
CCM1Q_DATA_ALIAS(index_pool, index_pool, 0)
CCM1Q_DATA_ALIAS(loop_pool, loop_pool, 0)
CCM1Q_DATA_ALIAS(member_pool, member_pool, 0)
CCM1Q_DATA_ALIAS(bitmap_pool, bitmap_pool_storage, 0)
CCM1Q_DATA_ALIAS(ccm_owner_pool, ccm_owner_pool, 0)
CCM1Q_DATA_ALIAS(object_reference_pool, object_reference_pool, 0)
CCM1Q_DATA_ALIAS(tail_merge_pool, tail_merge_pool, 0)
CCM1Q_DATA_ALIAS(assignment_pool, assignment_pool, 0)
CCM1Q_DATA_ALIAS(ref_data_default_pool_options, default_pool_options, 0)
CCM1Q_DATA_ALIAS(fixed_virtual_pool_options, fixed_pool_options, 0)
CCM1Q_DATA_ALIAS(str_virtual_space_real_size_in_bytes, text_virtual_space_real_size_in_bytes, 0)
CCM1Q_DATA_ALIAS(str_empty_2, text_storage, 0)
CCM1Q_DATA_ALIAS(str_v_tokens, text_v_tokens_ld, 0)
CCM1Q_DATA_ALIAS(str_v_syms, text_v_syms_ld, 0)
CCM1Q_DATA_ALIAS(str_v_enode, text_v_enode_ld, 0)
CCM1Q_DATA_ALIAS(str_v_typev, text_v_typev_ld, 0)
CCM1Q_DATA_ALIAS(str_v_block, text_v_block_ld, 0)
CCM1Q_DATA_ALIAS(str_v_func, text_v_func_ld, 0)
CCM1Q_DATA_ALIAS(str_v_action, text_v_action_ld, 0)
CCM1Q_DATA_ALIAS(str_v_preds, text_v_preds_ld, 0)
CCM1Q_DATA_ALIAS(str_v_index, text_v_index_ld, 0)
CCM1Q_DATA_ALIAS(str_v_assigns, text_v_assigns_ld, 0)
CCM1Q_DATA_ALIAS(str_v_bvchunk, text_v_bvchunk_ld, 0)
CCM1Q_DATA_ALIAS(str_v_loop, text_v_loop_ld, 0)
CCM1Q_DATA_ALIAS(str_v_members, text_v_members_ld, 0)
CCM1Q_DATA_ALIAS(str_v_objects, text_v_objects_ld, 0)
CCM1Q_DATA_ALIAS(str_v_objrefs, text_v_objrefs_ld, 0)
CCM1Q_DATA_ALIAS(str_v_tmrg, text_v_tmrg_ld, 0)
CCM1Q_DATA_ALIAS(names_to_save, names_to_save, 0)
CCM1Q_DATA_ALIAS(scanned_token, scanned_token, 0)
CCM1Q_DATA_ALIAS(include_stack, include_stack, 0)
CCM1Q_DATA_ALIAS(listing_stack, listing_stack, 0)
CCM1Q_DATA_ALIAS(presumed_name_depth, presumed_name_depth, 0)
CCM1Q_DATA_ALIAS(presumed_file_name, presumed_file_name_storage, 0)
CCM1Q_DATA_ALIAS(source_file_name, source_file_name_storage, 0)
CCM1Q_DATA_ALIAS(srcpath_directory, srcpath_directory, 0)
CCM1Q_DATA_ALIAS(listing_line_offset, listing_line_offset, 0)
CCM1Q_DATA_ALIAS(listing_last_line, listing_last_line, 0)
CCM1Q_DATA_ALIAS(source_listing_stream, source_listing_stream, 0)
CCM1Q_DATA_ALIAS(source_listing_open, source_listing_open, 0)
CCM1Q_DATA_ALIAS(copy_source_spacing, copy_source_spacing, 0)
CCM1Q_DATA_ALIAS(copy_source_comments, copy_source_comments, 0)
CCM1Q_DATA_ALIAS(scanning_header_name, scanning_header_name, 0)
CCM1Q_DATA_ALIAS(pragma_directives, pragma_dispatch_table, 0)
