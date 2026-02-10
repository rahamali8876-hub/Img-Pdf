
// #include <stdio.h>
// #include <stdlib.h>

// #include "../include/pdf_writer.h"

// #define MAX_OBJECTS 512

// int write_pdf_multi(const char *out_path,
//                     const char **jpeg_paths,
//                     image_t *images,
//                     int image_count)
// {
//     FILE *pdf = fopen(out_path, "wb");
//     if (!pdf)
//         return -1;

//     long offsets[MAX_OBJECTS];
//     int obj = 1;

//     /* PDF header */
//     fprintf(pdf, "%%PDF-1.4\n");

//     /* 1. Catalog */
//     offsets[obj] = ftell(pdf);
//     fprintf(pdf,
//             "%d 0 obj\n"
//             "<< /Type /Catalog /Pages 2 0 R >>\n"
//             "endobj\n",
//             obj++);

//     /* 2. Pages (Kids filled later conceptually) */
//     offsets[obj] = ftell(pdf);
//     fprintf(pdf,
//             "%d 0 obj\n"
//             "<< /Type /Pages /Count %d /Kids [",
//             obj++, image_count);

//     int first_page_obj = 3;
//     for (int i = 0; i < image_count; i++)
//     {
//         fprintf(pdf, "%d 0 R ", first_page_obj + i * 3);
//     }
//     fprintf(pdf, "] >>\nendobj\n");

//     /* Per-image objects */
//     for (int i = 0; i < image_count; i++)
//     {

//         int content_obj = 4 + i * 3;
//         int image_obj = 5 + i * 3;

//         /* Page */
//         offsets[obj] = ftell(pdf);
//         fprintf(pdf,
//                 "%d 0 obj\n"
//                 "<< /Type /Page /Parent 2 0 R\n"
//                 "   /MediaBox [0 0 %u %u]\n"
//                 "   /Contents %d 0 R\n"
//                 "   /Resources << /XObject << /Im0 %d 0 R >> >>\n"
//                 ">>\n"
//                 "endobj\n",
//                 obj++, images[i].width, images[i].height,
//                 content_obj, image_obj);

//         /* Content stream */
//         char content[128];
//         int content_len = snprintf(
//             content, sizeof(content),
//             "q\n%u 0 0 %u 0 0 cm\n/Im0 Do\nQ\n",
//             images[i].width, images[i].height);

//         offsets[obj] = ftell(pdf);
//         fprintf(pdf,
//                 "%d 0 obj\n"
//                 "<< /Length %d >>\n"
//                 "stream\n"
//                 "%s"
//                 "endstream\n"
//                 "endobj\n",
//                 obj++, content_len, content);

//         /* Image object */
//         FILE *jpg = fopen(jpeg_paths[i], "rb");
//         if (!jpg)
//         {
//             fclose(pdf);
//             return -2;
//         }

//         fseek(jpg, 0, SEEK_END);
//         long jpg_size = ftell(jpg);
//         rewind(jpg);

//         offsets[obj] = ftell(pdf);
//         fprintf(pdf,
//                 "%d 0 obj\n"
//                 "<< /Type /XObject\n"
//                 "   /Subtype /Image\n"
//                 "   /Width %u\n"
//                 "   /Height %u\n"
//                 "   /ColorSpace /DeviceRGB\n"
//                 "   /BitsPerComponent 8\n"
//                 "   /Filter /DCTDecode\n"
//                 "   /Length %ld >>\n"
//                 "stream\n",
//                 obj++, images[i].width, images[i].height, jpg_size);

//         char buf[4096];
//         size_t n;
//         while ((n = fread(buf, 1, sizeof(buf), jpg)) > 0)
//         {
//             fwrite(buf, 1, n, pdf);
//         }

//         fprintf(pdf, "\nendstream\nendobj\n");
//         fclose(jpg);
//     }

//     /* XREF */
//     long xref_pos = ftell(pdf);
//     fprintf(pdf, "xref\n0 %d\n", obj);
//     fprintf(pdf, "0000000000 65535 f \n");

//     for (int i = 1; i < obj; i++)
//     {
//         fprintf(pdf, "%010ld 00000 n \n", offsets[i]);
//     }

//     /* Trailer */
//     fprintf(pdf,
//             "trailer\n"
//             "<< /Size %d /Root 1 0 R >>\n"
//             "startxref\n"
//             "%ld\n"
//             "%%%%EOF\n",
//             obj, xref_pos);

//     fclose(pdf);
//     return 0;
// }



#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "../include/pdf_writer.h"

#define MAX_OBJECTS 512

