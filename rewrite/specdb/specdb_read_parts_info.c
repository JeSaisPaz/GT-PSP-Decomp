/* GT PSP EBOOT 0x00133918 - Read a PartsInfo record for a GENERIC_CAR-table (0) code from
 * PartsInfo.tbd using the PartsInfo.tbi index; returns an allocated copy and its size. */
/* gt-byte-format: gtdb */
#include "specdb.h"

typedef struct GtSpecReadPair {
    GT_PTR32(u8) buffer;
    u32 length;
} GtSpecReadPair;

void *specdb_read_parts_info(GtSpecDb *db, u64 code, u32 *out_size)
{
    u32 table = specdb_code_table(db, code);
    u32 key = specdb_code_row(db, code);
    s32 index;
    const u8 *entry;
    u32 data_offset;
    u32 data_length;
    u8 reader[280];
    char path[256];
    GtSpecReadPair pair;
    u8 *buffer;

    if (table != 0)
        return NULL;
    index = gtst_v2_find_key_index(&db->parts_info, key);
    if (index == -1)
        return NULL;
    entry = gtst_v2_entry_ptr(&db->parts_info, (u32)index);
    gt_file_reader_ctor(reader);
    gt_strcpy(path, db->path);
    gt_strcat(path, "PartsInfo.tbd");
    if (gt_file_reader_open(reader, path, 0, 0) >= 0) {
        buffer = NULL;
        data_offset = spec_rd32(entry + 4);
        data_length = spec_rd32(entry + 8);
        gt_file_reader_seek(reader, 0, data_offset, 0);
        buffer = specdb_alloc4_thunk(data_length);
        GT_STORE_P(pair.buffer , buffer);
        pair.length = data_length;
        gt_file_reader_read(reader, &pair);
        gt_file_reader_close(reader);
        *out_size = data_length;
    } else {
        buffer = NULL;
    }
    gt_file_reader_dtor(reader);
    return buffer;
}
