/* a call's argument at a structure member's offset, its pointer type the code does not keep (a variadic push; a
   pointer's conversion to the formal's other pointer type): the member, an array decayed `gr->Name`, another's address
   `&gr->Next` (parse_operator's inverse, print_argument_member; the recorded example, the recorded example)
   @expect push_print any gr->Name|&gr->Next */
struct Rec { unsigned short Rec_ID; unsigned short Rec_Length; char Name[36]; int *Next; };
extern struct Rec *gr;
extern int dump_word(const char *, ...);
extern int dump_ptr(unsigned short *);
void dump(void)
{
    dump_word(gr->Name);
    dump_ptr((unsigned short *) &gr->Next);
}
