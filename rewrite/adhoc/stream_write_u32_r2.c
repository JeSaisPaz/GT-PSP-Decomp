/* GT PSP EBOOT 0x002a20ac - write u32, returning the reader (second instantiation). */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u32_r2(GtAdhocReader *self, u32 v)
{
    adhoc_stream_write_u32(self, v);
    return self;
}
