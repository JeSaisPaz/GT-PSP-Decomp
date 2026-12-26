/* GT PSP EBOOT 0x0046ae0c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0046ae0c(u32 value, u32 value2, u32 value3, u32 value4, u32 value5)
{
  GenFrame_0046ae0c frame;
  void *handle;
  s32 state;
  s32 offset;
  s32 offset2;
  void *handle2;
  void *handle3;
  void *handle4;
  void *handle5;
  gen_callee_00470968(&frame.f_2c, value2, value3, &frame.f_2d);
  gen_callee_00470968(frame.f_28, value4, value5, &frame.f_2e);
  handle5 = R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c)) + (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c)) + (-0xc))))));
  handle4 = R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_28[0])) + (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_28[0])) + (-0xc))))));
  handle2 = GT_LOAD_P(u8, frame.f_28[0]);
  handle3 = GT_LOAD_P(u8, frame.f_2c);
  do
  {
    state = gen_callee_0035c864(value, handle3, handle2);
    if (state != 0)
    {
      label_1:
      if ((R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_28[0])) + (-0xc)))) != R8U_A(gen_arru8_00573498)) && ((handle2 = gen_callee2_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_28[0])) + (-4)), 0xffffffff), R8U_A(handle2) < 1)))
      {
        gen_callee_00470884((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_28[0])) + (-0xc))));
      }

      if ((R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c)) + (-0xc)))) != R8U_A(gen_arru8_00573498)) && ((handle2 = gen_callee2_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c)) + (-4)), 0xffffffff), R8U_A(handle2) < 1)))
      {
        gen_callee_00470884((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_2c)) + (-0xc))));
      }
      return state;
    }
    offset = gen_callee2_00331f60(handle3);
    offset2 = gen_callee2_00331f60(handle2);
    handle2 = R8U_P(R8U_A((void *) handle2) + offset2);
    handle = R8U_P(R8U_A(handle4) == R8U_A(handle2));
    if (R8U_A(handle5) == (R8U_A((void *) handle3) + offset))
    {
      if (!handle)
      {
        state = -1;
      }
      goto label_1;
    }
    handle3 = R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) handle3) + offset))) + 1);
    if (handle)
    {
      state = 1;
      goto label_1;
    }
    handle2 = R8U_P(R8U_A((void *) handle2) + 1);
  }
  while (1);
}
