/* GT PSP EBOOT 0x00094db4 - leaf helper */
#include "gen_sg2_hard1.h"
void gen_sg2_hard1_00094db4(VtableObject_sg2_hard1_004bf318 *object)
{
  VtableObject_sg2_hard1_004bf318 *object_ptr;
  FUN_000f546c(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004be0a8);
  object->u32_30 = 0;
  object->u32_34 = 0;
  object->u32_38 = 0;
  object->u32_3c = 0;
  object->u32_40 = 0;
  object_ptr = FUN_0035e344(0x10);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004be220);
  GT_STORE_P(object_ptr->ptr_c , object);
  object_ptr->u32_4 = 0;
  object_ptr->u32_8 = 0;
  GT_STORE_P(object->ptr_30 , (void *) object_ptr);
  object_ptr = FUN_0035e344(0x14);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004bf2d0);
  GT_STORE_P(object_ptr->ptr_4 , (void *) gen_tbl_004bf300);
  GT_STORE_P(object_ptr->ptr_8 , (void *) gen_tbl_004bf318);
  GT_STORE_P(object_ptr->ptr_c , (void *) gen_tbl_004bf32c);
  object_ptr->u32_10 = 0;
  GT_STORE_P(object->ptr_38 , (void *) object_ptr);
  return;
}
