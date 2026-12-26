/* GT PSP EBOOT 0x002a2058 - write u16, returning the reader (second instantiation). */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u16_r2(GtAdhocReader *self, u16 v)
{
    adhoc_stream_write_u16(self, v);
    return self;
}
