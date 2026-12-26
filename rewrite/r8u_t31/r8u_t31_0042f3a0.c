/* GT PSP EBOOT 0x0042f3a0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_5c4f79 *r8u_t31_0042f3a0(GenObj_t31_arg0_5c4f79 *value, s32 value2, GenObj_t31_arg2_62d8de *value3, GenObj_t31_arg3_65e6e1 *object4)
{
  GenFrame_0042f3a0 frame;
  u32 *handle;
  void *handle2;
  GenObj_t31_arg0_5c4f79 *entry;
  u32 offset;
  u32 offset2;
  
  u32 result;
  if ((value2 == 0) && ((result = 0, R8U_A(value3) != (R8U_A((void *) value) + 4))))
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
      goto label_1;
  }
  result = 1;
  label_1:
  entry = gen_callee2_00257c20(0x18, 4);

  if ((R8U_A((void *) entry) + 0x10) != 0)
  {
    gen_callee_00384f44(R8U_P(R8U_A((void *) entry) + 0x10), object4);
    entry->f_14 = object4->f_4;
  }
  gen_callee_0035b2b8(result, entry, value3, R8U_P(R8U_A((void *) value) + 4));
  value->f_14 = value->f_14 + 1;
  return entry;
}
