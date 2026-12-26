/* GT PSP EBOOT 0x002a2500 - read u8 into *out, returning the reader. */
/* gt-byte-format: adhoc-bytecode */
#include "adhoc.h"

GtAdhocReader *adhoc_read_u8(GtAdhocReader *reader, u8 *out)
{
    *out = adhoc_read_u8_raw(reader);
    return reader;
}
