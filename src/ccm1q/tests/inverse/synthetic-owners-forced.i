/* two ints in one register, their webs disjoint, the first web the second declared's: rule 6 (the first declared) gives
   it the other, rule 5 the rest; the owners given for the ties are honoured (the core's P12_OWNER_CHOICES,
   owners_order_choice; lossy_rules.md: alloc_register_binding 00402c7f loses which variable owns a register's
   statements)
   @expect owners_wrong 0
   @expect owners_forced_notes any */
extern int get(void);
extern void put(int);
void ties(void)
{
    int first_declared, second_declared;
    second_declared = get();
    put(second_declared + 1);
    put(second_declared * 3);
    first_declared = get();
    put(first_declared - 1);
    put(first_declared * 5);
}
