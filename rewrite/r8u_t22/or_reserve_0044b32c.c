/* GT PSP EBOOT 0x0044b32c - leaf helper */
#include "r8u_t22.h"

void or_reserve_0044b32c(GenObj_t22_arg0_82d272 *object, u32 value2)
{
  GenFrame_0044b32c frame;
  GenObj_t22_0044b32c_ptr *entry;
  s32 offset;
  s32 offset2;
  void *cursor;
  s32 offset3;
  entry = (void *) object;
  if (0xfffffff < value2)
  {
    entry = (void *) gen_str_004b138c;
    gen_callee_00356ddc(gt_u32_from_ptr(gen_str_004b138c));
  }
  offset = entry->f_0;
  cursor = 0;
  if (((u32) ((entry->f_8 - offset) >> 4)) < value2)
  {
    offset2 = entry->f_4;
    offset3 = 0;
    if (value2 != 0)
    {
      offset3 = value2 << 4;
      cursor = gen_callee3_00331da0(offset3);
    }
    gen_callee_0044b268(offset, offset2, cursor, &frame.f_30);
    gen_callee_0044b218(GT_LOAD_P(void, object->f_0), GT_LOAD_P(void, object->f_4), frame.f_2f);
    if (GT_LOAD_P(void, object->f_0) != 0)
    {
      gen_callee_00331254(*((u32 *) (((void *) object) + 0x0)));
    }
    GT_STORE_P(object->f_8 , cursor + offset3);
    GT_STORE_P(object->f_4 , cursor + (((offset2 - offset) >> 4) * 0x10));
    GT_STORE_P(object->f_0 , cursor);
  }
  return;
}
