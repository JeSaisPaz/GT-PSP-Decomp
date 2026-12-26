/* GT PSP EBOOT 0x002a243c - read one raw u16. */
#include "adhoc.h"

u32 adhoc_read_u16_raw(GtAdhocReader *reader)
{
    u16 value;

    adhoc_stream_read(reader, &value, 2);
    return (u16) (value);
}
