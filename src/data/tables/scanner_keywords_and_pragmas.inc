/* Keyword spellings, pragma arguments and scanner messages. */

/* The final entry ends the scan without an extra length parameter. */
static ScannerKeyword keyword_storage[] CCM1Q_DATA_AT(keyword_storage) = {
    { ref_keyword_auto, TOKEN_KEYWORD_AUTO, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_break, TOKEN_KEYWORD_BREAK, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_case, TOKEN_KEYWORD_CASE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_char, TOKEN_KEYWORD_CHAR, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_const, TOKEN_KEYWORD_CONST, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_continue, TOKEN_KEYWORD_CONTINUE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_default, TOKEN_KEYWORD_DEFAULT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_do, TOKEN_KEYWORD_DO, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_double, TOKEN_KEYWORD_DOUBLE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_else, TOKEN_KEYWORD_ELSE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_enum, TOKEN_KEYWORD_ENUM, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_extern, TOKEN_KEYWORD_EXTERN, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_float, TOKEN_KEYWORD_FLOAT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_for, TOKEN_KEYWORD_FOR, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_goto, TOKEN_KEYWORD_GOTO, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_if, TOKEN_KEYWORD_IF, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_int, TOKEN_KEYWORD_INT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_long, TOKEN_KEYWORD_LONG, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_register, TOKEN_KEYWORD_REGISTER, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_return, TOKEN_KEYWORD_RETURN, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_short, TOKEN_KEYWORD_SHORT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_signed, TOKEN_KEYWORD_SIGNED, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_sizeof, TOKEN_KEYWORD_SIZEOF, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_static, TOKEN_KEYWORD_STATIC, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_struct, TOKEN_KEYWORD_STRUCT, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_switch, TOKEN_KEYWORD_SWITCH, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_typedef, TOKEN_KEYWORD_TYPEDEF, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_union, TOKEN_KEYWORD_UNION, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_unsigned, TOKEN_KEYWORD_UNSIGNED, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_void, TOKEN_KEYWORD_VOID, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_volatile, TOKEN_KEYWORD_VOLATILE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_while, TOKEN_KEYWORD_WHILE, KEYWORD_STANDARD_C, 0 },
    { ref_keyword_asm, TOKEN_KEYWORD_ASM, KEYWORD_C_EXTENSION | KEYWORD_CXX, 0 },
    { ref_keyword_catch, TOKEN_KEYWORD_CATCH, KEYWORD_CXX, 0 },
    { ref_keyword_class, TOKEN_KEYWORD_CLASS, KEYWORD_CXX, 0 },
    { ref_keyword_delete, TOKEN_KEYWORD_DELETE, KEYWORD_CXX, 0 },
    { ref_keyword_friend, TOKEN_KEYWORD_FRIEND, KEYWORD_CXX, 0 },
    { ref_keyword_inline, TOKEN_KEYWORD_INLINE, KEYWORD_CXX, 0 },
    { ref_keyword_new, TOKEN_KEYWORD_NEW, KEYWORD_CXX, 0 },
    { ref_keyword_operator, TOKEN_KEYWORD_OPERATOR, KEYWORD_CXX, 0 },
    { ref_keyword_private, TOKEN_KEYWORD_PRIVATE, KEYWORD_CXX, 0 },
    { ref_keyword_protected, TOKEN_KEYWORD_PROTECTED, KEYWORD_CXX, 0 },
    { ref_keyword_public, TOKEN_KEYWORD_PUBLIC, KEYWORD_CXX, 0 },
    { ref_keyword_template, TOKEN_KEYWORD_TEMPLATE, KEYWORD_CXX, 0 },
    { ref_keyword_this, TOKEN_KEYWORD_THIS, KEYWORD_CXX, 0 },
    { ref_keyword_throw, TOKEN_KEYWORD_THROW, KEYWORD_CXX, 0 },
    { ref_keyword_try, TOKEN_KEYWORD_TRY, KEYWORD_CXX, 0 },
    { ref_keyword_virtual, TOKEN_KEYWORD_VIRTUAL, KEYWORD_CXX, 0 },
    { 0, TOKEN_NONE, 0, 0 },
};
static char pragma_spelling_srcpath[8] CCM1Q_DATA_AT(pragma_spelling_srcpath) = "srcpath";
static char pragma_spelling_srcfile[8] CCM1Q_DATA_AT(pragma_spelling_srcfile) = "srcfile";
static char pragma_spelling_srcdiff[8] CCM1Q_DATA_AT(pragma_spelling_srcdiff) = "srcdiff";
static char pragma_spelling_interrupt[12] CCM1Q_DATA_AT(pragma_spelling_interrupt) = "interrupt";
static char pragma_spelling_maxalign[12] CCM1Q_DATA_AT(pragma_spelling_maxalign) = "maxalign";
static char pragma_spelling_noreturn[12] CCM1Q_DATA_AT(pragma_spelling_noreturn) = "noreturn";
static char pragma_spelling_region[8] CCM1Q_DATA_AT(pragma_spelling_region) = "region";
static char pragma_spelling_function[12] CCM1Q_DATA_AT(pragma_spelling_function) = "function";
static char pragma_spelling_stack_cleanup[16] CCM1Q_DATA_AT(pragma_spelling_stack_cleanup) = "stack_cleanup";
static char pragma_spelling_switch[8] CCM1Q_DATA_AT(pragma_spelling_switch) = "switch";
static char pragma_spelling_asm_symbols[12] CCM1Q_DATA_AT(pragma_spelling_asm_symbols) = "asm_symbols";
static char pragma_spelling_minalign[12] CCM1Q_DATA_AT(pragma_spelling_minalign) = "minalign";
static char keyword_spelling_auto[8] CCM1Q_DATA_AT(keyword_spelling_auto) = "auto";
static char keyword_spelling_break[8] CCM1Q_DATA_AT(keyword_spelling_break) = "break";
static char keyword_spelling_case[8] CCM1Q_DATA_AT(keyword_spelling_case) = "case";
static char keyword_spelling_char[8] CCM1Q_DATA_AT(keyword_spelling_char) = "char";
static char keyword_spelling_const[8] CCM1Q_DATA_AT(keyword_spelling_const) = "const";
static char keyword_spelling_continue[12] CCM1Q_DATA_AT(keyword_spelling_continue) = "continue";
static char keyword_spelling_default[8] CCM1Q_DATA_AT(keyword_spelling_default) = "default";
static char keyword_spelling_do[4] CCM1Q_DATA_AT(keyword_spelling_do) = "do";
static char keyword_spelling_double[8] CCM1Q_DATA_AT(keyword_spelling_double) = "double";
static char keyword_spelling_else[8] CCM1Q_DATA_AT(keyword_spelling_else) = "else";
static char keyword_spelling_enum[8] CCM1Q_DATA_AT(keyword_spelling_enum) = "enum";
static char keyword_spelling_extern[8] CCM1Q_DATA_AT(keyword_spelling_extern) = "extern";
static char keyword_spelling_float[8] CCM1Q_DATA_AT(keyword_spelling_float) = "float";
static char keyword_spelling_for[4] CCM1Q_DATA_AT(keyword_spelling_for) = "for";
static char keyword_spelling_goto[8] CCM1Q_DATA_AT(keyword_spelling_goto) = "goto";
static char keyword_spelling_if[4] CCM1Q_DATA_AT(keyword_spelling_if) = "if";
static char keyword_spelling_int[4] CCM1Q_DATA_AT(keyword_spelling_int) = "int";
static char keyword_spelling_long[8] CCM1Q_DATA_AT(keyword_spelling_long) = "long";
static char keyword_spelling_register[12] CCM1Q_DATA_AT(keyword_spelling_register) = "register";
static char keyword_spelling_return[8] CCM1Q_DATA_AT(keyword_spelling_return) = "return";
static char keyword_spelling_short[8] CCM1Q_DATA_AT(keyword_spelling_short) = "short";
static char keyword_spelling_signed[8] CCM1Q_DATA_AT(keyword_spelling_signed) = "signed";
static char keyword_spelling_sizeof[8] CCM1Q_DATA_AT(keyword_spelling_sizeof) = "sizeof";
static char keyword_spelling_static[8] CCM1Q_DATA_AT(keyword_spelling_static) = "static";
static char keyword_spelling_struct[8] CCM1Q_DATA_AT(keyword_spelling_struct) = "struct";
static char keyword_spelling_switch[8] CCM1Q_DATA_AT(keyword_spelling_switch) = "switch";
static char keyword_spelling_typedef[8] CCM1Q_DATA_AT(keyword_spelling_typedef) = "typedef";
static char keyword_spelling_union[8] CCM1Q_DATA_AT(keyword_spelling_union) = "union";
static char keyword_spelling_unsigned[12] CCM1Q_DATA_AT(keyword_spelling_unsigned) = "unsigned";
static char keyword_spelling_void[8] CCM1Q_DATA_AT(keyword_spelling_void) = "void";
static char keyword_spelling_volatile[12] CCM1Q_DATA_AT(keyword_spelling_volatile) = "volatile";
static char keyword_spelling_while[8] CCM1Q_DATA_AT(keyword_spelling_while) = "while";
static char keyword_spelling_asm[4] CCM1Q_DATA_AT(keyword_spelling_asm) = "asm";
static char keyword_spelling_catch[8] CCM1Q_DATA_AT(keyword_spelling_catch) = "catch";
static char keyword_spelling_class[8] CCM1Q_DATA_AT(keyword_spelling_class) = "class";
static char keyword_spelling_delete[8] CCM1Q_DATA_AT(keyword_spelling_delete) = "delete";
static char keyword_spelling_friend[8] CCM1Q_DATA_AT(keyword_spelling_friend) = "friend";
static char keyword_spelling_inline[8] CCM1Q_DATA_AT(keyword_spelling_inline) = "inline";
static char keyword_spelling_new[4] CCM1Q_DATA_AT(keyword_spelling_new) = "new";
static char keyword_spelling_operator[12] CCM1Q_DATA_AT(keyword_spelling_operator) = "operator";
static char keyword_spelling_private[8] CCM1Q_DATA_AT(keyword_spelling_private) = "private";
static char keyword_spelling_protected[12] CCM1Q_DATA_AT(keyword_spelling_protected) = "protected";
static char keyword_spelling_public[8] CCM1Q_DATA_AT(keyword_spelling_public) = "public";
static char keyword_spelling_template[12] CCM1Q_DATA_AT(keyword_spelling_template) = "template";
static char keyword_spelling_this[8] CCM1Q_DATA_AT(keyword_spelling_this) = "this";
static char keyword_spelling_throw[8] CCM1Q_DATA_AT(keyword_spelling_throw) = "throw";
static char keyword_spelling_try[4] CCM1Q_DATA_AT(keyword_spelling_try) = "try";
static char keyword_spelling_virtual[8] CCM1Q_DATA_AT(keyword_spelling_virtual) = "virtual";
static char text_pragma[8] CCM1Q_DATA_AT(text_pragma) = "pragma";
static char line_directive_keyword[8] CCM1Q_DATA_AT(line_directive_keyword) = "line";
static char text_ignored_pragma[16] CCM1Q_DATA_AT(text_ignored_pragma) = "\nignored pragma";
static char text_filename_too_long[20] CCM1Q_DATA_AT(text_filename_too_long) = "filename too long";
static char text_invalid_line_directive[24] CCM1Q_DATA_AT(text_invalid_line_directive) = "Invalid #line directive";
static char text_ungettok[12] CCM1Q_DATA_AT(text_ungettok) = "ungettok";
static char text_took_lu_milliseconds[28] CCM1Q_DATA_AT(text_took_lu_milliseconds) = " - took %lu milliseconds\n";
static char text_vptr[8] CCM1Q_DATA_AT(text_vptr) = ":vptr";
static char text_ivbp[8] CCM1Q_DATA_AT(text_ivbp) = ":ivbp";
static char text_vbst[8] CCM1Q_DATA_AT(text_vbst) = ":vbst";
static char text_vbas[8] CCM1Q_DATA_AT(text_vbas) = ":vbas";
static char text_vboa[8] CCM1Q_DATA_AT(text_vboa) = ":vboa";
static char text_vtbl[8] CCM1Q_DATA_AT(text_vtbl) = ":vtbl";
static char text_ctor[8] CCM1Q_DATA_AT(text_ctor) = ":ctor";
static char text_dtor[8] CCM1Q_DATA_AT(text_dtor) = ":dtor";
static char text_s_specified_as_base_class_mor[48] CCM1Q_DATA_AT(text_s_specified_as_base_class_mor) = "'%s' specified as base class more than once";

