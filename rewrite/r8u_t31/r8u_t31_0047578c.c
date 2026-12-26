/* GT PSP EBOOT 0x0047578c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0047578c(GenObj_t31_arg0_f56df3 *object, GenObj_t31_arg1_1d5151 *object2)
{
  s32 offset;
  s32 word;
  s32 word2;
  s32 offset2;
  word = object2->f_c;
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_0)) + (-0xc))));
  GT_STORE_P(object->f_0 , GT_LOAD_P(void, object2->f_0));
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = word;
  gen_callee_004746b4(R8U_P(R8U_A((void *) object) + 8));
  word2 = object2->f_8;
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_4)) + (-0xc))));
  GT_STORE_P(object->f_0 , GT_LOAD_P(void, object2->f_4));
  object->f_4 = 0;
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))) = word2;
  return;
}
