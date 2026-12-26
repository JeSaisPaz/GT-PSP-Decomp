/* GT PSP EBOOT 0x0046f27c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0046f27c(GenObj_t31_arg0_f3a1b6 *object, u8 *object2, s32 value3)
{
  GenFrame_0046f27c frame;
  s32 state;
  u32 *handle;
  u32 offset;
  s32 offset2;
  offset2 = 0;
  if (0 < value3)
  {
    do
    {
      GT_STORE_P(frame.f_30 , R8U_P(R8U_A((void *) GT_LOAD_P(u32, object->f_8)) + object->f_c));
      handle = (void *) (&frame.f_30);
      if (((u32) (value3 - offset2)) < R8U_A(GT_LOAD_P(void, frame.f_30)))
      {
        handle = frame.f_2c;
      }
      if (GT_LOAD_P(void, frame.f_30) != 0)
      {
        frame.f_2c[0] = value3 - offset2;
        offset = *handle;
        gen_callee2_00375a88(object2, GT_LOAD_P(u32, object->f_8), offset);
        offset2 = offset2 + offset;
        GT_STORE_P(object->f_8 , R8U_P(R8U_A((void *) GT_LOAD_P(u32, object->f_8)) + offset));
        object2 = R8U_P(R8U_A((void *) object2) + offset);
        if (value3 <= offset2)
        {
          return offset2;
        }
      }
      state = GT_LOAD_FN(GenVfn_0046f27c_1, GT_LOAD_P(GenVt_0046f27c_object, object->f_0)->f_28)(object);
      if (state == (-1))
      {
        return offset2;
      }
      offset2 = offset2 + 1;
      *object2 = (s8) state;
      object2 = R8U_P(R8U_A((void *) object2) + 1);
    }
    while (offset2 < value3);
  }
  return offset2;
}
