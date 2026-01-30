#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

typedef struct {
    char     magic[4];
    uint32_t major_version;
    uint32_t minor_version;

    char     reserved[12]; // unknown

    uint32_t date_created;
    uint32_t date_modified;

    uint32_t index_major_version;
    uint32_t index_entry_count;
    uint32_t index_offset;
    uint32_t index_size;
} Header;

typedef struct {
    int32_t  type_id;
    int32_t  group_id;
    int32_t  instance_id;
    int32_t  second_instance_id;

    uint32_t file_offset;
    uint32_t file_size;
} Entry;

int main(int argc, char* argv[])
{
    if (argc < 2) {
        fprintf(stderr, "Usage: readDBPF [package file path]\n");
        return -1;
    }

    const char* file_path = argv[1];
    FILE* file = NULL;
    file = fopen(file_path, "rb");

    if (!file) {
        fprintf(stderr, "ERROR: Could not open file %s\n", file_path);
        return -1;
    }

    Header header = {};
    fread((void*)&header, sizeof(Header), 1, file);

    printf("INDEX SIZE: %d\n", header.index_size);

    const size_t entry_count = header.index_entry_count;
    Entry* entries[entry_count];
    for (size_t i = 0; i < entry_count; i++) {
        Entry* entry = (Entry*)malloc(sizeof(Entry));
        if (entry == NULL) {
            fprintf(stderr, "ERROR: Could not allocate memory.\n");
            return -1;
        }

        fseek(file, header.index_offset + (sizeof(Entry) * i), SEEK_SET);
        fread((void*)entry, sizeof(Entry), 1, file);
        printf("i: %zu - read offset: %zu - file offset: %d\n", i, header.index_offset + (header.index_size * i), entry->file_offset);

        entries[i] = entry;
    }

    for (size_t i = 0; i < entry_count; i++) {
        free(entries[i]);
    }

    fclose(file);

    return 0;
}
