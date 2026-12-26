/* GT PSP EBOOT 0x002a2310 - read u64 into *out, returning the reader (third). */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u64_r2(GtAdhocReader *reader, u64 *out)
{
    *out = adhoc_read_u64(reader);
    return reader;
}
