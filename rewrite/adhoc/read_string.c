/* GT PSP EBOOT 0x002a2908 - read a length-prefixed string from the container. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

void *adhoc_read_string(void *out_slot, GtAdhocReader *reader)
{
    u32 len;
    GtAdhocString *text;
    GT_PTR32(GtAdhocString) *slot;

    slot = (GT_PTR32(GtAdhocString) *)out_slot;
    len = adhoc_read_varint(reader);
    GT_STORE_P(*slot, gt_adhoc_empty_string);
    if (len != 0) {
        gt_string_erase(slot, len, 0);
        text = GT_LOAD_P(GtAdhocString, *slot);
        if ((s32)gt_load_u32(text - 4) >= 0) {
            gt_string_clear(slot);
            text = GT_LOAD_P(GtAdhocString, *slot);
        }
        adhoc_stream_read(reader, text, len);
    }
    return slot;
}
