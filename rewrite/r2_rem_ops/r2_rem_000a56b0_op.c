/* GT PSP EBOOT 0x000a56b0 - channel value lookup (0x318 table) */
#include "r2_rem_ops.h"
float r2_rem_000a56b0_op(R2RemChannel *self)
{
    if (GT_LOAD_P(R2RemChannelData, self->data_8) == 0) {
        return 1.0f;
    }
    return r2_ext_00152e6c(GT_LOAD_P(R2RemChannelData, self->data_8)->object_c, self->index_4);
}
