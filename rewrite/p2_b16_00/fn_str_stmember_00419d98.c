/* GT PSP EBOOT 0x00419d98 - leaf helper */
#include "p2_b16_00.h"
u32 fn_str_stmember_00419d98(Arg0Object_0c14b1 *value)
{
  u8 *value_bytes = (u8 *) value;
  Frame_00419d98 frame;
  s32 offset;
  LocalView_p2_b16_00_00419d98_ptr *object_ptr;
  LocalView_p2_b16_00_00419d98_tmp2 *item_ptr;
  LocalView_p2_b16_00_00419d98_tmp3 *node_ptr;
  LocalView_p2_b16_00_00419d98_tmp4 *record_ptr;
  u32 *aux_ptr;
  LocalView_p2_b16_00_00419d98_ptr3 *owner_ptr;
  void *temp_ptr;
  owner_ptr = (void *) (&value->ptr_14);
  FUN_00294c1c(frame.slot_40, 2);
  item_ptr = GT_LOAD_P(LocalView_p2_b16_00_00419d98_tmp2, value->ptr_14);
  record_ptr = GT_LOAD_P(LocalView_p2_b16_00_00419d98_tmp4, value->ptr_8);
  if (record_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab5e0);
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2_b16_00_00419d98_tmp2, item_ptr->ptr_14);
  if (node_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab594);
    node_ptr = 0;
  }
  else
  {
    node_ptr = GT_LOAD_P(LocalView_p2_b16_00_00419d98_tmp3, node_ptr->ptr_10);
  }
  offset = record_ptr->s32_1c;
  if (record_ptr->s32_1c == 0)
  {
    if (GT_LOAD_P(LocalView_p2_b16_00_NestedView_00419d98_1, record_ptr->ptr_18) == 0)
    {
      FUN_00257b7c(gen_str_004ab540);
      offset = 0;
    }
    else
    {
      offset = GT_LOAD_P(LocalView_p2_b16_00_NestedView_00419d98_1, record_ptr->ptr_18)->s32_c;
    }
  }
  record_ptr = GT_LOAD_P(void, owner_ptr->voidptr_0);
  aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b16_00_00419d98_ptr, frame.slot_40[0])->voidptr_14);
  object_ptr = FUN_00257c20(0x18, 4);
  FUN_00272acc(object_ptr);
  GT_STORE_P(object_ptr->ptr_0 , gen_tbl_004b2b88);
  FUN_6c6e_0026572c(((void *) object_ptr) + 0x14, ((void *) record_ptr) + 0x10);
  GT_STORE_P(frame.slot_50 , object_ptr);
  thunk_FUN_6c6e_00272ab4(&frame.slot_44, &frame.slot_50);
  if (aux_ptr != (&frame.slot_44))
  {
    FUN_00257ad8(aux_ptr, frame.slot_44);
  }
  FUN_002579ec(&frame.slot_44);
  item_ptr = GT_LOAD_P(LocalView_p2_b16_00_00419d98_tmp2, item_ptr->ptr_14);
  object_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b16_00_00419d98_ptr, frame.slot_40[0])->voidptr_14)) + 4);
  if (item_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab594);
  }
  record_ptr = GT_LOAD_P(LocalView_p2_b16_00_00419d98_tmp4, value->ptr_8);
  if (record_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab5e0);
  }
  FUN_02f4_00253b54(&frame.slot_4c, ((void *) item_ptr) + 0xc, &record_ptr->ptr_18, ((void *) node_ptr) + offset);
  if (frame.slot_4c == 0)
  {
    FUN_00257b7c(gen_str_004ab5e0);
  }
  FUN_00252884(&frame.slot_48, frame.slot_4c);
  if (((void *) object_ptr) != (&frame.slot_48))
  {
    FUN_00257ad8(object_ptr, frame.slot_48);
  }
  FUN_002579ec(&frame.slot_48);
  FUN_4202_002579ec(&frame.slot_4c);
  if (((void *) (value_bytes + 4)) != frame.slot_40)
  {
    FUN_b3b3_00257ad8((void *) (value_bytes + 4), GT_LOAD_P(LocalView_p2_b16_00_00419d98_ptr, frame.slot_40[0]));
  }
  temp_ptr = thunk_FUN_7699_0035b16c(owner_ptr->s32_0);
  GT_STORE_P(owner_ptr->ptr_0 , temp_ptr);
  return FUN_002579ec(frame.slot_40);
}
