#include <stdio.h>
#include <string.h>

int main(void)
{
    const char text[] = "Tien do";
    int count = -1;

    /* Model the count with a normal assignment to an owned local variable. */
    printf("Truoc: %d\n", count);
    count = (int)strlen(text);
    printf("Sau: %d\n", count);
    return 0;
}
