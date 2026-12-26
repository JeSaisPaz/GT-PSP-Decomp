/* GT PSP EBOOT 0x004754cc - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_004754cc(GenObj_t31_arg0_f86ec9 *object, GenObj_t31_arg1_427ff0 *object2, u32 value3, u32 value4)
{
  GenObj_t31_004754cc_tmp *entry;
  s32 offset;
  u8 *handle;
  s32 word;
  s32 *handle2;
  handle2 = R8U_P(R8U_A((void *) object) + 8);
  handle = R8U_P(object2->f_0);
  word = object2->f_c;
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004754cc_tmp, object2->f_4)) + (-0xc)))));
  object->f_4 = 0;
  offset = *((s32 *) R8U_P(R8U_P(R8U_A(handle) + (-0xc))));
  *((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object))))) = object2->f_8;
  GT_STORE_P(object->f_0 , (void *) handle);
  *((s32 *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))) = word;
  gen_callee_004731d4(handle2);
  gen_callee3_00450a7c(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004754cc_tmp, object->f_0)) + (-0xc))))), handle2);
  entry = gen_callee3_0047435c(handle2, value3, value4 | 8);
  if (entry == 0)
  {
    entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004754cc_tmp, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 4);
    return;
  }
  gen_callee2_00450cfc(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_004754cc_tmp, object->f_0)) + (-0xc))))), 0);
  return;
}
