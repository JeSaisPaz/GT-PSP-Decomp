/* GT PSP EBOOT 0x002a2000 - write u8, returning the reader (fourth instantiation). */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u8_r4(GtAdhocReader *self, u8 v)
{
    adhoc_stream_write_u8(self, v);
    return self;
}
