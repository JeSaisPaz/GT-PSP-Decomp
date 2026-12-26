/* GT PSP EBOOT 0x002a23cc - read u32 into *out, returning the reader (second). */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u32_s(GtAdhocReader *reader, u32 *out)
{
    *out = adhoc_read_u32_raw(reader);
    return reader;
}
