/* GT PSP EBOOT 0x00476274 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00476274(GenObj_t31_arg0_7e9db2 *object, GenObj_t31_arg1_ac0e7e *object2, u32 value3, u32 value4)
{
  s32 offset;
  s32 offset2;
  GenObj_t31_00476274_tmp3 *entry;
  s32 word;
  s32 word2;
  u8 *handle;
  s32 *handle2;
  s32 word3;
  s32 word4;
  handle = R8U_P(object2->f_4);
  entry = GT_LOAD_P(GenObj_t31_00476274_tmp3, object2->f_10);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, object2->f_8)) + (-0xc))));
  object->f_4 = 0;
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12)))));
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))));
  word = object2->f_14;
  word2 = object2->f_18;
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = object2->f_c;
  *((s32 *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object))))) + 8))) = word;
  GT_STORE_P(object->f_0 , (void *) handle);
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))) = word2;
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00476274_tmp3, object->f_0)) + (-0xc)))));
  object->f_8 = object2->f_1c;
  gen_callee2_00450a7c(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object))), 0);
  word3 = object2->f_20;
  word4 = object2->f_24;
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00476274_tmp3, object2->f_0)) + (-0xc)))));
  GT_STORE_P(object->f_0 , GT_LOAD_P(GenObj_t31_00476274_tmp3, object2->f_0));
  handle2 = R8U_P(R8U_A((void *) object) + 0xc);
  *((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object))))) = word3;
  object->f_8 = word4;
  gen_callee_004731d4(handle2);
  gen_callee3_00450a7c(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00476274_tmp3, object->f_0)) + (-0xc))))), handle2);
  entry = gen_callee3_0047435c(handle2, value3, value4);
  if (entry == 0)
  {
    entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00476274_tmp3, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 4);
    return;
  }
  gen_callee2_00450cfc(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_00476274_tmp3, object->f_0)) + (-0xc))))), 0);
  return;
}
