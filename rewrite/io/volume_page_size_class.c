/* GT PSP EBOOT 0x0030E05C - allocation size for a ToC page: n rounded up to a power of two in [32, 4096]. */
#include "gtvol.h"

u32 volume_page_size_class(s32 n)
{
    if (n < 32)
        return 32;
    if (n < 64)
        return 64;
    if (n < 128)
        return 128;
    if (n < 256)
        return 256;
    if (n < 512)
        return 512;
    if (n < 1024)
        return 1024;
    if (n < 2048)
        return 2048;
    return 4096;
}
