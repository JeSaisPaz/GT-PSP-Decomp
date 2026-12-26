/* GT PSP EBOOT 0x004753c0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_004753c0(GenVtObj_t31_004d8314 *object)
{
  u8 *handle;
  u8 *handle2;
  s32 offset;
  gen_callee_00361660(&object->f_ac);
  handle = GT_LOAD_P(u32, gen_ptr_004d82fc);
  object->f_120 = 0;
  handle2 = GT_LOAD_P(u32, gen_ptr_004d8300);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle) + (-0xc))));
  object->f_11c = 0;
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))), R8U_A(handle2));
  GT_STORE_P(object->f_0 , gen_tbl_004d8314);
  object->f_ac = gen_tbl_004d8328;
  object->f_121 = 0;
  object->f_124 = 0;
  object->f_128 = 0;
  object->f_12c = 0;
  object->f_130 = 0;
  object->f_4 = 0;
  gen_callee_004731d4(R8U_P(R8U_A((void *) object) + 8));
  gen_callee4_00450a7c(&object->f_ac, R8U_P(R8U_A((void *) object) + 8));
  return;
}
