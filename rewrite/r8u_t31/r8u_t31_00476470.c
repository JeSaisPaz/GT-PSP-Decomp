/* GT PSP EBOOT 0x00476470 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00476470(GenVtObj_t31_004d8454 *object, u32 value2, u32 value3)
{
  u8 *handle;
  u8 *handle2;
  u8 *handle3;
  u8 *handle4;
  u8 *handle5;
  GenVtObj_t31_004d8454 *entry;
  s32 offset;
  s32 offset2;
  s32 *handle6;
  gen_callee_00361660(&object->f_b0);
  handle3 = GT_LOAD_P(u32, gen_ptr_004d8430);
  handle2 = GT_LOAD_P(u32, gen_ptr_004d8428);
  handle = GT_LOAD_P(u32, gen_ptr_004d8424);
  object->f_124 = 0;
  offset2 = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-0xc))));
  object->f_4 = 0;
  handle5 = GT_LOAD_P(u32, gen_ptr_004d8438);
  handle4 = GT_LOAD_P(u32, gen_ptr_004d8434);
  handle2 = GT_LOAD_P(u32, gen_ptr_004d842c);
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) handle3) + (-0xc)))));
  offset = *((s32 *) R8U_P(R8U_P(R8U_A((void *) handle) + (-0xc))));
  object->f_b0 = (s32) R8U_A(gen_tbl_004d7088);
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset2))), R8U_A(handle2));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(R8U_A((void *) R8U_P(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object))))) + 8))), R8U_A(handle4));
  GT_STORE_P(object->f_0 , R8U_P((s32) R8U_A(handle)));
  GT_STORE_P(*((GT_PTR32(u8) *) R8U_P(R8U_P(((s32) R8U_A(object)) + offset))), R8U_A(handle5));
  handle = GT_LOAD_P(u32, gen_ptr_004d843c);
  object->f_120 = 0;
  entry = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenVtObj_t31_004d8454, object->f_0)) + (-0xc)))));
  object->f_8 = (s32) R8U_A(handle);
  object->f_125 = 0;
  object->f_128 = 0;
  object->f_12c = 0;
  object->f_130 = 0;
  object->f_134 = 0;
  gen_callee2_00450a7c(R8U_P(R8U_A((void *) entry) + ((s32) R8U_A(object))), 0);
  GT_STORE_P(object->f_0 , R8U_P((s32) R8U_A(gen_tbl_004d8454)));
  handle6 = R8U_P(R8U_A((void *) object) + 0xc);
  object->f_b0 = (s32) R8U_A(gen_tbl_004d847c);
  object->f_8 = (s32) R8U_A(gen_tbl_004d8468);
  gen_callee_004731d4(handle6);
  gen_callee4_00450a7c(&object->f_b0, handle6);
  entry = gen_callee3_0047435c(handle6, value2, value3);
  if (entry == 0)
  {
    entry = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenVtObj_t31_004d8454, object->f_0)) + (-0xc))))));
    gen_callee_00450cfc(entry, entry->f_14 | 4);
    return;
  }
  gen_callee2_00450cfc(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenVtObj_t31_004d8454, object->f_0)) + (-0xc))))), 0);
  return;
}
