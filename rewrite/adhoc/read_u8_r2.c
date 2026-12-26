/* GT PSP EBOOT 0x002a2570 - read u8 into *out, returning the reader (third). */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u8_r2(GtAdhocReader *reader, u8 *out)
{
    *out = adhoc_read_u8_raw(reader);
    return reader;
}
