/* GT PSP EBOOT 0x0032abe4 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_0032abe4(void *object, u32 value2)
{
  Frame_0032abe4 frame;
  s32 result;
  result = sceKernelGetThreadId_004769e8();
  if (((u32) result) == gen_data_005650f0)
  {
    if (object != 0)
    {
      ((u32 (*)(u32)) object)(value2);
    }
  }
  else
  {
    FUN_00324d34(frame.slot_5c);
    GT_STORE_P(frame.slot_30 , (void *) object);
    frame.slot_2c = value2;
    FUN_00330888(gen_arru8_005650c4);
    GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(void, gen_ptr_005650c0));
    GT_STORE_P(gen_ptr_005650c0 , &frame.slot_60);
    FUN_00330b24(gen_arru32_005650c4);
    FUN_00330888(gen_arru8_005650c4);
    FUN_00330c1c(gen_arru8_005650c4);
    FUN_00330b24(gen_arru32_005650c4);
    FUN_00324c44(frame.slot_5c);
    thunk_FUN_003306b4(frame.slot_5c);
  }
  return;
}
