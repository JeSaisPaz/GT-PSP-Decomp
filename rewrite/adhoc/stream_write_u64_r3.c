/* GT PSP EBOOT 0x002a2150 - write u64, returning the reader (third instantiation). */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u64_r3(GtAdhocReader *self, u64 value)
{
    adhoc_stream_write_u64(self, value);
    return self;
}
