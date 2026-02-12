// img2pdf/src/engine/test_img2pdf.c

#include <stdio.h>
#include "img2pdf/img2pdf.h"

#define ASSERT(cond)                                                 \
    do                                                               \
    {                                                                \
        if (!(cond))                                                 \
        {                                                            \
            printf("Assertion failed: %s:%d\n", __FILE__, __LINE__); \
            return 1;                                                \
        }                                                            \
    } while (0)

int test_img2pdf(void)
{
    img2pdf_ctx *ctx = img2pdf_create();
    ASSERT(ctx != NULL);

    ASSERT(img2pdf_set_title(ctx, "Test PDF") == IMG2PDF_OK);
    ASSERT(img2pdf_set_author(ctx, "Unit Test") == IMG2PDF_OK);

    printf("Adding test1.jpg\n");
    ASSERT(img2pdf_add_image(ctx, "tests/assets/test.jpg") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/test1.jpg") == IMG2PDF_OK);

    printf("Adding test2.jpg\n");
    ASSERT(img2pdf_add_image(ctx, "tests/assets/test2.jpg") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/test3.jpg") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/test4.jpg") == IMG2PDF_OK);

    printf("Adding test6.png\n");
    ASSERT(img2pdf_add_image(ctx, "tests/assets/test6.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/1.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/2.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/3.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/4.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/5.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/6.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/7.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/8.png") == IMG2PDF_OK);
    ASSERT(img2pdf_add_image(ctx, "tests/assets/9.png") == IMG2PDF_OK);

    ASSERT(img2pdf_write(ctx, "build/test_output.pdf") == IMG2PDF_OK);

    img2pdf_destroy(ctx);
    return 0;
}
