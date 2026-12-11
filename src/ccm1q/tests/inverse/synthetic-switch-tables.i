extern void a(void), b(void), c(void), d(void), e(void), f(void), g(void), h(void);
unsigned char uc;
short ss;
int ii;
void sparse11(void)
{
  switch ( uc )
  {
    case 0x2C: a(); break;
    case 0x4A: b(); break;
    case 0x3E: c(); break;
    case 0x22: d(); break;
    case 0x0B: e(); break;
    case 0x13: f(); break;
    case 0x50: g(); break;
    case 0x61: h(); break;
    case 0x77: a(); break;
    case 0x05: b(); break;
    case 0x40: c(); break;
  }
}
void dense8(void)
{
  switch ( uc )
  {
    case 0: a(); break; case 1: b(); break; case 2: c(); break; case 3: d(); break;
    case 4: e(); break; case 5: f(); break; case 6: g(); break; case 7: h(); break;
  }
}
void sparse_short(void)
{
  switch ( ss )
  {
    case 100: a(); break; case 300: b(); break; case 700: c(); break; case 1500: d(); break;
    case 3100: e(); break; case 6300: f(); break; case 12700: g(); break; case -5: h(); break;
    case -900: a(); break; case 9: b(); break;
  }
}
void sparse_int(void)
{
  switch ( ii )
  {
    case 100000: a(); break; case 3: b(); break; case 70: c(); break; case 1500: d(); break;
    case 31000: e(); break; case 630000: f(); break; case 12: g(); break; case -5: h(); break;
    case -900: a(); break; case 9: b(); break; default: c();
  }
}
