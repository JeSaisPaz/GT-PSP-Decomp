/* GT PSP EBOOT 0x00130238 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_00130238_op(u32 value)
{
    s32 value_b;
    u32 value_c;
    value_b = r2_ext_0012f8c4(gt_ptr_from_u32(value));
    value_c = 0;
    if (value_b != 0) {
        value_b = r2_ext_0012f9d4(gt_ptr_from_u32(value));
        value_c = 0;
        if (value_b != 0) {
            value_b = r2_ext_0012fa64(gt_ptr_from_u32(value));
            value_c = 0;
            if (value_b != 0) {
                value_b = r2_ext_0012fb0c(gt_ptr_from_u32(value));
                value_c = 0;
                if (value_b != 0) {
                    value_b = r2_ext_0012fbb4(gt_ptr_from_u32(value));
                    value_c = 0;
                    if (value_b != 0) {
                        value_b = r2_ext_0012fc5c(gt_ptr_from_u32(value));
                        value_c = 0;
                        if (value_b != 0) {
                            value_b = r2_ext_0012feb0(gt_ptr_from_u32(value));
                            value_c = 0;
                            if (value_b != 0) {
                                value_b = r2_ext_0012ffb8(gt_ptr_from_u32(value));
                                value_c = 0;
                                if (value_b != 0) {
                                    value_b = r2_ext_00130090(gt_ptr_from_u32(value));
                                    value_c = 0;
                                    if (value_b != 0) {
                                        value_b = r2_ext_0012e4dc(gt_ptr_from_u32(value));
                                        value_c = 0;
                                        if (value_b != 0) {
                                            value_b = r2_ext_00130120(gt_ptr_from_u32(value));
                                            value_c = 0;
                                            if (value_b != 0) {
                                                value_b = r2_ext_001301a0(gt_ptr_from_u32(value));
                                                value_c = 1;
                                                if (value_b == 0) {
                                                    value_c = 0;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return value_c;
}
