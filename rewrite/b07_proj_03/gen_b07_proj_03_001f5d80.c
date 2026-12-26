/* GT PSP EBOOT 0x001f5d80 - leaf helper */
#include "b07_proj_03.h"
void gen_b07_proj_03_001f5d80(Arg0Object_202151 *object, Arg1Object_9d3597 *value2)
{
  Frame_001f5d80 frame;
  Arg1Object_9d3597 *object_ptr;
  u8 *aux_ptr;
  object->s32_0 = 0;
  GT_STORE_P(object->ptr_4 , 0);
  GT_STORE_P(object->ptr_8 , 0);
  aux_ptr = fn_str_pdi_ablock_edc6_00331840(0x10, 0x20);
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  GT_STORE_P(object->ptr_4 , aux_ptr);
  GT_STORE_P(object->ptr_8 , ((void *) aux_ptr) + 0x20);
  frame.slot_40 = 0x3f800000;
  frame.slot_34 = 0x3f800000;
  frame.slot_38 = 0x3f800000;
  frame.slot_3c = 0x3f800000;
  frame.slot_30 = 0xffffffff;
  FUN_994a_003e2028(aux_ptr, 1, &frame.slot_40, frame.slot_50);
  object_ptr = GT_LOAD_P(void, object->voidptr_0);
  object->s32_c = -1;
  GT_STORE_P(object->ptr_4 , ((void *) object_ptr) + 0x20);
  if (object_ptr != value2)
  {
    FUN_001601c4(object_ptr, value2);
    object_ptr->u32_10 = value2->u32_10;
  }
  return;
}
