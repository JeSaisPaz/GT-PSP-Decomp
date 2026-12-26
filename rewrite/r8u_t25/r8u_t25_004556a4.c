/* GT PSP EBOOT 0x004556a4 - leaf helper */
#include "r8u_t25.h"

void r8u_t25_004556a4(GenObj_t25_arg0_7c1501 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d7ad8);
  if (object->f_64 != '\0')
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
  }
  gen_callee_00358280(object);
  gen_callee2_00360654(object);
  return;
}
