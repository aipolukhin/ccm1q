/* a string literal's control bytes by decode_string_char 00492a00's letters (\r \n \t: the escape's spelling the lexer's
   alone, the byte one), '?' after '?' escaped only before a trigraph's third character (parse_postfix_expression's
   inverse, print_string_escapes; the recorded example's "\r\n/\tNote: ...")
   @expect preimage_print gp gp = "ok\r\n\tdone??" */
char *gp;
void string_store(void)
{
    gp = "ok\r\n\tdone??";
}
