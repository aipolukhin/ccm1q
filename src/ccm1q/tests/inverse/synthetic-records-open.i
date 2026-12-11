/* the lossy reading RECORDS_OPEN (alloc_register_binding 00402c7f, rule 5's premise off): SDS debug records's record of a
   variable whose web the code no longer shows (the recorded example's position_2 in D5) owns none of its register's webs;
   here an unreferenced local given as a further record of a's register: its webs stay a's
   @expect owners_records_open 1 */
extern void g(int);
extern int h(void);
void records_open(void)
{
    int a;
    int b;
    a = h();
    g(a);
    a = h() + 1;
    g(a);
}
