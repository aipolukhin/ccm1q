#pragma interrupt()
void isr_args(int a) { (void)a; }
#pragma interrupt()
int isr_value(void) { return 1; }
