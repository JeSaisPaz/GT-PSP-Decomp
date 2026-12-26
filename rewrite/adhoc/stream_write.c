/* GT PSP EBOOT 0x002a1d2c - write raw bytes through the reader's stream. */
#include "adhoc.h"

void *adhoc_stream_write(GtAdhocReader *self, const void *data, u32 len)
{
    GtAdhocStream *stream;
    GT_PTR32(GtAdhocStream) *slot;

    slot = &self->stream;
    (void)slot;
    stream = GT_LOAD_P(GtAdhocStream, self->stream);
    if (stream == 0)
        gt_assert_fail("HStream");
    return GT_LOAD_FN(GtFn_GtAdhocStreamVtbl_write, GT_LOAD_P(const GtAdhocStreamVtbl, stream->vtbl)->write)(stream, data, len);
}
