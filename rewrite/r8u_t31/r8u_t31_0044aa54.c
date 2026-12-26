/* GT PSP EBOOT 0x0044aa54 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_0044aa54(GenObj_t31_arg0_5c4f79 *value, s32 value2, GenObj_t31_arg2_62d8de *value3, GenObj_t31_arg3_ca5ef5 *object4)
{
  GenFrame_0044aa54 frame;
  u32 *handle;
  void *handle2;
  void *handle3;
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
    handle3 = R8U_P(offset - offset2);
    if (handle2 != 0)
    {
      handle3 = handle2;
    }
    if ((-1) < ((s32) R8U_A(handle3)))
      goto label_1;
  }
  result = 1;
  label_1:
  handle3 = gen_callee_0035e344(0x18);

  if ((R8U_A((void *) handle3) + 0x10) != 0)
  {
    gen_callee_0047064c(R8U_P(R8U_A((void *) handle3) + 0x10), R8U_A(object4));
    gen_callee_0047064c(R8U_P(R8U_A((void *) handle3) + 0x14), R8U_P(R8U_A((void *) object4) + 4));
  }
  gen_callee2_0035b2b8(result, handle3, value3, R8U_P(R8U_A((void *) value) + 4));
  value->f_14 = value->f_14 + 1;
  return handle3;
}
