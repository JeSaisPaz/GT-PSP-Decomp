/* GT PSP EBOOT 0x000c3908 - build the global tire-read state for the supplied source */
#include "r2_adapt_ops.h"

void r2_call_tiretread_holder_000c3908(u32 unused_self, u32 source)
{
    (void)unused_self;
    r2_ext_000c3844(r2_data_004df0d4, source);
}
