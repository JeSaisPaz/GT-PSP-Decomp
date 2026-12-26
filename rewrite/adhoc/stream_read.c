/* GT PSP EBOOT 0x002a21d8 - read raw bytes from the reader's stream. */
#include "adhoc.h"

u32 adhoc_stream_read(GtAdhocReader *self, void *data, u32 len)
{
    GtAdhocStream *stream;

    stream = GT_LOAD_P(GtAdhocStream, self->stream);
    if (stream == 0)
        gt_assert_fail("HStream");
    return GT_LOAD_FN(GtFn_GtAdhocStreamVtbl_read, GT_LOAD_P(const GtAdhocStreamVtbl, stream->vtbl)->read)(stream, data, len);
}
