/* GT PSP EBOOT 0x00475cd0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00475cd0(GenVtObj_t31_004d8374 *object, u32 value2, u32 value3)
{
  u8 *handle;
  u8 *handle2;
  GenVtObj_t31_004d8374 *entry;
  s32 *handle3;
  handle3 = R8U_P(R8U_A((void *) object) + 4);
  gen_callee_00361660(&object->f_a8);
  handle = GT_LOAD_P(u32, gen_ptr_004d835c);
  object->f_11c = 0;
  handle2 = GT_LOAD_P(u32, gen_ptr_004d8360);
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) handle) + (-0xc)))));
  object->f_118 = 0;
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object))))), R8U_A(handle2));
  GT_STORE_P(object->f_0 , R8U_P((s32) R8U_A(gen_tbl_004d8374)));
  object->f_a8 = (s32) R8U_A(gen_tbl_004d8388);
  object->f_11d = 0;
  object->f_120 = 0;
  object->f_124 = 0;
  object->f_128 = 0;
  object->f_12c = 0;
  gen_callee_004731d4(handle3);
  gen_callee4_00450a7c(&object->f_a8, handle3);
  entry = gen_callee3_0047435c(handle3, value2, value3 | 0x10);
  if (entry == 0)
  {
    entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenVtObj_t31_004d8374, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 4);
    return;
  }
  gen_callee2_00450cfc(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenVtObj_t31_004d8374, object->f_0)) + (-0xc))))), 0);
  return;
}
