/* GT PSP EBOOT 0x002a20d4 - write u64, returning the reader. */
#include "adhoc.h"

GtAdhocReader *adhoc_stream_write_u64_r(GtAdhocReader *self, u64 value)
{
    adhoc_stream_write_u64(self, value);
    return self;
}
