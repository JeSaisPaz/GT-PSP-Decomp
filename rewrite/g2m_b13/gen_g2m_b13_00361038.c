/* GT PSP EBOOT 0x00361038 - leaf helper */
#include "g2m_b13.h"
void gen_g2m_b13_00361038(Arg0Object_1b32f2 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d8170);
  FUN_0035dbc8(((void *) object) + 8);
  if ((object->u8_c != '\0') && (object->u32_18 != 0))
  {
    thunk_FUN_a5ae_00360654(object->u32_18);
  }
  FUN_00358280(object);
  return;
}
