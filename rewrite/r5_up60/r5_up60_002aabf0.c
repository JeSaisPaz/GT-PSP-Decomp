/* GT PSP EBOOT 0x002aabf0 - leaf helper */
#include "r5_up60.h"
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

void r5_up60_002aabf0(GenObj_up60_arg0_d14005 *object, s32 *object2, void *value3, u32 value4, void *value5, u32 value6)
{
  s32 state;
  gen_callee_3757f5_00257828(object);
  GT_STORE_P(object->f_0 , gen_tbl_004d15e8);
  state = 0;
  if ((*object2) != 0)
  {
    state = *object2;
  }
  object->f_c = state;
  if (state != 0)
  {
    gen_callee_7ab760_00257a08(state);
  }
  gen_callee_8df3e8_0026572c(((void *) object) + 0x10, value3);
  object->f_14 = value4;
  gen_callee_87e217_00384f44(((void *) object) + 0x18, value5);
  object->f_1c = value6;
  object->f_20 = 0;
  return;
}
