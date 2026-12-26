/* GT PSP EBOOT 0x00438ce0 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void gen_t30_00438ce0(GenVtObj_t30_004d7870 *object, u32 value2, u32 value3)
{
  gen_callee_00320954(object, value2, 0x2000, value3);
  GT_STORE_P(object->f_0 , gen_tbl_004d2790);
  return;
}
