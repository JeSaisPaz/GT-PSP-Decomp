/* GT PSP EBOOT 0x002b60bc - leaf helper */
#include "r5_up93.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void r5_up93_002b60bc(GenObj_up93_arg0_3ece89 *object, u32 value2)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d1fb8);
  GT_STORE_P(object->f_8_ptr1 , object);
  GT_STORE_P(object->f_4 , GT_LOAD_P(void, gen_ptr_00573180));
  GT_STORE_P(gen_ptr_00573180 , &object->f_4);
  gen_callee_a408f8_00438138(((void *) object) + 0xc, object);
  object->f_18 = value2;
  return;
}
