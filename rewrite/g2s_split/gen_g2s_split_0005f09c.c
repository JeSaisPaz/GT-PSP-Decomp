/* GT PSP EBOOT 0x0005f09c - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0005f09c(Arg0Object_7d4645 *value)
{
  Frame_0005f09c frame;
  LocalView_g2s_split_0005f09c_ptr *object_ptr;
  LocalView_g2s_split_0005f09c_ptr2 *item_ptr;
  s32 state;
  void *aux_ptr;
  LocalView_g2s_split_0005f09c_tmp3 *node_ptr;
  s32 offset;
  u8 *value_bytes = (u8 *) value;
  if (GT_LOAD_P(void, value->voidptr_5b8) != 0)
  {
    GT_LOAD_FN(Vcall_0005f09c_1, GT_LOAD_P(Vtable_0005f09c_obj1, ((LocalView_g2s_split_0005f09c_obj1 *) GT_LOAD_P(void, value->voidptr_5b8))->ptr_0)->ptr_4)(((LocalView_g2s_split_0005f09c_obj1 *) GT_LOAD_P(void, value->voidptr_5b8)));
  }
  FUN_000623ec(((void *) value) + 0x401c);
  node_ptr = (void *) GT_LOAD_P(void, value->voidptr_5fc);
  if (node_ptr == 0)
  {
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_5f8);
  }
  else
  {
    FUN_00099674(node_ptr);
    FUN_00360654(node_ptr);
    aux_ptr = (void *) GT_LOAD_P(void, value->voidptr_5f8);
  }
  value->u32_5fc = 0;
  FUN_000eb7ec(frame.slot_3e, aux_ptr);
  value->u32_5f8 = 0;
  FUN_000ad3a4(&frame.slot_3f, GT_LOAD_P(void, value->voidptr_5f4));
  value->u32_5f4 = 0;
  FUN_000c13fc(&frame.slot_40, GT_LOAD_P(void, value->voidptr_5f0));
  value->u32_5f0 = 0;
  FUN_000d5e60(value->u32_5ac, 0);
  FUN_00113e54(((void *) value) + 0x5cc);
  FUN_00113f44(((void *) value) + 0x5cc);
  FUN_00092cc0(((void *) value) + 0x5bc);
  FUN_00061f30(((void *) value) + 0x3f58);
  FUN_0008d708(((void *) value) + 0x3f80);
  FUN_0008f654((Arg0Object_7d4645 *) (value_bytes + 0x600));
  object_ptr = (void *) GT_LOAD_P(void, value->voidptr_5b0);
  if (object_ptr != 0)
  {
    value->u32_5b0 = 0;
    GT_LOAD_FN(Vcall_0005f09c_3, GT_LOAD_P(Vtable_0005f09c_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
  }
  node_ptr = (void *) GT_LOAD_P(void, value->voidptr_5ac);
  if (node_ptr != 0)
  {
    value->u32_5ac = 0;
    FUN_000df79c(node_ptr);
    FUN_00360654(node_ptr);
  }
  FUN_001279dc((Arg0Object_7d4645 *) (value_bytes + 0xd8), (Arg0Object_7d4645 *) (value_bytes + 0xa0));
  value->u32_58 = 0;
  value->u8_9c = 0;
  GT_LOAD_FN(Vcall_0005f09c_2, GT_LOAD_P(Vtable_0005f09c_obj2, ((LocalView_g2s_split_0005f09c_obj2 *) GT_LOAD_P(void, value->voidptr_94))->ptr_0)->ptr_30)(GT_LOAD_P(void, value->voidptr_94), 0);
  GT_LOAD_FN(Vcall_0005f09c_2, GT_LOAD_P(Vtable_0005f09c_obj3, ((LocalView_g2s_split_0005f09c_obj3 *) GT_LOAD_P(void, value->voidptr_90))->ptr_0)->ptr_30)(GT_LOAD_P(void, value->voidptr_90), 0);
  node_ptr = (void *) GT_LOAD_P(void, value->voidptr_98);
  if (node_ptr != 0)
  {
    FUN_0010762c(node_ptr);
    FUN_00360654(node_ptr);
  }
  value->u32_98 = 0;
  offset = 0;
  node_ptr = (LocalView_g2s_split_0005f09c_tmp3 *) (value_bytes + 0x3fe0);
  do
  {
    offset = offset + 1;
    if (node_ptr->s32_c != 0)
    {
      item_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_10);
      if (item_ptr != 0)
      {
        GT_LOAD_FN(Vcall_0005f09c_4, GT_LOAD_P(Vtable_0005f09c_ptr2, item_ptr->ptr_0)->ptr_0)(item_ptr, node_ptr->s32_c);
        node_ptr->u32_10 = 0;
        node_ptr->u32_c = 0;
      }
      node_ptr->u32_c = 0;
      if ((gen_u8_00571220 == '\0') && ((state = FUN_0036041c(gen_arrs8_00571220), state != 0)))
      {
        GT_STORE_P(gen_ptr_0057125c , (void *) gen_tbl_004bb338);
        FUN_00360494(gen_arru8_00571220);
      }
      GT_STORE_P(node_ptr->ptr_10 , (void *) ((void *) gen_arru8_0057125c));
    }
    node_ptr = (LocalView_g2s_split_0005f09c_tmp3 *) (((u8 *) node_ptr) + 8);
  }
  while (offset != 4);
  GT_LOAD_FN(Vcall_0005f09c_1, GT_LOAD_P(Vtable_0005f09c_obj2, ((LocalView_g2s_split_0005f09c_obj2 *) GT_LOAD_P(void, value->voidptr_94))->ptr_0)->ptr_10)(((LocalView_g2s_split_0005f09c_obj2 *) GT_LOAD_P(void, value->voidptr_94)));
  GT_LOAD_FN(Vcall_0005f09c_1, GT_LOAD_P(Vtable_0005f09c_obj4, ((LocalView_g2s_split_0005f09c_obj4 *) GT_LOAD_P(void, value->voidptr_94))->ptr_0)->ptr_0)(((LocalView_g2s_split_0005f09c_obj4 *) GT_LOAD_P(void, value->voidptr_94)));
  GT_LOAD_FN(Vcall_0005f09c_1, GT_LOAD_P(Vtable_0005f09c_obj3, ((LocalView_g2s_split_0005f09c_obj3 *) GT_LOAD_P(void, value->voidptr_90))->ptr_0)->ptr_10)(((LocalView_g2s_split_0005f09c_obj3 *) GT_LOAD_P(void, value->voidptr_90)));
  GT_LOAD_FN(Vcall_0005f09c_1, GT_LOAD_P(Vtable_0005f09c_obj5, ((LocalView_g2s_split_0005f09c_obj5 *) GT_LOAD_P(void, value->voidptr_90))->ptr_0)->ptr_0)(((LocalView_g2s_split_0005f09c_obj5 *) GT_LOAD_P(void, value->voidptr_90)));
  FUN_00062910(value);
  return;
}
