/* GT PSP EBOOT 0x003d9790 - leaf helper */
#include "g2s_split.h"
u32 gen_g2s_split_003d9790(Arg0Object_55b50f *object)
{
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb428);
  GT_STORE_P(object->ptr_c , (void *) gen_tbl_004be760);
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004c1978);
  FUN_af41_00360654(gt_u32_from_ptr(object));
  return 0;
}
