/* GT PSP EBOOT 0x002a202c - write u16, returning the reader. */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u16_r(GtAdhocReader *self, u16 v)
{
    adhoc_stream_write_u16(self, v);
    return self;
}
