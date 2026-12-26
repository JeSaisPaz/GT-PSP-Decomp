/* GT PSP EBOOT 0x003aa450 - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_003aa450(Arg0Object_0cdc5e *object)
{
  Frame_003aa450 frame;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bec30);
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004bec4c);
  FUN_000a4420(object);
  FUN_003aa078(object->u32_20, object->u32_24, frame.slot_1f);
  if (object->u32_20 != 0)
  {
    FUN_00331254(object->u32_20);
  }
  FUN_003a8238(object->u32_14, object->u32_18, &frame.slot_20);
  if (object->u32_14 != 0)
  {
    FUN_00331254(object->u32_14);
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004beab0);
  GT_STORE_P(object->ptr_4 , (void *) gen_tbl_004bea98);
  return;
}
