/* the recorded example's shape: temp a variable in a register (read elsewhere too), the loop's test assigning the bound it compares:
   `i < (temp = XSize * YSize)`; f the nested assignment, g the comma
   @expect nested_assignment 1
*/
void out(char c);
char *Img;
int k;
void f(unsigned char XSize, unsigned char YSize, unsigned char h)
{
    int i;
    int temp;
    if (h) {
        for (i = 0; i < YSize; i++) {
            temp = XSize * i - 1;
            out(Img[temp]);
        }
        return;
    }
    i = 0;
    while (i < (temp = XSize * YSize)) {
        out(Img[i]);
        i++;
    }
}
void g(unsigned char XSize, unsigned char YSize, unsigned char h)
{
    int i;
    int temp;
    if (h) {
        for (i = 0; i < YSize; i++) {
            temp = XSize * i - 1;
            out(Img[temp]);
        }
        return;
    }
    i = 0;
    while (temp = XSize * YSize, i < temp) {
        out(Img[i]);
        i++;
    }
}
