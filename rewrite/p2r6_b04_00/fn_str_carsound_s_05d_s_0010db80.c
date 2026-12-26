/* GT PSP EBOOT 0x0010db80 - leaf helper */
#include "p2r6_b04_00.h"
void fn_str_carsound_s_05d_s_0010db80(Arg0Object_75cc4c *value, u32 value2, u32 value3, Arg3Object_707c61 *object4)
{
  Frame_0010db80 frame;
  LocalView_p2r6_b04_00_0010db80_ptr *object_ptr;
  u32 result;
  s32 index;
  s32 offset;
  LocalView_p2r6_b04_00_0010db80_obj2 *cursor;
  LocalView_p2r6_b04_00_0010db80_obj1 *scan_ptr;
  result = GT_LOAD_FN(Vcall_0010db80_2, GT_LOAD_P(Vtable_0010db80_object4, object4->ptr_0)->ptr_108)(object4, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3));
  index = GT_LOAD_FN(Vcall_0010db80_3, GT_LOAD_P(Vtable_0010db80_object4, object4->ptr_0)->ptr_10c)(object4);
  value->u8_31 = ((u8) index) & 3;
  FUN_3d1d_0033367c(frame.slot_50, 0x20, gen_str_0049d9bc, result, gen_arru8_004865f8);
  frame.slot_58 = 0;
  GT_STORE_P(frame.slot_54 , 0);
  FUN_003bc808(((void *) value) + 0x34, value3, frame.slot_50, value2, 0x10, &frame.slot_58);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj1, frame.slot_54);
  if ((GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj1, frame.slot_54) != 0) && ((scan_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj1, frame.slot_54))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj1, frame.slot_54))[1], (void *) ((void *) (((void *) scan_ptr) + (-1)))), scan_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0010db80_1, GT_LOAD_P(Vtable_0010db80_obj1, GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj1, frame.slot_54)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj1, frame.slot_54));
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010db80_1, GT_LOAD_P(Vtable_0010db80_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  FUN_055f_fix68384e_0033367c(frame.slot_50, 0x20, gen_str_0049d9d4, (void *) GT_LOAD_P(u8, gen_tbl_004d98e4[index]), result, gen_arru8_004865f8);
  frame.slot_60 = 0;
  GT_STORE_P(frame.slot_5c , 0);
  FUN_003bc808(((void *) value) + 0x3c, value3, frame.slot_50, value2, 0x10, &frame.slot_60);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj2, frame.slot_5c);
  if ((GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj2, frame.slot_5c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj2, frame.slot_5c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj2, frame.slot_5c))[1], (void *) ((void *) (((void *) cursor) + (-1)))), cursor == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_0010db80_1, GT_LOAD_P(Vtable_0010db80_obj2, GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj2, frame.slot_5c)->ptr_0)->ptr_8)(GT_LOAD_P(LocalView_p2r6_b04_00_0010db80_obj2, frame.slot_5c));
    index = object_ptr->s32_8;
    object_ptr->s32_8 = index + (-1);
    if (index == 1)
    {
      GT_LOAD_FN(Vcall_0010db80_1, GT_LOAD_P(Vtable_0010db80_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  return;
}
