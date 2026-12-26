/* GT PSP EBOOT 0x002a2b80 - read the v9+ symbol table into the reader's vector. */
#include "adhoc.h"

void adhoc_read_symbol_table(GtAdhocReader *reader)
{
    GtAdhocString *local_name GT_SLOT_INIT;
    u32 count;
    u32 have;
    u32 i;
    u8 alloc_tmp[16];

    count = adhoc_read_varint(reader);
    if (count != 0) {
        have = (u32)(GT_LOAD_P(GT_PTR32(GtAdhocString), reader->symbols_end) - GT_LOAD_P(GT_PTR32(GtAdhocString), reader->symbols_begin));
        local_name = gt_adhoc_empty_string;
        if (count < have) {
            gt_vector_erase_str(&reader->symbols_begin, GT_LOAD_P(GT_PTR32(GtAdhocString), reader->symbols_begin) + count,
                                GT_LOAD_P(GT_PTR32(GtAdhocString), reader->symbols_end));
        } else {
            gt_vector_fill_insert_str(&reader->symbols_begin, GT_LOAD_P(GT_PTR32(GtAdhocString), reader->symbols_end),
                                      count - have, &local_name);
        }
        if (local_name != 0 &&
            GT_STRING_REP(local_name) != gt_adhoc_empty_rep_00570fd0 &&
            gt_atomic_add((char *)local_name - 4, -1) < 1) {
            gt_string_rep_destroy(GT_STRING_REP(local_name), alloc_tmp);
        }
        for (i = 0; i < count; i++) {
            adhoc_read_string(&local_name, reader);
            gt_string_assign(&GT_LOAD_P(GT_PTR32(GtAdhocString), reader->symbols_begin)[i], &local_name);
            if (local_name != 0 &&
                GT_STRING_REP(local_name) != gt_adhoc_empty_rep_00570fd0 &&
                gt_atomic_add((char *)local_name - 4, -1) < 1) {
                gt_string_rep_destroy(GT_STRING_REP(local_name), alloc_tmp);
            }
        }
    }
}
