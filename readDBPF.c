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

void read_entry(FILE* file, Entry* entry, long index_offset, long index)
{
    fseek(file, index_offset + (sizeof(Entry) * index), SEEK_SET);
    fread((void*)entry, sizeof(Entry), 1, file);
    printf("file offset: %d   file size: %d\n", entry->file_offset, entry->file_size);
}

void read_entries(FILE* file, Entry** entries, int total_entries, long index_offset)
{
    for (size_t i = 0; i < total_entries; i++) {
        Entry entry = {};
        read_entry(file, &entry, index_offset, i);
        entries[i] = &entry;
    }
}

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

    Entry* entries[header.index_entry_count];
    read_entries(file, entries, header.index_entry_count, header.index_offset);

    fclose(file);

    return 0;
}
