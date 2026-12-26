/* GT PSP EBOOT 0x002a25a8 - read one u8 as a bool into *out. */
#include "adhoc.h"

GtAdhocReader *adhoc_read_bool(GtAdhocReader *reader, u8 *out)
{
    *out = (u8)(adhoc_read_u8_raw(reader) != 0);
    return reader;
}
