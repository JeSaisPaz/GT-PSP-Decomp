/* GT PSP EBOOT 0x002482ac - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_002482ac(u32 *object, s32 value2, Arg2Object_fbe3fe *object3)
{
  Frame_002482ac frame;
  void *aux_ptr;
  s32 index;
  LocalView_p2_b09_00_002482ac_ptr *object_ptr;
  u32 state;
  LocalView_p2_b09_00_002482ac_ptr2 *item_ptr;
  if (0 < value2)
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b09_00_002482ac_ptr2, object3->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004aad38);
      index = 0;
    }
    else
    {
      (void) index;
    }
    aux_ptr = (void *) GT_LOAD_FN(Vcall_002482ac_1, GT_LOAD_P(Vtable_002482ac_ptr2, item_ptr->ptr_0)->ptr_dc)(item_ptr, 0);
    item_ptr = GT_LOAD_P(LocalView_p2_b09_00_002482ac_ptr2, object3->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004aad38);
    }
    index = GT_LOAD_FN(Vcall_002482ac_2, GT_LOAD_P(Vtable_002482ac_ptr2, item_ptr->ptr_0)->ptr_d8)(item_ptr);
    state = ((u32) (index * 3)) >> 1;
    if (state < 0x80)
    {
      state = 0x80;
    }
    object_ptr = FUN_003275e0(state);
    index = fn_str_abcdefghijklmnopqrstuvwxyzab_004188f0(frame.slot_2e, object_ptr, aux_ptr, index);
    if ((-1) < index)
    {
      ((u8 *) object_ptr)[index] = 0;
      FUN_00381eb8(&frame.slot_2c, object_ptr, &frame.slot_2f);
      FUN_002692d4(frame.slot_28, &frame.slot_2c);
      if (object != frame.slot_28)
      {
        FUN_8cdc_00257ad8(object, frame.slot_28[0]);
      }
      FUN_002579ec(frame.slot_28);
      if (((GT_LOAD_P(u8, frame.slot_2c) + (-0xc)) != gen_arru8_00570fd0) && ((index = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff), index < 1)))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_2c) + (-0xc), &frame.slot_30);
      }
      object_ptr->u8_0 = 0x21;
      object_ptr->u8_1 = 0;
    }
    FUN_1eba_00331254(object_ptr);
  }
  return;
}
