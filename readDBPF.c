#include <stdio.h>

int main(int argc, char* argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: readDBPF [package file path]\n");
        return -1;
    }

    const char* file_path = argv[1];
    FILE* file = NULL;
    file = fopen(file_path, "r");

    if (!file) {
        fprintf(stderr, "ERROR: Could not open file %s\n", file_path);
        return -1;
    }

    fclose(file);

    return 0;
}
