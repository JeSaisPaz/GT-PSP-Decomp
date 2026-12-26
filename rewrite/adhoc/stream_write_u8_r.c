/* GT PSP EBOOT 0x002a1f7c - write u8, returning the reader. */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u8_r(GtAdhocReader *self, u8 v)
{
    adhoc_stream_write_u8(self, v);
    return self;
}
