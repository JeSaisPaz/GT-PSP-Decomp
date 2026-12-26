/* GT PSP EBOOT 0x00446594 - leaf helper */
#include "r8u_t21.h"

void or_reserve_00446594(GenObj_t21_arg0_20387f *object, u32 value2)
{
  GenFrame_00446594 frame;
  GenObj_t21_arg0_20387f *entry;
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  entry = object;
  if (0x2aaaaaaa < value2)
  {
    entry = (void *) gen_str_004b0aec;
    gen_callee2_00356ddc(gt_u32_from_ptr(gen_str_004b0aec));
  }
  offset = entry->f_0;
  offset3 = 0;
  if (((u32) (((s32) ((u32) ((entry->f_8 - offset) >> 1) * 0xaaaaaaabu)))) < value2)
  {
    offset2 = entry->f_4;
    offset4 = 0;
    if (value2 != 0)
    {
      offset4 = value2 * 6;
      offset3 = gen_callee2_00331da0(offset4);
    }
    gen_callee_00445f24(offset, offset2, offset3, &frame.f_30);
    gen_callee_00445f14(object->f_0, object->f_4, frame.f_2f);
    if (object->f_0 != 0)
    {
      gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
    }
    object->f_8 = offset3 + offset4;
    object->f_4 = offset3 + (((offset2 - offset) >> 1) * 2);
    object->f_0 = offset3;
  }
  return;
}
