/* 0x00326594: copy payload to +8 and scramble the container in place. */
#include "save.h"

s32 save_container_write_wrap(u8 *out, u32 capacity, const void *src, u32 len, u32 key)
{
    if (capacity < len + 8)
        return 0;
    FUN_00375a88(out + 8, src, len);
    save_container_write(out, len, key, 0, 0x1.4ee194p-2f, 0x1.b78a48p-1f);
    return 1;
}
