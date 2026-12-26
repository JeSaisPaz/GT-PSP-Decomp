/* GT PSP EBOOT 0x004513b0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_004513b0(GenObj_t31_arg0_e0f9dc *object, GenObj_t31_arg1_08aca5 *object2)
{
  s32 offset;
  s32 offset2;
  s32 word;
  u8 *handle;
  u8 *handle2;
  s32 word2;
  handle = R8U_P(object2->f_c);
  handle2 = R8U_P(object2->f_4);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))));
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A(handle2) + (-0xc))));
  word2 = object2->f_8;
  word = object2->f_10;
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_0)) + (-0xc)))))))) = object2->f_14;
  object->f_4 = 0;
  GT_STORE_P(object->f_8 , handle);
  *((s32 *) R8U_P(R8U_P((((s32) R8U_A(object)) + offset) + 8))) = word;
  GT_STORE_P(object->f_0 , handle2);
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))) = word2;
  return;
}
