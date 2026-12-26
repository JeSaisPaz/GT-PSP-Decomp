/* GT PSP EBOOT 0x00360fc4 - leaf helper */
#include "gen_bulk2_33_h.h"

u32 gen_33_h_00360fc4(GenVtObj_33_h_004d8170 *object)
{
  GT_STORE_P(object->f_0 , gen_tbl_004d8170);
  gen_callee_0035dbc8(((void *) object) + 8);
  if ((((u8) object->f_c) != '\0') && (object->f_18 != 0))
  {
    gen_callee_0035dfc0(object->f_18);
  }
  return gen_callee_00358280(object);
}
