/* GT PSP EBOOT 0x002a1fa8 - write u8, returning the reader (second instantiation). */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u8_r2(GtAdhocReader *self, u8 v)
{
    adhoc_stream_write_u8(self, v);
    return self;
}
