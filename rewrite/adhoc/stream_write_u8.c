/* GT PSP EBOOT 0x002a1d90 - write one u8 to the stream. */
#include "adhoc.h"

void *adhoc_stream_write_u8(GtAdhocReader *self, u8 value)
{
    u8 b;

    b = value;
    return adhoc_stream_write(self, &b, 1);
}