/* Link names for this group of tables and state. */
CCM1Q_DATA_ALIAS(keyword_table, keyword_storage, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_srcpath, pragma_spelling_srcpath, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_srcfile, pragma_spelling_srcfile, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_srcdiff, pragma_spelling_srcdiff, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_interrupt, pragma_spelling_interrupt, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_maxalign, pragma_spelling_maxalign, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_noreturn, pragma_spelling_noreturn, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_region, pragma_spelling_region, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_function, pragma_spelling_function, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_stack_cleanup, pragma_spelling_stack_cleanup, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_switch, pragma_spelling_switch, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_asm_symbols, pragma_spelling_asm_symbols, 0)
CCM1Q_DATA_ALIAS(ref_pragma_spelling_minalign, pragma_spelling_minalign, 0)
CCM1Q_DATA_ALIAS(ref_keyword_auto, keyword_spelling_auto, 0)
CCM1Q_DATA_ALIAS(ref_keyword_break, keyword_spelling_break, 0)
CCM1Q_DATA_ALIAS(ref_keyword_case, keyword_spelling_case, 0)
CCM1Q_DATA_ALIAS(ref_keyword_char, keyword_spelling_char, 0)
CCM1Q_DATA_ALIAS(ref_keyword_const, keyword_spelling_const, 0)
CCM1Q_DATA_ALIAS(ref_keyword_continue, keyword_spelling_continue, 0)
CCM1Q_DATA_ALIAS(ref_keyword_default, keyword_spelling_default, 0)
CCM1Q_DATA_ALIAS(ref_keyword_do, keyword_spelling_do, 0)
CCM1Q_DATA_ALIAS(ref_keyword_double, keyword_spelling_double, 0)
CCM1Q_DATA_ALIAS(ref_keyword_else, keyword_spelling_else, 0)
CCM1Q_DATA_ALIAS(ref_keyword_enum, keyword_spelling_enum, 0)
CCM1Q_DATA_ALIAS(ref_keyword_extern, keyword_spelling_extern, 0)
CCM1Q_DATA_ALIAS(ref_keyword_float, keyword_spelling_float, 0)
CCM1Q_DATA_ALIAS(ref_keyword_for, keyword_spelling_for, 0)
CCM1Q_DATA_ALIAS(ref_keyword_goto, keyword_spelling_goto, 0)
CCM1Q_DATA_ALIAS(ref_keyword_if, keyword_spelling_if, 0)
CCM1Q_DATA_ALIAS(ref_keyword_int, keyword_spelling_int, 0)
CCM1Q_DATA_ALIAS(ref_keyword_long, keyword_spelling_long, 0)
CCM1Q_DATA_ALIAS(ref_keyword_register, keyword_spelling_register, 0)
CCM1Q_DATA_ALIAS(ref_keyword_return, keyword_spelling_return, 0)
CCM1Q_DATA_ALIAS(ref_keyword_short, keyword_spelling_short, 0)
CCM1Q_DATA_ALIAS(ref_keyword_signed, keyword_spelling_signed, 0)
CCM1Q_DATA_ALIAS(ref_keyword_sizeof, keyword_spelling_sizeof, 0)
CCM1Q_DATA_ALIAS(ref_keyword_static, keyword_spelling_static, 0)
CCM1Q_DATA_ALIAS(ref_keyword_struct, keyword_spelling_struct, 0)
CCM1Q_DATA_ALIAS(ref_keyword_switch, keyword_spelling_switch, 0)
CCM1Q_DATA_ALIAS(ref_keyword_typedef, keyword_spelling_typedef, 0)
CCM1Q_DATA_ALIAS(ref_keyword_union, keyword_spelling_union, 0)
CCM1Q_DATA_ALIAS(ref_keyword_unsigned, keyword_spelling_unsigned, 0)
CCM1Q_DATA_ALIAS(ref_keyword_void, keyword_spelling_void, 0)
CCM1Q_DATA_ALIAS(ref_keyword_volatile, keyword_spelling_volatile, 0)
CCM1Q_DATA_ALIAS(ref_keyword_while, keyword_spelling_while, 0)
CCM1Q_DATA_ALIAS(ref_keyword_asm, keyword_spelling_asm, 0)
CCM1Q_DATA_ALIAS(ref_keyword_catch, keyword_spelling_catch, 0)
CCM1Q_DATA_ALIAS(ref_keyword_class, keyword_spelling_class, 0)
CCM1Q_DATA_ALIAS(ref_keyword_delete, keyword_spelling_delete, 0)
CCM1Q_DATA_ALIAS(ref_keyword_friend, keyword_spelling_friend, 0)
CCM1Q_DATA_ALIAS(ref_keyword_inline, keyword_spelling_inline, 0)
CCM1Q_DATA_ALIAS(ref_keyword_new, keyword_spelling_new, 0)
CCM1Q_DATA_ALIAS(ref_keyword_operator, keyword_spelling_operator, 0)
CCM1Q_DATA_ALIAS(ref_keyword_private, keyword_spelling_private, 0)
CCM1Q_DATA_ALIAS(ref_keyword_protected, keyword_spelling_protected, 0)
CCM1Q_DATA_ALIAS(ref_keyword_public, keyword_spelling_public, 0)
CCM1Q_DATA_ALIAS(ref_keyword_template, keyword_spelling_template, 0)
CCM1Q_DATA_ALIAS(ref_keyword_this, keyword_spelling_this, 0)
CCM1Q_DATA_ALIAS(ref_keyword_throw, keyword_spelling_throw, 0)
CCM1Q_DATA_ALIAS(ref_keyword_try, keyword_spelling_try, 0)
CCM1Q_DATA_ALIAS(ref_keyword_virtual, keyword_spelling_virtual, 0)
CCM1Q_DATA_ALIAS(str_pragma, text_pragma, 0)
CCM1Q_DATA_ALIAS(line_directive_keyword, line_directive_keyword, 0)
CCM1Q_DATA_ALIAS(ignored_pragma_message, text_ignored_pragma, 0)
CCM1Q_DATA_ALIAS(str_filename_too_long, text_filename_too_long, 0)
CCM1Q_DATA_ALIAS(str_invalid_line_directive, text_invalid_line_directive, 0)
CCM1Q_DATA_ALIAS(str_ungettok, text_ungettok, 0)
CCM1Q_DATA_ALIAS(str_vptr, text_vptr, 0)
CCM1Q_DATA_ALIAS(str_ivbp, text_ivbp, 0)
CCM1Q_DATA_ALIAS(str_vbst, text_vbst, 0)
CCM1Q_DATA_ALIAS(str_vbas, text_vbas, 0)
CCM1Q_DATA_ALIAS(str_vboa, text_vboa, 0)
CCM1Q_DATA_ALIAS(str_vtbl, text_vtbl, 0)
CCM1Q_DATA_ALIAS(str_ctor, text_ctor, 0)
CCM1Q_DATA_ALIAS(str_dtor, text_dtor, 0)
CCM1Q_DATA_ALIAS(str_specified_as_base_class_mor, text_s_specified_as_base_class_mor, 0)
