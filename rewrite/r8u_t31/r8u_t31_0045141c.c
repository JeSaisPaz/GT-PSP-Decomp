/* GT PSP EBOOT 0x0045141c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 r8u_t31_0045141c(GenObj_t31_arg0_e3eba1 *object)
{
  u8 *handle;
  u8 *handle2;
  u8 *handle3;
  s32 offset;
  s32 offset2;
  handle3 = GT_LOAD_P(u32, gen_ptr_004d70f0);
  handle2 = GT_LOAD_P(u32, gen_ptr_004d70e8);
  handle = GT_LOAD_P(u32, gen_ptr_004d70e4);
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u32, gen_ptr_004d70ec)) + (-0xc))));
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(u32, gen_ptr_004d70e4)) + (-0xc))));
  GT_STORE_P(object->f_8 , GT_LOAD_P(u32, gen_ptr_004d70ec));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P((((s32) R8U_A(object)) + offset) + 8))), R8U_A(handle3));
  object->f_4 = 0;
  GT_STORE_P(object->f_0 , handle);
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))), R8U_A(handle2));
  GT_STORE_P(object->f_c , gen_tbl_004d7088);
  return gen_callee_0036143c(&object->f_c);
}
