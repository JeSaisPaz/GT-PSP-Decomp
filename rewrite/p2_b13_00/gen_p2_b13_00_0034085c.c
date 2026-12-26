/* GT PSP EBOOT 0x0034085c - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_0034085c(Arg0Object_29a6d3 *value, s8 value2)
{
  Frame_0034085c frame;
  u32 offset;
  u32 state;
  s32 delta;
  u32 word;
  u32 distance;
  u32 status;
  u64 result;
  u32 stride;
  u32 amount;
  u32 adjustment;
  result = GT_LOAD_FN(Vcall_0034085c_1, GT_LOAD_P(Vtable_0034085c_obj1, ((LocalView_p2_b13_00_0034085c_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_1c)(((LocalView_p2_b13_00_0034085c_obj1 *) GT_LOAD_P(void, value->voidptr_b0)), gt_ptr_from_u32(value2));
  delta = (s32) (((u64) result) >> 0x20);
  offset = (u32) result;
  state = offset - value->s32_910;
  word = (delta - value->s32_914) - ((u32) (offset < state));
  distance = ((s32) word) >> 0x1f;
  stride = distance ^ state;
  status = stride - distance;
  amount = (u32) (stride < status);
  adjustment = (distance ^ word) - distance;
  if (value2 == '\0')
  {
    if (0 < ((s32) (adjustment - amount)))
    {
      value->u32_910 = offset;
      goto label_1;
    }
    if ((adjustment == amount) && (3000 < status))
    {
      value->u32_910 = offset;
      goto label_1;
    }
    if (GT_LOAD_P(LocalView_p2_b13_00_NestedView_0034085c_1, value->ptr_930)->s32_644 == 100)
    {
      return;
    }
    if (0 < ((s32) (adjustment - amount)))
    {
      value->u32_910 = offset;
      goto label_1;
    }
    if (adjustment != amount)
    {
      return;
    }
    if (status < 0xc9)
    {
      return;
    }
  }
  value->u32_910 = offset;
  label_1:
  value->s32_914 = delta;

  frame.slot_20 = 0;
  frame.slot_1c = 0;
  frame.slot_18 = 0;
  FUN_0033e9d0(value, 1, &frame.slot_20, 0xc, 1);
  return;
}
