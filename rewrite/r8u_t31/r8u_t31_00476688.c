/* GT PSP EBOOT 0x00476688 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00476688(GenObj_t31_arg0_ac135f *object, GenObj_t31_arg1_74176e *object2)
{
  s32 offset;
  s32 word;
  s32 word2;
  word2 = object2->f_24;
  word = object2->f_20;
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_0)) + (-0xc))));
  GT_STORE_P(object->f_0 , GT_LOAD_P(void, object2->f_0));
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = word;
  object->f_8 = word2;
  gen_callee_004746b4(R8U_P(R8U_A((void *) object) + 0xc));
  gen_callee_004513b0(object, R8U_P(R8U_A((void *) object2) + 4));
  return;
}
