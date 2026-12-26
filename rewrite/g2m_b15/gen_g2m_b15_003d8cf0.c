/* GT PSP EBOOT 0x003d8cf0 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003d8cf0(Arg0Object_53456b *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1ca0);
  GT_STORE_P(object->ptr_2c , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_84 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_58 , (void *) gen_tbl_004c2130);
  FUN_00121f98(object);
  FUN_1eba_00360654(object);
  return;
}
