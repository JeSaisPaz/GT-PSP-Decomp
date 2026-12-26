/* GT PSP EBOOT 0x0032a55c - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0032a55c(void)
{
  Frame_0032a55c frame;
  u32 result;
  s32 offset;
  LocalView_p2_b12_00_0032a55c_ptr2 *object_ptr;
  u32 word;
  u32 value;
  u32 data_word;
  LocalView_p2_b12_00_0032a55c_ptr2 *item_ptr;
  s32 delta;
  result = sceKernelCpuSuspendIntr_00476888();
  offset = FUN_0032a13c(GT_STACK_KEY(frame.slot_90 + 0x80));
  gen_data_00564d88 = gen_data_00564d88 + (-1);
  if (offset < (s32) gen_data_00564d88)
  {
    delta = 0;
    item_ptr = (void *) (((u8 *) gen_arru32_00564dc0) + ((offset + 1) * 0xc));
    do
    {
      word = item_ptr->u32_0;
      value = item_ptr->u32_4;
      object_ptr = (LocalView_p2_b12_00_0032a55c_ptr2 *) (((u8 *) (((void *) item_ptr) + (((offset + 1) * (-3)) * 4))) + ((offset * 3) * 4));
      data_word = item_ptr->u32_8;
      delta = delta + 1;
      item_ptr = ((void *) item_ptr) + 0xc;
      object_ptr->u32_0 = word;
      object_ptr->u32_4 = value;
      object_ptr->u32_8 = data_word;
    }
    while (delta != (gen_data_00564d88 - offset));
  }
  sceKernelCpuResumeIntr_004768a8(result);
  return;
}
