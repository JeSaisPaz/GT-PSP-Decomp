/* GT PSP EBOOT 0x0030E02C - inflate one ToC page of a packed (0x515111D3) volume. */
#include "gtvol.h"

void volume_inflate_page(void *dst, const void *src)
{
    u8 stream_1840[0x1830]; /* inflate state; _1840 = frame offset */

    gt_inflate_init(stream_1840, dst, src, 0);
    gt_inflate_run(stream_1840);
}
