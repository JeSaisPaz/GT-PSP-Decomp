/* GT PSP EBOOT 0x00454f44 - leaf helper */
#include "r8u_t25.h"

void r8u_t25_00454f44(GenObj_t25_arg0_0ee358 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d7ab8);
  if (object->f_43 != '\0')
  {
    if (object->f_8 != 0)
    {
      gen_callee_00360654(object->f_8);
    }
    if (object->f_14 != 0)
    {
      gen_callee_00360654(object->f_14);
    }
    if (object->f_1c != 0)
    {
      gen_callee_00360654(object->f_1c);
    }
    if (object->f_24 != 0)
    {
      gen_callee_00360654(object->f_24);
    }
  }
  gen_callee_00358280(object);
  gen_callee2_00360654(object);
  return;
}
