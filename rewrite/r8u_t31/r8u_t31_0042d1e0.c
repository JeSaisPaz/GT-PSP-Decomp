/* GT PSP EBOOT 0x0042d1e0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_0042d1e0(GenObj_t31_arg0_8bd0b0 *value, void *value2, void *value3)
{
  GenFrame_0042d1e0 frame;
  void *handle;
  void *handle2;
  s32 offset;
  void *handle3;
  handle3 = R8U_P((R8U_A((void *) value3) + value->f_4) >> 2);
  handle2 = value2;
  if (0 < R8U_A(handle3))
  {
    offset = 0;
    handle = value3;
    do
    {
      offset = offset + 1;
      gen_callee_003815e0(handle2, handle);
      handle = R8U_P(R8U_A((void *) handle) + 4);
      handle2 = R8U_P(R8U_A((void *) handle2) + 4);
    }
    while (R8U_A(handle3) != offset);
  }
  gen_callee2_0042c9e8(handle2, R8U_A(GT_LOAD_P(void, value->f_4_ptr)), frame.f_40);
  GT_STORE_P(value->f_4_ptr , R8U_P(value->f_4 - (((s32) (((void *) value3) - ((void *) value2))) & 0xfffffffcU)));
  return value2;
}
