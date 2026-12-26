/* GT PSP EBOOT 0x00330748 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_00330748(Arg0Object_75b5d2 *value, s8 value2)
{
  Frame_00330748 frame;
  u8 word;
  s32 state;
  u32 result;
  u32 call_result;
  s32 offset;
  state = FUN_0032a6dc();
  while (1)
  {
    result = 0xffffffff;
    if (value2 != '\0')
    {
      result = FUN_0032a0b0();
    }
    call_result = sceKernelCpuSuspendIntr_00476888();
    offset = value->s32_20;
    if (offset == 0)
    {
      word = 0;
      value->s32_18 = state;
      value->u32_20 = 1;
    }
    else
      if (state == value->s32_18)
    {
      word = 0;
      value->s32_20 = offset + 1;
    }
    else
    {
      frame.slot_40 = 0;
      frame.slot_38 = 0xffffffff;
      frame.slot_34 = 0;
      frame.slot_30 = 0xffffffff;
      if (GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330748_1, value->ptr_4) == 0)
      {
        GT_STORE_P(value->ptr_0 , &frame.slot_40);
      }
      else
      {
        GT_STORE_P(GT_LOAD_P(LocalView_p2_b12_01_NestedView_00330748_1, value->ptr_4)->ptr_0 , &frame.slot_40);
      }
      GT_STORE_P(value->ptr_4 , (void *) (&frame.slot_40));
      word = 1;
      frame.slot_3c = state;
    }
    if (((value2 != '\0') && (!word)) && (value->s32_24 < 0))
    {
      value->s32_24 = offset;
      value->u32_1c = result;
    }
    sceKernelCpuResumeIntr_004768a8(call_result);
    if (!word)
      break;
    if (value2 != '\0')
    {
      FUN_0032a0a4(result);
    }
    sceKernelSleepThread_00476a98();
  }

  return;
}
