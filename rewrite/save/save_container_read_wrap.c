/* 0x003267EC: verify/decrypt a container and copy its payload out. */
#include "save.h"

s32 save_container_read_wrap(u8 *out, u32 unused, u8 *blob, u32 len, u32 key)
{
    s32 n;
    (void)unused;
    n = save_container_read(blob, len, key, 0, 0x1.4ee194p-2f, 0x1.b78a48p-1f);
    if (n < 0)
        return 0;
    FUN_00375a88(out, blob + 8, (u32)n);
    return 1;
}
