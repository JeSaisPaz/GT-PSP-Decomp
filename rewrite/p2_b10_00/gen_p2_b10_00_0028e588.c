/* GT PSP EBOOT 0x0028e588 - leaf helper */
#include "p2_b10_00.h"
void gen_p2_b10_00_0028e588(Arg0Object_3090cb *value, s32 *object2, s32 *object3)
{
  Frame_0028e588 frame;
  s32 *aux_ptr;
  LocalView_p2_b10_00_0028e588_tmp *object_ptr;
  LocalView_p2_b10_00_0028e588_ptr2 *item_ptr;
  if ((*object3) == gen_data_004f2f08)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2_b10_00_0028e588_ptr2, value->ptr_38);
    GT_STORE_P(frame.slot_34 , 0);
    if ((object_ptr != 0) && ((GT_STORE_P(frame.slot_34 , object_ptr), object_ptr->s32_4 == 0)))
    {
      GT_STORE_P(frame.slot_34 , 0);
    }
    thunk_FUN_32e0_00257ab8(frame.slot_30, &frame.slot_34);
    FUN_0028da38(frame.slot_2c, object3, frame.slot_30);
    if (object2 != frame.slot_2c)
    {
      FUN_f599_00257ad8(object2, frame.slot_2c[0]);
    }
    FUN_4202_002579ec(frame.slot_2c);
    FUN_002579ec(frame.slot_30);
  }
  else
  {
    thunk_FUN_af41_00279708(gt_u32_from_ptr(value), object2, gt_u32_from_ptr(object3));
    if (((((*object2) == 0) && ((*object3) != gen_data_004f2f14)) && ((item_ptr = GT_LOAD_P(LocalView_p2_b10_00_0028e588_ptr2, value->ptr_38), item_ptr != 0))) && (item_ptr->s32_4 != 0))
    {
      aux_ptr = FUN_00277cc0(item_ptr);
      if ((*object3) == (*aux_ptr))
      {
        GT_STORE_P(frame.slot_40 , item_ptr);
        thunk_FUN_32e0_00257ab8(frame.slot_3c, &frame.slot_40);
        FUN_0028da38(&frame.slot_38, object3, frame.slot_3c);
        if (object2 != (&frame.slot_38))
        {
          FUN_56a5_00257ad8(object2, frame.slot_38);
        }
        FUN_4202_002579ec(&frame.slot_38);
        FUN_002579ec(frame.slot_3c);
      }
      else
      {
        GT_LOAD_FN(Vcall_0028e588_1, GT_LOAD_P(Vtable_0028e588_ptr2, item_ptr->ptr_0)->ptr_10c)(item_ptr, object2, object3);
      }
      FUN_00277ebc(value, object3, object2);
    }
  }
  return;
}
