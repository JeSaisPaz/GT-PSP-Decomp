/* GT PSP EBOOT 0x002cb390 - leaf helper */
#include "r5u_core.h"

s32 r5u_core_002cb390(R5uObj_002cb390_object *object)
{
  u32 result;
  s32 state;
  u32 result2;
  u32 word;
  u64 result3;
  r5u_callee_002f0f24(((void *) object) + 0xfc, object->f_f8);
  result = sceKernelGetThreadCurrentPriority();
  sceKernelChangeThreadPriority(0, 0x10);
  r5u_data_004fc414 = r5u_callee_00355a24(object->f_18, r5u_data_004fc414, 1);
  r5u_callee_003171e4(((void *) object) + 0xb8);
  result3 = r5u_callee_00317198(((void *) object) + 0xb8);
  word = object->f_f8;
  object->f_f0_u64 = result3;
  object->f_f8 = word ^ 1;
  r5u_callee_002f0f90(((void *) object) + 0xfc, word ^ 1);
  state = GT_LOAD_FN(R5uVfn_002cb390_1, GT_LOAD_P(R5uVt_002cb390_object, object->f_0)->f_8)(object);
  if (state != 0)
  {
    r5u_callee_00354e84(0);
  }
  result2 = r5u_callee_0032a314(6, 0);
  r5u_callee_0032a0a4(result2);
  r5u_callee_002b578c(gt_fpu_mul(gt_fpu_cvt_s_w(object->f_f0), 1e-06f));
  return sceKernelChangeThreadPriority(0, result);
}

