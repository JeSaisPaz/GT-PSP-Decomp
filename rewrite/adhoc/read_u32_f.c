/* GT PSP EBOOT 0x002a2394 - read u32 into *out, returning the reader. */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u32_f(GtAdhocReader *reader, u32 *out)
{
    *out = adhoc_read_u32_raw(reader);
    return reader;
}
