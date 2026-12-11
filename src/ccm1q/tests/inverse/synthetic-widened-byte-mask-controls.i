/* The unsigned-short byte spelling does not rewrite a signed source.
   @expect register_home Y
   @expect preimage_print b (char) ((int) Y)
 */
extern short recv_signed(void);
extern char b;
extern int n;
void signed_source(void)
{
    register short Y;
    Y = recv_signed();
    b = (char) (int) Y;
    n = Y;
}
