/* GT PSP EBOOT 0x001b9694 - leaf helper */
#include "p2r9_b06_00.h"
void fn_str_mexternalnode_001b9694(Arg0Object_9e1ac8 *value, void *object2)
{
  Frame_001b9694 frame;
  LocalView_p2r9_b06_00_001b9694_tmp *object_ptr;
  u32 result;
  FnPtr_001b9694_ptr word;
  Vtable_001b9694_tmp *item_ptr;
  if (value->s32_5c != 0)
  {
    object_ptr = FUN_003fa8d8(gt_ptr_from_u32(*((u32 *) (((u8 *) value) + 0x5c))), object2);
    if (((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_5c)) + 4)) != object_ptr)
    {
      thunk_FUN_00257a78(&frame.slot_38, ((void *) object_ptr) + 0x14);
      object_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_38);
      if (GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_38) == 0)
      {
        FUN_00257b7c(gen_str_004a1ce4);
      }
      thunk_FUN_00257a78(&frame.slot_34, ((void *) object_ptr) + 0x68);
      if (GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_obj1, frame.slot_34) != 0)
      {
        FUN_001b6c14(frame.slot_30);
        if (GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_obj1, frame.slot_34) == 0)
        {
          FUN_00257b7c(gen_str_004a1ca0);
          object_ptr = 0;
        }
        else
        {
          item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_obj1, frame.slot_34)->voidptr_0);
        }
        word = GT_LOAD_FN(FnPtr_001b9694_ptr, item_ptr->ptr_1c);
        FUN_00272aa0(frame.slot_3c);
        (*word)(GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_obj1, frame.slot_34), frame.slot_30, frame.slot_3c);
        FUN_002579ec(frame.slot_3c);
        object_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_30[0]);
        if (GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_30[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a1cb0);
        }
        result = FUN_001b9668(value);
        FUN_001b64d8(object_ptr, result);
        object_ptr = GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_30[0]);
        if (GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_30[0]) == 0)
        {
          FUN_00257b7c(gen_str_004a1cb0);
        }
        FUN_001b4f38(object_ptr->u32_48, GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_38), GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_30[0]));
        if (GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_38) == 0)
        {
          FUN_00257b7c(gen_str_004a1ce4);
        }
        thunk_FUN_d970_00257ab8(&frame.slot_40, gen_arrs32_004f2ed8);
        if (((void *) (((LocalView_p2r9_b06_00_001b9694_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_38) + 0x68)))) != (&frame.slot_40))
        {
          FUN_00257ad8(((LocalView_p2r9_b06_00_001b9694_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9_b06_00_001b9694_tmp, frame.slot_38) + 0x68)), frame.slot_40);
        }
        FUN_002579ec(&frame.slot_40);
        FUN_002579ec(frame.slot_30);
      }
      FUN_002579ec(&frame.slot_34);
      FUN_002579ec(&frame.slot_38);
    }
  }
  return;
}
