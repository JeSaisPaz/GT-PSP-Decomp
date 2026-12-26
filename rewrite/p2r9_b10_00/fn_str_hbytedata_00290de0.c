/* GT PSP EBOOT 0x00290de0 - leaf helper */
#include "p2r9_b10_00.h"
void fn_str_hbytedata_00290de0(u32 value, u32 value2, s32 value3, Arg3Object_2a13f7 *object4)
{
  Frame_00290de0 frame;
  LocalView_p2r9_b10_00_00290de0_tmp *object_ptr;
  u32 result;
  u32 call_result;
  LocalView_p2r9_b10_00_00290de0_obj1 *item_ptr;
  FnPtr_00290de0_ptr2 data_word;
  Vtable_00290de0_ptr *node_ptr;
  (void) value;
  if (value3 == 1)
  {
    item_ptr = GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, object4->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ae11c);
    }
    /* bnel s0,zero / lw v1,(s0): slot 0xd4 of the item's own vtable */
    node_ptr = GT_LOAD_P(Vtable_00290de0_ptr, item_ptr->ptr_0);
    object_ptr = (void *) GT_LOAD_FN(Vcall_00290de0_1, node_ptr->ptr_d4)(item_ptr);
    if (object_ptr != 0)
    {
      FUN_00290da0(&frame.slot_30, value2);
      if (GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, frame.slot_30) == 0)
      {
        FUN_00257b7c(gen_str_004ae180);
        object_ptr = 0;
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(Vtable_00290de0_ptr, GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, frame.slot_30)->ptr_0);
      }
      item_ptr = GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, object4->ptr_0);
      data_word = GT_LOAD_FN(FnPtr_00290de0_ptr2, node_ptr->ptr_e0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ae11c);
      }
      result = GT_LOAD_FN(Vcall_00290de0_2, GT_LOAD_P(Vtable_00290de0_ptr, item_ptr->ptr_0)->ptr_dc)(item_ptr, 0);
      item_ptr = GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, object4->ptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ae11c);
      }
      call_result = GT_LOAD_FN(Vcall_00290de0_3, GT_LOAD_P(Vtable_00290de0_ptr, item_ptr->ptr_0)->ptr_d8)(item_ptr);
      (*data_word)(GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, frame.slot_30), 0, result, call_result);
      FUN_002579ec(&frame.slot_30);
    }
  }
  else
    if (value3 == 2)
  {
    /* a0 = sp+4: 0x290da0 fills slot_2c[0] (branch 1 passes &slot_30 the same way) */
    FUN_0670_fix2961ab_00290da0(frame.slot_2c, value2);
    if (GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_tmp, frame.slot_2c[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ae180);
    }
    item_ptr = GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, object4->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ae11c);
    }
    result = GT_LOAD_FN(Vcall_00290de0_3, GT_LOAD_P(Vtable_00290de0_ptr, item_ptr->ptr_0)->ptr_3c)(item_ptr);
    GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_tmp, frame.slot_2c[0])->u32_20 = result;
    if (GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_tmp, frame.slot_2c[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ae180);
    }
    /* second getter: slot 0x3c of object4->ptr_4's own vtable */
    item_ptr = GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_obj1, object4->ptr_4);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ae11c);
    }
    result = GT_LOAD_FN(Vcall_00290de0_3, GT_LOAD_P(Vtable_00290de0_ptr, item_ptr->ptr_0)->ptr_3c)(item_ptr);
    FUN_002908a8(GT_LOAD_P(LocalView_p2r9_b10_00_00290de0_tmp, frame.slot_2c[0]), result);
    FUN_002579ec(frame.slot_2c);
  }
  return;
}
