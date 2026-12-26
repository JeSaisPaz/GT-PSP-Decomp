/* GT PSP EBOOT 0x002a246c - read u16 into *out, returning the reader. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u16(GtAdhocReader *reader, u16 *out)
{
    *out = adhoc_read_u16_raw(reader);
    return reader;
}
