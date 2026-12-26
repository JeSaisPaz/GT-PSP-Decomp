/* GT PSP EBOOT 0x002148e0 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_002148e0(float fvalue, float fvalue2, float fvalue3, Arg3Object_6dc0c9 *value4)
{
  s32 offset;
  u32 state;
  u64 result;
  result = sceKernelGetSystemTimeWide_0032a05c();
  offset = gt_fpu_trunc_w(GenMulF(fvalue, 1000.0f)) * 1000;
  state = ((u32) result) + offset;
  value4->u32_28c = gt_fpu_trunc_w(GenMulF(fvalue3, 255.0f)) & 0xff;
  value4->u32_280 = state;
  value4->u32_284 = (((u32) (state < ((u32) result))) + ((s32) (((u64) result) >> 0x20))) + (offset >> 0x1f);
  value4->u32_288 = gt_fpu_trunc_w(GenMulF(fvalue2, 255.0f)) & 0xff;
  return;
}
