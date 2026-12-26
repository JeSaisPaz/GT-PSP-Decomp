/* GT PSP EBOOT 0x00001d60 - create the game-record list, attach it and finish. */
#include "r1_core.h"

u32 fn_str_creategamerec_caller(GtObjectPrefix *self)
{
    u32 list = core_create_00001cf4(self);

    core_attach_0029f040(list, self);
    core_cleanup_000049d4(self);
    return core_finish_000032f8(self);
}
