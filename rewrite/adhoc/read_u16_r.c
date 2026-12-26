/* GT PSP EBOOT 0x002a24a4 - read u16 into *out, returning the reader (second). */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u16_r(GtAdhocReader *reader, u16 *out)
{
    *out = adhoc_read_u16_raw(reader);
    return reader;
}
