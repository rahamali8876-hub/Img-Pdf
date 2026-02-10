
#include <stdio.h>

int main()
{
    // // Declare a file pointer
    FILE *fptr;
    char filename[] = "fast_file.txt";

    // Creating file
    fptr = fopen(filename, "w");

    // // Close the file
    fclose(fptr);

    printf("File '%s' created successfully.\n", filename);

    printf("File path address: %p\n", &filename);
    printf("File address: %p\n", &fptr);

    return 0;
}