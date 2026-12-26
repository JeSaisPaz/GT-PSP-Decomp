/* GT PSP EBOOT 0x002a2298 - read u64 into *out, returning the reader. */
#include "adhoc.h"

GtAdhocReader *adhoc_read_double_bits(GtAdhocReader *reader, u64 *out)
{
    *out = adhoc_read_u64(reader);
    return reader;
}
