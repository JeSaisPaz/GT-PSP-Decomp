/* GT PSP EBOOT 0x00451c24 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00451c24(GenObj_t31_arg1_f56df3 *object, GenObj_t31_arg1_f56df3 *object2, u32 value3)
{
  s32 offset;
  s32 word;
  word = object2->f_4;
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_0)) + (-0xc))));
  GT_STORE_P(object->f_0 , GT_LOAD_P(void, object2->f_0));
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = word;
  object->f_4 = 0;
  gen_callee_00450a7c(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_0)) + (-0xc))))), value3);
  return;
}
