/* GT PSP EBOOT 0x002a2404 - read u32 into *out, returning the reader (third). */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u32(GtAdhocReader *reader, u32 *out)
{
    *out = adhoc_read_u32_raw(reader);
    return reader;
}
