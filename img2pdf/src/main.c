
#include <stdio.h>
#include <stdlib.h>

#include "../include/jpeg_loader.h"
#include "../include/pdf_writer.h"
#include "cli.h"
#include "gui.h"

// int main(int argc, char **argv)
// {
//     if (argc > 1) {
//         return cli_run(argc, argv);
//     } else {
//         return gui_run();
//     }
// }

int main(int argc, char **argv)
{
    // if (argc < 3)
    // {
    //     printf("Usage: %s img1.jpg [img2.jpg ...] output.pdf\n", argv[0]);
    //     return 1;
    // }

    // if (argc > 1)
    // {
    //     return cli_run(argc, argv);
    // }
    // else
    // {
    //     return gui_run();
    // }

    if (argc > 1)
    {
        return cli_run(argc, argv); // CLI mode
    }
    else
    {
        return gui_run(); // GUI mode
    }

    int image_count = argc - 2; // last arg is output PDF
    const char *output_pdf = argv[argc - 1];

    image_t *images = (image_t *)malloc(sizeof(image_t) * image_count);
    if (!images)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    /* Load JPEGs */
    for (int i = 0; i < image_count; i++)
    {
        const char *jpeg_path = argv[i + 1];

        if (load_jpeg(jpeg_path, &images[i]) != 0)
        {
            printf("Failed to load JPEG: %s\n", jpeg_path);

            for (int j = 0; j < i; j++)
            {
                free_image(&images[j]);
            }
            free(images);
            return 1;
        }

        printf("Loaded %s: %ux%u, channels=%u\n",
               jpeg_path,
               images[i].width,
               images[i].height,
               images[i].channels);
    }

    if (write_pdf_multi(output_pdf,
                        (const char **)&argv[1],
                        images,
                        image_count,
                        "Image to PDF",
                        "Flex") != 0)
    {
        printf("Failed to write PDF\n");
    }
    else
    {
        printf("PDF created successfully: %s\n", output_pdf);
    }

    /* Cleanup */
    for (int i = 0; i < image_count; i++)
    {
        free_image(&images[i]);
    }
    free(images);

    return 0;
}
