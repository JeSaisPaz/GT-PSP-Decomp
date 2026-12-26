/* GT PSP EBOOT 0x00451284 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00451284(GenObj_t31_arg0_cfebe3 *object, u32 value2)
{
  u8 *handle;
  u8 *handle2;
  s32 offset;
  s32 offset2;
  gen_callee_00361660(&object->f_c);
  handle2 = GT_LOAD_P(u32, gen_ptr_004d70ec);
  handle = GT_LOAD_P(u32, gen_ptr_004d70e4);
  object->f_80 = 0;
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle) + (-0xc))));
  object->f_4 = 0;
  handle = GT_LOAD_P(u32, gen_ptr_004d70f0);
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-0xc))));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))), R8U_A(GT_LOAD_P(u32, gen_ptr_004d70e8)));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P((((s32) R8U_A(object)) + offset2) + 8))), R8U_A(handle));
  GT_STORE_P(object->f_0 , gen_tbl_004d710c);
  GT_STORE_P(object->f_c , gen_tbl_004d7134);
  GT_STORE_P(object->f_8 , gen_tbl_004d7120);
  object->f_7c = 0;
  object->f_81 = 0;
  object->f_84 = 0;
  object->f_88 = 0;
  object->f_8c = 0;
  object->f_90 = 0;
  gen_callee2_00450a7c(&object->f_c, value2);
  return;
}
