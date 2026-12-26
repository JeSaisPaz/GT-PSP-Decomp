/* GT PSP EBOOT 0x000a5688 - channel value lookup (0x328 table) */
#include "r2_rem_ops.h"
float r2_rem_000a5688_op(R2RemChannel *self)
{
    if (GT_LOAD_P(R2RemChannelData, self->data_8) == 0) {
        return 1.0f;
    }
    return r2_ext_00152e84(GT_LOAD_P(R2RemChannelData, self->data_8)->object_c, self->index_4);
}
