/* GT PSP EBOOT 0x000a8ba0 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000a8ba0_op(GenObj_rem_arg0_208038 *value, u32 value2, u32 value3, GenObj_rem_arg3_658ea8 *value4)
{
  GenFrame_000a8ba0 frame;
  void *handle;
  float fvalue;
  float fvalue2;
  handle = ((void *) value) + 8;
  gen_callee_00346d90(frame.f_30,gt_ptr_from_u32(value3), ((void *) (((void *) value4) + (value->f_3d0 * 0x28))) + 0x284);
  frame.f_50 = value4->f_8;
  frame.f_4c = value4->f_c;
  gen_callee2_00346c30(&frame.f_50, &frame.f_50, handle);
  frame.f_48 = frame.f_50;
  frame.f_44 = frame.f_4c;
  gen_callee2_00346c0c(&frame.f_48, &frame.f_48, frame.f_30);
  frame.f_3c = frame.f_44;
  frame.f_40 = frame.f_48;
  gen_callee_00346d90(&frame.f_38,gt_ptr_from_u32(value2), ((void *) (((void *) value) + (value->f_3cc * 0x28))) + 0x294);
  fvalue = (float) gen_callee_00346bcc(&frame.f_38, &frame.f_40);
  fvalue2 = fvalue + (*((float *) (((void *) (((void *) value) + (value->f_3cc * 0x28))) + 0x29c)));
  if (!((fvalue2) <= (0.0f)))
  {
    frame.f_28 = frame.f_38;
    frame.f_24 = frame.f_34;
    gen_callee_00346560((-fvalue2) * 0.5f, &frame.f_28);
    gen_callee3_00346c0c(&value4->f_8, &value4->f_8, &frame.f_28);
    gen_callee3_00346c30(handle, handle, &frame.f_28);
  }
  return;
}
