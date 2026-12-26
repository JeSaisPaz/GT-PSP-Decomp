/* GT PSP EBOOT 0x002a22d4 - read u64 into *out, returning the reader (second). */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u64_r(GtAdhocReader *reader, u64 *out)
{
    *out = adhoc_read_u64(reader);
    return reader;
}
