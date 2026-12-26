/* GT PSP EBOOT 0x002a2538 - read u8 into *out, returning the reader (second). */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u8_r(GtAdhocReader *reader, u8 *out)
{
    *out = adhoc_read_u8_raw(reader);
    return reader;
}
