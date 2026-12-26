/* GT PSP EBOOT 0x004565f4 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 gen_t30_004565f4(GenVtObj_t30_004d7870 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d7870);
  gen_callee_0035dbc8(((void *) object) + 8);
  return gen_callee_00358280(object);
}
