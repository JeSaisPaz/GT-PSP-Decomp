/* GT PSP EBOOT 0x0033cc48 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033cc48(Arg0Object_d750d9 *value, u32 value2, u32 value3, Arg3Object_3b1a43 *value4, s32 value5)
{
  u32 offset;
  u32 delta;
  u32 distance;
  s32 stride;
  u32 amount;
  s32 adjustment;
  u64 result;
  (void) value2;
  (void) value3;
  if (value5 == 0x28)
  {
    if (value4->u8_20 == '\0')
    {
      value->u32_bc = 0xffffffff;
    }
    else
    {
      distance = value4->u32_10;
      stride = value4->s32_14;
      amount = value4->u32_18;
      adjustment = value4->s32_1c;
      result = GT_LOAD_FN(Vcall_0033cc48_1, GT_LOAD_P(Vtable_0033cc48_obj1, ((LocalView_p2_b12_01_0033cc48_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_1c)(((LocalView_p2_b12_01_0033cc48_obj1 *) GT_LOAD_P(void, value->voidptr_b0)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_ptr_from_u32(value5));
      offset = distance - ((s32) result);
      delta = amount + offset;
      stride = (((u32) (delta < amount)) + adjustment) + ((stride - ((s32) (((u64) result) >> 0x20))) - ((u32) (distance < offset)));
      offset = -(stride >> 0x1f);
      delta = offset + delta;
      stride = ((u32) (delta < offset)) + stride;
      value->u32_920 = (stride * (-0x80000000)) | (delta >> 1);
      value->s32_924 = stride >> 1;
    }
    value->u8_b9 = value4->u8_20;
  }
  return;
}
