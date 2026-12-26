/* GT PSP EBOOT 0x00433a54 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_00433a54(GenObj_t31_arg0_e295ef *value, void *value2, void *value3)
{
  GenFrame_00433a54 frame;
  void *handle;
  handle = R8U_P(value->f_4_u32 - R8U_A(value3));
  gen_callee2_00375bac(value2, value3, handle);
  gen_callee2_00427f60(R8U_P(R8U_A((void *) value2) + R8U_A(handle)), value->f_4_u32, frame.f_30);
  value->f_4_u32 = value->f_4 - (((s32) (((void *) value3) - ((void *) value2))) & 0xfffffffcU);
  return value2;
}
