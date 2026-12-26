/* GT PSP EBOOT 0x0042f360 - leaf helper */
#include "r8u_t30.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenVtObj_t30_004d7870 *gen_t30_0042f360(GenVtObj_t30_004d7870 *object, void *value2)
{
  GT_STORE_P(object->f_0 , gen_arru8_00570fdc);
  gen_callee_0042d3b4(value2, object);
  return object;
}
