/* GT PSP EBOOT 0x0027e594 - leaf helper */
#include "p2_b09_00.h"
u32 fn_str_hbinaryreader_0027e594(u32 value, Arg1Object_ef1687 *object2)
{
  Frame_0027e594 frame;
  void *aux_ptr;
  u32 result;
  s32 state;
  LocalView_p2_b09_00_0027e594_ptr *object_ptr;
  u32 *temp_ptr;
  LocalView_p2_b09_00_0027e594_ptr3 *item_ptr;
  u32 call_result;
  u32 out_value;
  void *call_ptr;
  u32 status_value;
  frame.slot_40 = value;
  FUN_002a75dc(&frame.slot_44);
  aux_ptr = FUN_cbb1_002a7a8c(&frame.slot_44, gen_arru8_004ad664);
  result = GT_LOAD_FN(Vcall_0027e594_2, GT_LOAD_P(Vtable_0027e594_object2, object2->ptr_0)->ptr_24)(object2);
  status_value = FUN_00277db0(result);
  FUN_23e6_002a7a8c(aux_ptr, status_value);
  call_result = FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad664);
  out_value = FUN_002a78f0(call_result, object2->s32_28);
  FUN_0ed3_002a7a8c(out_value, gen_arru8_004ad668);
  FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad66c);
  item_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027e594_ptr3, object2->ptr_20);
  if ((((void *) object2) + 0x18) != item_ptr)
  {
    do
    {
      if (GT_LOAD_P(LocalView_p2_b09_00_0027e594_ptr3, object2->ptr_20) != item_ptr)
      {
        FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad670);
      }
      FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad66c);
      if (GT_LOAD_P(void, item_ptr->voidptr_10) == 0)
      {
        FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad674);
      }
      else
      {
        GT_LOAD_FN(Vcall_0027e594_1, GT_LOAD_P(Vtable_0027e594_obj1, ((LocalView_p2_b09_00_0027e594_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_10))->ptr_0)->ptr_c)(&frame.slot_48, GT_LOAD_P(void, item_ptr->voidptr_10));
        FUN_002a7710(&frame.slot_44, &frame.slot_48);
        temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc));
        if ((temp_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff), state < 1)))
        {
          FUN_0038142c(temp_ptr, frame.slot_4e);
        }
      }
      FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad678);
      if (GT_LOAD_P(void, item_ptr->voidptr_14) == 0)
      {
        FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad674);
      }
      else
      {
        GT_LOAD_FN(Vcall_0027e594_1, GT_LOAD_P(Vtable_0027e594_obj2, ((LocalView_p2_b09_00_0027e594_obj2 *) GT_LOAD_P(void, item_ptr->voidptr_14))->ptr_0)->ptr_c)(&frame.slot_4c, GT_LOAD_P(void, item_ptr->voidptr_14));
        FUN_002a7710(&frame.slot_44, &frame.slot_4c);
        temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_4c) + (-0xc));
        if ((temp_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_4c) + (-4), 0xffffffff), state < 1)))
        {
          FUN_0038142c(temp_ptr, &frame.slot_4f);
        }
      }
      FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad67c);
      object_ptr = FUN_002a7540(&frame.slot_44);
      if (0x80 < (*((u32 *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (-0xc)))))
      {
        FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad680);
        break;
      }
      item_ptr = thunk_FUN_0035b100(item_ptr);
    }
    while (item_ptr != (((void *) object2) + 0x18));
  }
  FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad67c);
  FUN_002a7a8c(&frame.slot_44, gen_arru8_004ad688);
  call_ptr = FUN_002a7540(&frame.slot_44);
  FUN_422e_fix3141f3_00384f44(frame.slot_40, call_ptr);
  if ((((void *) (((LocalView_p2_b09_00_0027e594_ptr *) ((void *) GT_LOAD_P(LocalView_p2_b09_00_0027e594_ptr, frame.slot_44) + (-0xc))))) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(((LocalView_p2_b09_00_0027e594_ptr *) ((void *) GT_LOAD_P(LocalView_p2_b09_00_0027e594_ptr, frame.slot_44) + (-4))), 0xffffffff), state < 1)))
  {
    FUN_0038142c(((LocalView_p2_b09_00_0027e594_ptr *) ((void *) GT_LOAD_P(LocalView_p2_b09_00_0027e594_ptr, frame.slot_44) + (-0xc))), &frame.slot_50);
  }
  return frame.slot_40;
}
