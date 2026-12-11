/* declared variables' registers between actions: an assignment to a register home ends its action
   (inv_split_calls_emissions, test_real_declared_split.c) */
struct LH { int a; int b; short kind; struct LH *next; };
struct SH { char pad[0xAC]; struct LH *first; };
extern struct LH *RNEXTL;
extern struct SH HSurvey;
extern int x, y, arr[10];
extern int use(int);
int f(void)
{
    struct LH *RLH;
    RNEXTL = RLH = HSurvey.first;
    if (RLH->kind > 3) return use(RLH->a);
    return RLH->b;
}
int g(void)
{
    struct LH *RLH;
    RLH = HSurvey.first;
    RNEXTL = RLH;
    if (RLH->kind > 3) return use(RLH->a);
    return RLH->b;
}
int f1(void)
{
    struct LH *RLH;
    RLH = (struct LH *)((char *)HSurvey.first + HSurvey.first->b);
    x = RLH->a + RLH->b;
    RLH = RLH->next;
    y = RLH->a;
    RLH = (struct LH *)((char *)RLH + RLH->b);
    return use(RLH->kind);
}
int f2(int n)
{
    int i, j;
    i = arr[n];
    j = i * 3 + arr[i];
    i = arr[i] + i;
    x = i;
    y = j;
    return use(i + j);
}
