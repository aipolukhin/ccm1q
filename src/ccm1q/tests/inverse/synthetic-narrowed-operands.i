/* a narrowing cast's operands printed without their own narrowing to its type, `X = (short) (15 + plot_cursor)`
   (parse_operator's inverse, print_narrowed_operands: backend_convert_expression_type narrows a sum through its operands,
   `(short) (15 + (short) plot_cursor)` the same tree; traced: the original compiler trace
   @expect preimage_print X X = (short) (plot_cursor + 15) */
int plot_cursor, X;
void a3(void) { X = (short) (15 + plot_cursor); }
