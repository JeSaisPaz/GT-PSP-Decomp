/* GT PSP EBOOT 0x004752ec - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_004752ec(GenObj_t31_arg0_f56df3 *object, GenObj_t31_arg1_632f36 *object2)
{
  s32 offset;
  s32 offset2;
  s32 word;
  u8 *handle;
  handle = R8U_P(object2->f_0);
  word = object2->f_c;
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_4)) + (-0xc))));
  object->f_4 = 0;
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))));
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = object2->f_8;
  GT_STORE_P(object->f_0 , handle);
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))) = word;
  gen_callee_004731d4(R8U_P(R8U_A((void *) object) + 8));
  gen_callee3_00450a7c(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_0)) + (-0xc))))), R8U_P(R8U_A((void *) object) + 8));
  return;
}
