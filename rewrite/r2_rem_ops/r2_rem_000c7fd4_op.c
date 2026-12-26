/* GT PSP EBOOT 0x000c7fd4 - lazily constructed static object */
#include "r2_rem_ops.h"
R2RemCbfd4Object *r2_rem_000c7fd4_op(void)
{
    u32 locked;
    if ((r2_data_004e5b98 == 0) && (locked = r2_ext_0036041c(&r2_data_004e5b98), locked != 0)) {
        GT_STORE_P(r2_data_004e5ba0.vtable_0 , r2_data_004bf4d8);
        r2_data_004e5ba0.f_4 = 0;
        r2_data_004e5ba0.f_c = 0;
        r2_data_004e5ba0.f_10 = 0;
        r2_data_004e5ba0.f_14 = 0xffffffffu;
        r2_ext_00360494(&r2_data_004e5b98);
        r2_ext_00373b1c(r2_code_000c895c);
    }
    return &r2_data_004e5ba0;
}
