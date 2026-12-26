/* GT PSP EBOOT 0x002a24dc - read one u8. */
#include "adhoc.h"

u32 adhoc_read_u8_raw(GtAdhocReader *reader)
{
    u8 value;

    adhoc_stream_read(reader, &value, 1);
    return (u8) (value);
}
