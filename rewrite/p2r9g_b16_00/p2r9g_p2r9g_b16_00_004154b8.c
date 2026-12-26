/* GT PSP EBOOT 0x004154b8 - leaf helper */
#include "p2r9g_b16_00.h"
void p2r9g_p2r9g_b16_00_004154b8(u32 value, u32 value2, s32 value3, u32 value4, Arg4Object_f56df3 *object5)
{
  Frame_004154b8 frame;
  s32 offset;
  u32 word;
  void *aux_ptr;
  float value_f;
  (void) value;
  (void) value2;
  aux_ptr = (void *) GT_LOAD_P(void, object5->voidptr_0);
  word = object5->s32_4;
  if (0 < value3)
  {
    FUN_0021fc8c(frame.slot_2c, gt_ptr_from_u32(value2));
    offset = ((s32) word) >> 1;
    if ((word & 1) != 0)
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) ((__INTPTR_TYPE__) (frame.slot_2c[0] + offset)))), aux_ptr));
    }
    FUN_00283cd8(&frame.slot_30, value4);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004a6cd0);
    }
    value_f = FUN_00283824(frame.slot_30);
    ((FnPtr_004154b8_ptr_0) aux_ptr)(value_f, frame.slot_2c[0] + offset);
    FUN_4202_002579ec(&frame.slot_30);
    FUN_4202_002579ec(frame.slot_2c);
  }
  return;
}
