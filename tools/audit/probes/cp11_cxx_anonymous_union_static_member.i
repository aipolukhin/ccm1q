struct C { static union { int word; long wide; }; };
int use(C *p) { return p->word; }
