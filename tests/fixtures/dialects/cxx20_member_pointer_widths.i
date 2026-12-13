struct Base { int member; };
struct Other { int extra; };
struct Single : Base {};
struct Multiple : Base, Other {};
struct Virtual : virtual Base {};
unsigned long data_widths()
{
    return sizeof(int Single::*) + 100 * sizeof(int Multiple::*)
        + 10000 * sizeof(int Virtual::*);
}
unsigned long function_widths()
{
    return sizeof(int (Single::*)()) + 100 * sizeof(int (Multiple::*)())
        + 10000 * sizeof(int (Virtual::*)());
}
