/* GT PSP EBOOT 0x0046f160 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0046f160(GenObj_t31_arg0_f27fa4 *object, u8 *object2, s32 value3)
{
  GenFrame_0046f160 frame;
  u8 result;
  void *handle;
  u32 *handle2;
  u32 offset;
  s32 offset2;
  offset2 = 0;
  if (value3 < 1)
  {
    return 0;
  }
  handle = GT_LOAD_P(void, object->f_14);
  while (1)
  {
    GT_STORE_P(frame.f_30 , R8U_P(R8U_A((void *) handle) + object->f_18));
    handle2 = (void *) (&frame.f_30);
    if (((u32) (value3 - offset2)) < R8U_A(GT_LOAD_P(void, frame.f_30)))
    {
      handle2 = frame.f_2c;
    }
    if (GT_LOAD_P(void, frame.f_30) != 0)
    {
      frame.f_2c[0] = value3 - offset2;
      offset = *handle2;
      gen_callee5_00375a88(handle, object2, offset);
      offset2 = offset2 + offset;
      GT_STORE_P(object->f_14 , R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_14)) + offset));
      object2 = R8U_P(R8U_A((void *) object2) + offset);
      if (value3 <= offset2)
      {
        return offset2;
      }
    }
    result = *object2;
    object2 = R8U_P(R8U_A((void *) object2) + 1);
    handle = R8U_P(GT_LOAD_FN(GenVfn_0046f160_1, GT_LOAD_P(GenVt_0046f160_object, object->f_0)->f_34)(object, result));
    if (R8U_A(handle) == (-1))
      break;
    offset2 = offset2 + 1;
    if (value3 <= offset2)
    {
      return offset2;
    }
    handle = GT_LOAD_P(void, object->f_14);
  }

  return offset2;
}
