/* GT PSP EBOOT 0x00330b2c - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_00330b2c(Arg0Object_b6a04f *value)
{
  Frame_00330b2c frame;
  u8 word;
  s32 state;
  u32 result;
  s32 status;
  state = FUN_0032a6dc();
  result = sceKernelCpuSuspendIntr_00476888();
  status = value->s32_20;
  if (status == 0)
  {
    word = 1;
  }
  else
    if (state == value->s32_18)
  {
    frame.slot_28 = value->u32_1c;
    frame.slot_20 = value->u32_24;
    frame.slot_30 = 0;
    if (GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330b2c_1, value->ptr_c) == 0)
    {
      GT_STORE_P(value->ptr_8 , &frame.slot_30);
    }
    else
    {
      GT_STORE_P(GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330b2c_1, value->ptr_c)->ptr_0 , &frame.slot_30);
    }
    word = 0;
    value->u32_20 = 1;
    GT_STORE_P(value->ptr_c , (void *) (&frame.slot_30));
    value->u32_24 = 0xffffffff;
    value->u32_1c = 0xffffffff;
    frame.slot_2c = state;
    frame.slot_24 = status;
  }
  else
  {
    word = 1;
  }
  sceKernelCpuResumeIntr_004768a8(result);
  if (!word)
  {
    state = FUN_003309c4(value, 0);
    if (state != 0)
    {
      sceKernelSleepThread_1eba_00476a98(value);
    }
    FUN_00330748(value, 0);
    value->s32_20 = frame.slot_24;
    value->u32_1c = frame.slot_28;
    value->u32_24 = frame.slot_20;
  }
  return;
}
