/* GT PSP EBOOT 0x0027d6c4 - leaf helper */
#include "p2r8_b09_00.h"
void p2r8_p2r8_b09_00_0027d6c4(Arg0Object_cda5cc *value, Arg1Object_a0efc9 *object2)
{
  Frame_0027d6c4 frame;
  void *cursor;
  LocalView_p2r8_b09_00_0027d6c4_ptr *object_ptr;
  LocalView_p2r8_b09_00_0027d6c4_tmp2 *item_ptr;
  item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_0027d6c4_tmp2, value->ptr_20);
  while (item_ptr != (((void *) value) + 0x18))
  {
    GT_STORE_P(frame.slot_34 , 0);
    GT_STORE_P(frame.slot_30 , 0);
    GT_STORE_P(frame.slot_2c , 0);
    cursor = FUN_00257c20(8, 4);
    GT_STORE_P(frame.slot_2c , cursor + 8);
    GT_STORE_P(frame.slot_34 , cursor);
    GT_STORE_P(frame.slot_30 , cursor);
    FUN_00272aa0(frame.slot_3c);
    FUN_00381af4(cursor, 2, frame.slot_3c, frame.slot_3f);
    FUN_002579ec(frame.slot_3c);
    GT_STORE_P(frame.slot_30 , GT_LOAD_P(void, frame.slot_34) + 8);
    if (GT_LOAD_P(void, frame.slot_34) != (&item_ptr->u32_10))
    {
      FUN_56a5_00257ad8(GT_LOAD_P(void, frame.slot_34), item_ptr->u32_10);
    }
    if ((GT_LOAD_P(void, frame.slot_34) + 4) != (&item_ptr->u32_14))
    {
      FUN_56a5_00257ad8(GT_LOAD_P(void, frame.slot_34) + 4, item_ptr->u32_14);
    }
    FUN_00272aa0(frame.slot_38);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_0027d6c4_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ad5a0);
    }
    GT_LOAD_FN(Vcall_0027d6c4_1, GT_LOAD_P(Vtable_0027d6c4_ptr, object_ptr->ptr_0)->ptr_cc)(object_ptr, frame.slot_38, 2, GT_LOAD_P(void, frame.slot_34));
    item_ptr = FUN_0035b100(item_ptr);
    FUN_002579ec(frame.slot_38);
    FUN_003816b0(GT_LOAD_P(void, frame.slot_34), GT_LOAD_P(void, frame.slot_30), &frame.slot_40);
    if (GT_LOAD_P(void, frame.slot_34) != 0)
    {
      thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_34), ((((u8 *) GT_LOAD_P(void, frame.slot_2c)) - ((u8 *) GT_LOAD_P(void, frame.slot_34))) >> 2) << 2, 4);
    }
  }

  return;
}
