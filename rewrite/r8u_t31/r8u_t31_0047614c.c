/* GT PSP EBOOT 0x0047614c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0047614c(GenVtObj_t31_004d8454 *object)
{
  u8 *handle;
  u8 *handle2;
  u8 *handle3;
  u8 *handle4;
  s32 offset;
  s32 offset2;
  s32 offset3;
  gen_callee_00361660(&object->f_b0);
  handle3 = GT_LOAD_P(u32, gen_ptr_004d8430);
  handle2 = GT_LOAD_P(u32, gen_ptr_004d8428);
  handle = GT_LOAD_P(u32, gen_ptr_004d8424);
  object->f_124 = 0;
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-0xc))));
  object->f_4 = 0;
  handle4 = GT_LOAD_P(u32, gen_ptr_004d8438);
  handle2 = GT_LOAD_P(u32, gen_ptr_004d8434);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle3) + (-0xc))));
  offset3 = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle) + (-0xc))));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))), R8U_A(GT_LOAD_P(u32, gen_ptr_004d842c)));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P((((s32) R8U_A(object)) + offset) + 8))), R8U_A(handle2));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset3))), R8U_A(handle4));
  GT_STORE_P(object->f_0 , gen_tbl_004d8454);
  object->f_b0 = gen_tbl_004d847c;
  object->f_8 = gen_tbl_004d8468;
  object->f_120 = 0;
  object->f_125 = 0;
  object->f_128 = 0;
  object->f_12c = 0;
  object->f_130 = 0;
  object->f_134 = 0;
  gen_callee_004731d4(R8U_P(R8U_A((void *) object) + 0xc));
  gen_callee4_00450a7c(&object->f_b0, R8U_P(R8U_A((void *) object) + 0xc));
  return;
}
