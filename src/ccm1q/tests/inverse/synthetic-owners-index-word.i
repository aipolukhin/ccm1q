/* two shorts one register holds in turn, each read only as a word index `0(A0,Dn.W)` (the recorded example's XD and YD in
   D6): the index's low word alone is read, so the second's definition (a .W move) ends the first's web; read whole, the
   first's definitions reach every later index through the register's upper part and the two are one web
   (owners_index_word)
   @expect owners_wrong 0
   @expect owners_line_notes any */
extern void Sym(int x, int y);
void draw(short xs, short ys, unsigned char n)
{
    short tab[10];
    int i, j;
    short xd, yd;
    for (i = 0; i < 10; i++)
        tab[i] = i * 7;
    xd = xs;
    for (j = 0; j < n; j++) {
        for (i = 0; i < 9; i++)
            Sym(tab[i] + xd, ys);
        xd += 100;
    }
    yd = ys;
    for (j = 0; j < n; j++) {
        for (i = 0; i < 9; i++)
            Sym(xs, -tab[i] + yd);
        yd += -100;
    }
}
