/* GT PSP EBOOT 0x000a1cc0 - pass the selected spec's quicktune block to the callee */
#include "r2_adapt_ops.h"

void r2_notify_end_info_000a1cc0(R2CarParamHandle *handle, void *object2, void *object3, void *object4, void *object5, void *object6)
{
    r2_ext_00140aac(GT_LOAD_P(u8, GT_LOAD_P(R2CarDataRef, handle->data)->spec) + 0x690, object2, object3, object4, object5, object6);
}
