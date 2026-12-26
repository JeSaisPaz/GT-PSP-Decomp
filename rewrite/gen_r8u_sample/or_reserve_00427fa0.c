/* GT PSP EBOOT 0x00427fa0 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void or_reserve_00427fa0(GenObj_r8u_sample_arg0_20387f *object, u32 value2)
{
  GenFrame_00427fa0 frame;
  s32 offset;
  GenObj_r8u_sample_arg0_20387f *entry;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  entry = object;
  if (0x3fffffff < value2)
  {
    entry = (void *) gen_str_004ade10;
    gen_callee_00356ddc(gt_u32_from_ptr(gen_str_004ade10));
  }
  offset4 = entry->f_0;
  if (((u32) ((entry->f_8 - offset4) >> 2)) < value2)
  {
    offset3 = entry->f_4;
    offset = gen_callee_00257c20(value2 * 4, 4);
    gen_callee_00427f34(offset4, offset3, offset, &frame.f_30);
    gen_callee_00427f24(object->f_0, object->f_4, frame.f_2f);
    offset2 = object->f_0;
    if (offset2 != 0)
    {
      gen_callee2_00257c54(offset2, ((object->f_8 - offset2) >> 2) << 2, 4);
    }
    object->f_8 = offset + (value2 * 4);
    object->f_4 = offset + (((offset3 - offset4) >> 2) * 4);
    object->f_0 = offset;
  }
  return;
}
