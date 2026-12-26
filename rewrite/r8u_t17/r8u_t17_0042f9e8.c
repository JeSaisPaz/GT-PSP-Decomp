/* GT PSP EBOOT 0x0042f9e8 - leaf helper */
#include "r8u_t17.h"

GenObj_t17_arg0_5c4f79 *r8u_t17_0042f9e8(GenObj_t17_arg0_5c4f79 *value, s32 value2, GenObj_t17_arg2_840626 *value3, GenObj_t17_arg3_f56df3 *object4)
{
  GenFrame_0042f9e8 frame;
  u32 *handle;
  s32 handle2;
  GenObj_t17_arg0_5c4f79 *entry;
  u32 offset;
  u32 offset2;
  u32 result;
  s32 diff;
  result = 1;
  if ((value2 == 0) && (((void *) value3) != (((void *) value) + 4)))
  {
    offset = ((u32 *) GT_LOAD_P(void, object4->f_0))[-3];
    frame.f_30 = offset;
    offset2 = ((u32 *) GT_LOAD_P(void, value3->f_10))[-3];
    handle = frame.f_2c;
    if (offset <= offset2)
    {
      handle = &frame.f_30;
    }
    frame.f_2c[0] = offset2;
    handle2 = gen_callee_00332170((u8 *) GT_LOAD_P(void, object4->f_0), (u8 *) GT_LOAD_P(void, value3->f_10), (s32) *handle);
    diff = (s32) (offset - offset2);
    if (handle2 != 0)
    {
      diff = handle2;
    }
    if (-1 < diff)
    {
      result = 0;
    }
  }
  entry = (GenObj_t17_arg0_5c4f79 *) gen_callee_00257c20(0x18, 4);
  if (entry != 0)
  {
    gen_callee_00384f44(((u8 *) entry) + 0x10, object4);
    entry->f_14 = object4->f_4;
  }
  gen_callee_0035b2b8((s8) result, entry, value3, ((u8 *) value) + 4);
  value->f_14 = value->f_14 + 1;
  return entry;
}
