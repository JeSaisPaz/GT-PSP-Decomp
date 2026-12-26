/* GT PSP EBOOT 0x002a2084 - write u32, returning the reader. */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u32_r(GtAdhocReader *self, u32 v)
{
    adhoc_stream_write_u32(self, v);
    return self;
}
