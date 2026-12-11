/* rule 0 under the lossy reading RECORDS_OPEN (alloc_register_binding 00402c7f): opt_freq caches 0xEA60 in D6
   (`; D6 <- (temp 2) = 0xEA60 (Loading)`) and x takes D6 after the loop; with a further record of D6 (the unreferenced
   u, as SDS debug records's block records outnumber the webs: the recorded example's seven x1 / x2 records in D6 / D3) rule 5's
   count would give the temporary's web a record; under the reading a record need not own a web and the web stays the
   temporary's (switch owners_records_open_temporary)
   @expect owners_records_open_temporary 1 */
extern int TX, TY;
extern void g(int);
void temp_open(void)
{
    int i;
    int u;
    for (i = 0; i < 10; i++)
    {
        if (TX >= 60000) g(1);
        if (TY >= 60000) g(2);
        if (TX >= 33268) g(3);
        if (TY >= 33268) g(4);
    }
    {
        int x, y;
        x = TX;
        y = TY;
        g(x);
        g(y);
        g(x - y);
    }
}
