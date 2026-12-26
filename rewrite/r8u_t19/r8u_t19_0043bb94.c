/* GT PSP EBOOT 0x0043bb94 - leaf helper */
#include "r8u_t19.h"

void r8u_t19_0043bb94(GenObj_t19_arg0_5f8e73 *object, GenObj_t19_arg1_eba1f8 *object2)
{
  object->f_0 = GT_LOAD_P(GenObj_t19_arg0_5f8e73, object2->f_0)->f_0;
  object->f_4 = GT_LOAD_P(GenObj_t19_arg0_5f8e73, object2->f_0)->f_4;
  object->f_8 = GT_LOAD_P(GenObj_t19_arg0_5f8e73, object2->f_0)->f_8;
  return;
}
