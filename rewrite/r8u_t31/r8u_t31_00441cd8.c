/* GT PSP EBOOT 0x00441cd8 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00441cd8(GenVtObj_t31_004d38f8 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004bb428);
  ((u32 *) (void *) object)[-0x35] = R8U_A(gen_tbl_004d38f8);
  gen_callee_002f712c();
  return;
}
