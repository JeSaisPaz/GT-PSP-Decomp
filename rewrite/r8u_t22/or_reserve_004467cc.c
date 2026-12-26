/* GT PSP EBOOT 0x004467cc - leaf helper */
#include "r8u_t22.h"

void or_reserve_004467cc(GenObj_t22_arg0_20387f *object, u32 value2)
{
  GenFrame_004467cc frame;
  GenObj_t22_arg0_20387f *entry;
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  entry = object;
  if (0x30c30c3 < value2)
  {
    entry = (void *) gen_str_004b0aec;
    gen_callee_00356ddc(gt_u32_from_ptr(gen_str_004b0aec));
  }
  offset = entry->f_0;
  offset2 = 0;
  if (((u32) (((s32) ((u32) ((entry->f_8 - offset) >> 2) * 0x3cf3cf3du)))) < value2)
  {
    offset3 = entry->f_4;
    offset4 = 0;
    if (value2 != 0)
    {
      offset4 = value2 * 0x54;
      offset2 = gen_callee_00331da0(offset4);
    }
    gen_callee_00445e50(offset, offset3, offset2, &frame.f_30);
    gen_callee_00445e40(object->f_0, object->f_4, frame.f_2f);
    if (object->f_0 != 0)
    {
      gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
    }
    object->f_8 = offset2 + offset4;
    object->f_4 = offset2 + (((offset3 - offset) >> 2) * 4);
    object->f_0 = offset2;
  }
  return;
}
