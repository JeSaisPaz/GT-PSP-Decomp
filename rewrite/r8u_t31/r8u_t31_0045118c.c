/* GT PSP EBOOT 0x0045118c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0045118c(GenObj_t31_arg0_93e6bf *object, GenObj_t31_arg1_349717 *object2, u32 value3)
{
  s32 offset;
  u8 *handle;
  s32 offset2;
  s32 word;
  s32 word2;
  u8 *handle2;
  s32 offset3;
  s32 offset4;
  handle2 = R8U_P(object2->f_0);
  handle = R8U_P(object2->f_c);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_4)) + (-0xc))));
  object->f_4 = 0;
  offset3 = *((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))));
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc))));
  word = object2->f_10;
  word2 = object2->f_14;
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = object2->f_8;
  *((s32 *) R8U_P(R8U_P((((s32) R8U_A(object)) + offset3) + 8))) = word;
  GT_STORE_P(object->f_0 , handle2);
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))) = word2;
  offset4 = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object->f_0)) + (-0xc))));
  object->f_8 = object2->f_18;
  gen_callee_00450a7c(((s32) R8U_A(object)) + offset4, value3);
  return;
}
