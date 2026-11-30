#include "lab.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef TEST
#define main main_exclude
#endif

int main(int argc, char *argv[])
{
    bool summary_only = false;
    const char *filename = NULL;

    /* Print usage if no arguments are provided */
    if (argc == 1) {
        printf("Usage: myapp [-s] <pcap-file>\n");
        return 0;
    }

    /* Parse command-line arguments */
    if (argc == 2) {

        /* Reject an option without a filename */
        if (argv[1][0] == '-') {
            fprintf(stderr,
                    "Usage: myapp [-s] <pcap-file>\n");
            return 1;
        }

        filename = argv[1];

    } else if (argc == 3) {

        /* Verify the summary-only option */
        if (strcmp(argv[1], "-s") != 0 ||
            argv[2][0] == '-') {
            fprintf(stderr,
                    "Usage: myapp [-s] <pcap-file>\n");
            return 1;
        }

        summary_only = true;
        filename = argv[2];

    } else {

        /* Reject an invalid number of arguments */
        fprintf(stderr,
                "Usage: myapp [-s] <pcap-file>\n");
        return 1;
    }

    /* Open the capture file in binary mode */
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        perror(filename);
        return 2;
    }

    /* Seek to the end of the file to determine its size */
    if (fseek(file, 0, SEEK_END) != 0) {
        perror("fseek");
        fclose(file);
        return 2;
    }

    /* Retrieve the file size */
    long file_size = ftell(file);

    if (file_size < 0) {
        perror("ftell");
        fclose(file);
        return 2;
    }

    /* Ensure the file size can be represented by size_t */
    if ((uintmax_t)file_size > (uintmax_t)SIZE_MAX) {
        fprintf(stderr, "Capture file is too large\n");
        fclose(file);
        return 2;
    }

    size_t len = (size_t)file_size;

    /* Return to the beginning of the file */
    if (fseek(file, 0, SEEK_SET) != 0) {
        perror("fseek");
        fclose(file);
        return 2;
    }

    /*
     * Allocate memory for the capture.
     *
     * Allocate at least one byte so an empty file can be passed
     * to process_capture() without relying on malloc(0).
     */
    uint8_t *data = malloc(len == 0 ? 1 : len);

    if (data == NULL) {
        fprintf(stderr, "Failed to allocate capture buffer\n");
        fclose(file);
        return 2;
    }

    /* Read the entire capture file into memory */
    size_t bytes_read = fread(data, 1, len, file);

    if (bytes_read != len) {
        fprintf(stderr, "Failed to read capture file\n");

        free(data);
        fclose(file);
        return 2;
    }

    /* Close the capture file */
    if (fclose(file) != 0) {
        perror("fclose");
        free(data);
        return 2;
    }

    /* Process the capture */
    int status = process_capture(
        data,
        len,
        summary_only,
        stdout,
        stderr
    );

    /* Release the capture buffer */
    free(data);

    /* Check for buffered output errors */
    if (fflush(stdout) == EOF) {
        fprintf(stderr, "Failed to flush output\n");
        return 2;
    }

    /* Return the result of capture processing */
    return status;
}