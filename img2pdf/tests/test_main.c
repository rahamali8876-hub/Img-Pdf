// test_img2pdf/test_main.c

#include <stdio.h>
#include <stdlib.h>

int test_img2pdf(void);

int main(void)
{
    int failed = 0;

    failed |= test_img2pdf();

    if (failed)
    {
        printf("❌ TESTS FAILED\n");
        return 1;
    }

    printf("✅ ALL TESTS PASSED\n");
    return 0;
}
