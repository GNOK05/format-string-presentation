#include <stdio.h>
#include "sample.h"

int main(void)
{
    const char message[] = SAMPLE_MESSAGE;
    printf("Thong bao: %s | Diem: %d\n", message, 8);
    return 0;
}
