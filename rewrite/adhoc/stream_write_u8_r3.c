/* GT PSP EBOOT 0x002a1fd4 - write u8, returning the reader (third instantiation). */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u8_r3(GtAdhocReader *self, u8 v)
{
    adhoc_stream_write_u8(self, v);
    return self;
}
