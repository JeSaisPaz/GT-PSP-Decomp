/* GT PSP EBOOT 0x002a29a0 - read one symbol name into a string slot. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

GtAdhocReader *adhoc_read_symbol(GtAdhocReader *reader, void *out_slot)
{
    GT_PTR32(GtAdhocString) *slot;
    GtAdhocString *text;
    u32 len;
    u32 index;

    slot = (GT_PTR32(GtAdhocString) *)out_slot;
    if ((s32)reader->version < 9) {
        len = adhoc_read_u16_raw(reader);
        gt_string_erase(slot, len, 0);
        text = GT_LOAD_P(GtAdhocString, *slot);
        if ((s32)gt_load_u32(text - 4) >= 0) {
            gt_string_clear(slot);
            text = GT_LOAD_P(GtAdhocString, *slot);
        }
        adhoc_stream_read(reader, text, len);
    } else {
        index = adhoc_read_varint(reader);
        gt_string_assign(slot, &GT_LOAD_P(GT_PTR32(GtAdhocString), reader->symbols_begin)[index]);
    }
    return reader;
}
