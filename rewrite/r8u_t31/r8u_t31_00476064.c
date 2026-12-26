/* GT PSP EBOOT 0x00476064 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00476064(GenObj_t31_arg0_93e6bf *object, GenObj_t31_arg1_3150dd *object2)
{
  s32 offset;
  u8 *handle;
  s32 offset2;
  u8 *handle2;
  s32 word;
  s32 word2;
  s32 word3;
  s32 word4;
  u8 *handle3;
  s32 offset3;
  s32 offset4;
  handle3 = R8U_P(object2->f_0);
  handle = R8U_P(object2->f_10);
  handle2 = R8U_P(object2->f_4);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_8)) + (-0xc))));
  object->f_4 = 0;
  offset3 = *((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))));
  offset4 = *((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc))));
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A(handle3) + (-0xc))));
  word4 = object2->f_24;
  word = object2->f_14;
  word2 = object2->f_18;
  word3 = object2->f_20;
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = object2->f_c;
  *((s32 *) R8U_P(R8U_P((((s32) R8U_A(object)) + offset3) + 8))) = word;
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset4))) = word2;
  GT_STORE_P(object->f_0 , handle3);
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))) = word3;
  object->f_8 = word4;
  gen_callee_004731d4(R8U_P(R8U_A((void *) object) + 0xc));
  gen_callee3_00450a7c(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_0)) + (-0xc))))), R8U_P(R8U_A((void *) object) + 0xc));
  return;
}
