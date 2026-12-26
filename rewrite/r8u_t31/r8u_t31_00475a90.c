/* GT PSP EBOOT 0x00475a90 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00475a90(GenVtObj_t31_004d8374 *object)
{
  u8 *handle;
  u8 *handle2;
  s32 offset;
  gen_callee_00361660(&object->f_a8);
  handle = GT_LOAD_P(u32, gen_ptr_004d835c);
  object->f_11c = 0;
  handle2 = GT_LOAD_P(u32, gen_ptr_004d8360);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle) + (-0xc))));
  object->f_118 = 0;
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))), R8U_A(handle2));
  GT_STORE_P(object->f_0 , gen_tbl_004d8374);
  object->f_a8 = gen_tbl_004d8388;
  object->f_11d = 0;
  object->f_120 = 0;
  object->f_124 = 0;
  object->f_128 = 0;
  object->f_12c = 0;
  gen_callee_004731d4(R8U_P(R8U_A((void *) object) + 4));
  gen_callee4_00450a7c(&object->f_a8, R8U_P(R8U_A((void *) object) + 4));
  return;
}
