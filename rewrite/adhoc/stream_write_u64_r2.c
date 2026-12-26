/* GT PSP EBOOT 0x002a20fc - write u64, returning the reader (second instantiation). */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u64_r2(GtAdhocReader *self, u64 value)
{
    adhoc_stream_write_u64(self, value);
    return self;
}
