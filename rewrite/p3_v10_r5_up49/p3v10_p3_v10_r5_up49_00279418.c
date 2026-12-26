/* GT PSP EBOOT 0x00279418 - leaf helper */
#include "p3_v10_r5_up49.h"
u32 p3v10_p3_v10_r5_up49_00279418(u32 value, u32 value2)
{
  Frame_00279418 frame;
  LocalView_p3_v10_r5_up49_00279418_ptr *object_ptr;
  u32 *aux_ptr;
  object_ptr = FUN_0035e344(0x2c);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004cdf30);
  FUN_00272aa0(((void *) object_ptr) + 4);
  GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d0108);
  aux_ptr = &object_ptr->u32_10;
  frame.slot_30[0] = value2;
  thunk_FUN_00257ab8(((void *) object_ptr) + 8, frame.slot_30);
  GT_STORE_P(object_ptr->ptr_18 , (void *) ((void *) aux_ptr));
  GT_STORE_P(object_ptr->ptr_1c , aux_ptr);
  object_ptr->u32_20 = 0;
  object_ptr->u32_10 = 0;
  object_ptr->u32_14 = 0;
  object_ptr->u32_24 = 0;
  object_ptr->u32_28 = 0;
  FUN_002791f8(value2, ((void *) object_ptr) + 0xc);
  GT_STORE_P(object_ptr->ptr_28 , (void *) ((void *) aux_ptr));
  object_ptr->u32_24 = object_ptr->u32_18;
  FUN_002811cc(value, object_ptr);
  return value;
}
