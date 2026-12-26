/* GT PSP EBOOT 0x002a2178 - write a length-prefixed string slot to the stream. */
#include "adhoc.h"

void adhoc_stream_write_string(GtAdhocReader *self, void *str_slot)
{
    GtAdhocString *text;
    u32 len;

    text = GT_LOAD_P(GtAdhocString, *(GT_PTR32(GtAdhocString) *)str_slot);
    len = GT_STRING_LEN(text);
    adhoc_stream_write_varint(self, len);
    if (len != 0)
        adhoc_stream_write(self, text, len);
}
