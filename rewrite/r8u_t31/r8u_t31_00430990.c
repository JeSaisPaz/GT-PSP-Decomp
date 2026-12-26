/* GT PSP EBOOT 0x00430990 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_00430990_tmp2 *r8u_t31_00430990(GenObj_t31_arg0_5c4f79 *value, s32 value2, GenObj_t31_arg2_341664 *value3, GenObj_t31_arg3_400525 *object4)
{
  GenFrame_00430990 frame;
  u32 *handle;
  void *handle2;
  GenObj_t31_00430990_tmp2 *entry;
  u32 offset;
  u32 offset2;
  u32 result;
  result = 1;
  if (((value2 == 0) && (R8U_A(value3) != (R8U_A((void *) value) + 4))) && (value3->f_14 <= ((u32) object4->f_4)))
  {
    if (value3->f_14 < ((u32) object4->f_4))
    {
      result = 0;
    }
    else
    {
      offset = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, object4->f_0)) + (-0xc))));
      frame.f_30 = offset;
      offset2 = *((u32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u8, value3->f_10)) + (-0xc))));
      handle = frame.f_2c;
      if (offset <= offset2)
      {
        handle = &frame.f_30;
      }
      frame.f_2c[0] = offset2;
      handle2 = gen_callee_00332170(GT_LOAD_P(u8, object4->f_0), GT_LOAD_P(u8, value3->f_10), *handle);
      entry = R8U_P(offset - offset2);
      if (handle2 != 0)
      {
        entry = handle2;
      }
      if ((-1) < ((s32) R8U_A(entry)))
      {
        result = 0;
      }
    }
  }
  entry = gen_callee2_00257c20(0x1c, 4);
  if ((R8U_A((void *) entry) + 0x10) != 0)
  {
    gen_callee_00384f44(R8U_P(R8U_A((void *) entry) + 0x10), object4);
    entry->f_14 = object4->f_4;
    entry->f_18 = object4->f_8;
  }
  gen_callee_0035b2b8(result, entry, value3, R8U_P(R8U_A((void *) value) + 4));
  value->f_14 = value->f_14 + 1;
  return entry;
}
