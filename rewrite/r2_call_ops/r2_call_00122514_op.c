/* GT PSP EBOOT 0x00122514 - call leaf operation */
#include "r2_call_ops.h"
void r2_call_00122514_op(s32 value, u32 value_b, u32 value_c_word, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9)
{
  (void) value4;
  (void) value5;
  (void) value6;
  (void) fvalue7;
  (void) fvalue8;
  (void) fvalue9;
    u8 value_c = (u8) value_c_word;
    r2_ext_00122488(gt_ptr_from_u32(value), gt_ptr_from_u32(value_b), value_c, value4, value5, value6, fvalue7, fvalue8, fvalue9);
    r2_ext_001224e8(gt_ptr_from_u32(value + 0x2c), r2_data_004d9d50, 0, 0, 0, 0, 0.0f, 0.0f);
    return;
}
