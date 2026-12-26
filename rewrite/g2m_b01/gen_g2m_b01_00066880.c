/* GT PSP EBOOT 0x00066880 - leaf helper */
#include "g2m_b01.h"
void gen_g2m_b01_00066880(Arg0Object_5b1c50 *object, u32 value2, u32 value3)
{
  (void) value3;
  (void) value2;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb710);
  FUN_00078644(((void *) object) + 0x64);
  FUN_00360654(object);
  return;
}
