/* GT PSP EBOOT 0x0032a620 - leaf helper */
#include "p2r9s_b12_00.h"
u32 p2r9s_p2r9s_b12_00_0032a620(u32 value, Arg1Object_ba9f5d *object2)
{
  Frame_0032a620 frame;
  u32 word;
  (void) value;
  FUN_0037613c(frame.slot_3c0);
  frame.slot_44 = sceKernelGetModuleId_004768e0();
  gt_k0()[1] = gt_u32_from_ptr(frame.slot_3c0);
  FUN_0032a434();
  GT_LOAD_FN(Vcall_0032a620_1, object2->ptr_4)(object2->u32_8);
  FUN_0031787c();
  FUN_0032a55c();
  sceKernelChangeThreadPriority_00476a50(object2->u32_0, 1);
  word = 0;
  if (object2->s8_3 != '\0')
  {
    FUN_0032a1ac(object2, 1);
    sceKernelExitDeleteThread_00476a68(0);
    word = 0xffffffff;
  }
  return word;
}
