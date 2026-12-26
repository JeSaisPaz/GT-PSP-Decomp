/* GT PSP EBOOT 0x0043bbbc - leaf helper */
#include "r8u_t19.h"

void r8u_t19_0043bbbc(GenObj_t19_arg0_b293d0 *object, GenObj_t19_arg1_d98590 *object2)
{
  object->f_0 = GT_LOAD_P(GenObj_t19_arg0_b293d0, object2->f_0)->f_0;
  object->f_4 = GT_LOAD_P(GenObj_t19_arg0_b293d0, object2->f_0)->f_4;
  object->f_8 = GT_LOAD_P(GenObj_t19_arg0_b293d0, object2->f_0)->f_8;
  object->f_c = GT_LOAD_P(GenObj_t19_arg0_b293d0, object2->f_0)->f_c;
  return;
}
