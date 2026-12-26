/* GT PSP EBOOT 0x002a234c - read one raw u32 (the stream's native endianness). */
#include "adhoc.h"

u32 adhoc_read_u32_raw(GtAdhocReader *reader)
{
    u32 value;

    adhoc_stream_read(reader, &value, 4);
    return value;
}
