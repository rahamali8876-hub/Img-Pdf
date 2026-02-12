
#include <stdio.h>
#include <stdlib.h>

#include "cli/cli.h"
#include "internal/jpeg_loader.h"

#include "internal/pdf_writer.h"

int cli_run(int argc, char **argv)
{
    if (argc < 3)
    {
        printf("Usage: %s img1.jpg [img2.jpg ...] output.pdf\n", argv[0]);
        return 1;
    }

    int image_count = argc - 2;
    const char *output_pdf = argv[argc - 1];

    image_t *images = malloc(sizeof(image_t) * image_count);
    if (!images)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    for (int i = 0; i < image_count; i++)
    {
        if (load_jpeg(argv[i + 1], &images[i]) != 0)
        {
            printf("Failed to load %s\n", argv[i + 1]);
            for (int j = 0; j < i; j++)
                free_image(&images[j]);
            free(images);
            return 1;
        }
    }

    int rc = write_pdf_multi(
        output_pdf,
        (const char **)&argv[1],
        images,
        image_count,
        "Image to PDF",
        "Flex");

    for (int i = 0; i < image_count; i++)
        free_image(&images[i]);
    free(images);

    if (rc != 0)
    {
        printf("PDF creation failed\n");
        return 1;
    }

    printf("PDF created successfully: %s\n", output_pdf);
    return 0;
}
