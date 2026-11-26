#include <stdio.h>
#include "sample.h"

int main(void)
{
    const char message[] = SAMPLE_MESSAGE;

    /* This fixed sample contains only %% and consumes no extra argument. */
    printf(message);
    putchar('\n');
    return 0;
}
