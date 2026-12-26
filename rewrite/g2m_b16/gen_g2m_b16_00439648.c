/* GT PSP EBOOT 0x00439648 - leaf helper */
#include "g2m_b16.h"
u32 gen_g2m_b16_00439648(Arg0Object_5b1c50 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d2970);
  thunk_FUN_003306b4(((void *) object) + 0x60);
  return FUN_002bc194(object);
}
