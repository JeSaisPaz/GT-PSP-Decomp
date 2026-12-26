/* GT PSP EBOOT 0x003d9408 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003d9408(Arg0Object_91c458 *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1ec0);
  GT_STORE_P(object->ptr_1c , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_cc , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_a0 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_74 , (void *) gen_tbl_004c2130);
  GT_STORE_P(object->ptr_48 , (void *) gen_tbl_004c2130);
  FUN_00121f98(object);
  FUN_1eba_00360654(object);
  return;
}
