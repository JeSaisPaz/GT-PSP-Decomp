/* GT PSP EBOOT 0x004489dc - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_004489dc(GenVtObj_t30_004d7870 *object, u32 value2, u32 value3, u32 value4)
{
  gen_callee_003276a4(object, value2, value3, value4);
  GT_STORE_P(object->f_0 , gen_tbl_004d3eb0);
  gen_callee_00448964(object);
  return;
}