/* Write current time in PDF date format */
static void pdf_date(char *buf, size_t size)
{
    time_t now = time(NULL);
    struct tm *t = localtime(&now);

    snprintf(buf, size,
             "D:%04d%02d%02d%02d%02d%02d",
             t->tm_year + 1900,
             t->tm_mon + 1,
             t->tm_mday,
             t->tm_hour,
             t->tm_min,
             t->tm_sec);
}

int write_pdf_multi(const char *out_path,
                    const char **jpeg_paths,
                    image_t *images,
                    int image_count,
                    const char *title,
                    const char *author)
{
    FILE *pdf = fopen(out_path, "wb");
    if (!pdf) return -1;

    long offsets[MAX_OBJECTS];
    int obj = 1;

    /* PDF header */
    fprintf(pdf, "%%PDF-1.4\n");

    /* 1. Catalog */
    offsets[obj] = ftell(pdf);
    fprintf(pdf,
        "%d 0 obj\n"
        "<< /Type /Catalog /Pages 2 0 R >>\n"
        "endobj\n",
        obj++);

    /* 2. Pages */
    offsets[obj] = ftell(pdf);
    fprintf(pdf,
        "%d 0 obj\n"
        "<< /Type /Pages /Count %d /Kids [",
        obj++, image_count);

    for (int i = 0; i < image_count; i++) {
        fprintf(pdf, "%d 0 R ", 3 + i * 3);
    }
    fprintf(pdf, "] >>\nendobj\n");

    /* Page + content + image objects */
    for (int i = 0; i < image_count; i++) {

        int content_obj = 4 + i * 3;
        int image_obj   = 5 + i * 3;

        /* Page */
        offsets[obj] = ftell(pdf);
        fprintf(pdf,
            "%d 0 obj\n"
            "<< /Type /Page /Parent 2 0 R\n"
            "   /MediaBox [0 0 %u %u]\n"
            "   /Contents %d 0 R\n"
            "   /Resources << /XObject << /Im0 %d 0 R >> >>\n"
            ">>\n"
            "endobj\n",
            obj++, images[i].width, images[i].height,
            content_obj, image_obj);

        /* Content stream */
        char content[128];
        int content_len = snprintf(
            content, sizeof(content),
            "q\n%u 0 0 %u 0 0 cm\n/Im0 Do\nQ\n",
            images[i].width, images[i].height);

        offsets[obj] = ftell(pdf);
        fprintf(pdf,
            "%d 0 obj\n"
            "<< /Length %d >>\n"
            "stream\n"
            "%s"
            "endstream\n"
            "endobj\n",
            obj++, content_len, content);

        /* Image object */
        FILE *jpg = fopen(jpeg_paths[i], "rb");
        if (!jpg) {
            fclose(pdf);
            return -2;
        }

        fseek(jpg, 0, SEEK_END);
        long jpg_size = ftell(jpg);
        rewind(jpg);

        offsets[obj] = ftell(pdf);
        fprintf(pdf,
            "%d 0 obj\n"
            "<< /Type /XObject\n"
            "   /Subtype /Image\n"
            "   /Width %u\n"
            "   /Height %u\n"
            "   /ColorSpace /DeviceRGB\n"
            "   /BitsPerComponent 8\n"
            "   /Filter /DCTDecode\n"
            "   /Length %ld >>\n"
            "stream\n",
            obj++, images[i].width, images[i].height, jpg_size);

        char buf[4096];
        size_t n;
        while ((n = fread(buf, 1, sizeof(buf), jpg)) > 0) {
            fwrite(buf, 1, n, pdf);
        }

        fprintf(pdf, "\nendstream\nendobj\n");
        fclose(jpg);
    }

    /* Info (metadata) object */
    char date[64];
    pdf_date(date, sizeof(date));

    offsets[obj] = ftell(pdf);
    int info_obj = obj;
    fprintf(pdf,
        "%d 0 obj\n"
        "<< /Title (%s)\n"
        "   /Author (%s)\n"
        "   /Creator (img2pdf)\n"
        "   /Producer (img2pdf)\n"
        "   /CreationDate (%s) >>\n"
        "endobj\n",
        obj++, title, author, date);

    /* XREF */
    long xref_pos = ftell(pdf);
    fprintf(pdf, "xref\n0 %d\n", obj);
    fprintf(pdf, "0000000000 65535 f \n");

    for (int i = 1; i < obj; i++) {
        fprintf(pdf, "%010ld 00000 n \n", offsets[i]);
    }

    /* Trailer */
    fprintf(pdf,
        "trailer\n"
        "<< /Size %d /Root 1 0 R /Info %d 0 R >>\n"
        "startxref\n"
        "%ld\n"
        "%%%%EOF\n",
        obj, info_obj, xref_pos);

    fclose(pdf);
    return 0;
}
