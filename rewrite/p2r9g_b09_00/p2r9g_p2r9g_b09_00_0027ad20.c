/* GT PSP EBOOT 0x0027ad20 - leaf helper */
#include "p2r9g_b09_00.h"
void p2r9g_p2r9g_b09_00_0027ad20(u32 value, GT_PTR32(s32) *object2, u32 value3, Arg3Object_580720 *object4)
{
  Frame_0027ad20 frame;
  LocalView_p2r9g_b09_00_0027ad20_tmp *object_ptr;
  u32 *aux_ptr;
  s32 state;
  Vtable_0027ad20_object4 *item_ptr;
  if (GT_LOAD_P(void, object4->voidptr_0) == object4)
  {
    FUN_002791f8(value, value3);
  }
  else
  {
    FUN_422e_00384f44(&frame.slot_48, (s32 *) (((u8 *) GT_LOAD_P(void, object4->voidptr_0)) + 8));
    FUN_00259438(&frame.slot_44);
    FUN_00265654(frame.slot_4c, &frame.slot_48);
    FUN_002795fc(value, &frame.slot_44, frame.slot_4c);
    FUN_00265d68(frame.slot_4c);
    if (GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_obj1, frame.slot_44) != 0)
    {
      FUN_00272aa0(frame.slot_40);
      if (GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_obj1, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004ad358);
        object_ptr = 0;
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(Vtable_0027ad20_object4, GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_obj1, frame.slot_44)->ptr_0);
      }
      GT_LOAD_FN(Vcall_0027ad20_1, item_ptr->ptr_1c)(GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_obj1, frame.slot_44), frame.slot_40, object2);
      if (GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_40[0]) != 0)
      {
        if (((void *) object2) == frame.slot_40)
        {
          object_ptr = (void *) GT_LOAD_P(void, object4->voidptr_0);
        }
        else
        {
          FUN_1eba_00257ad8(object2, GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_40[0]));
          object_ptr = (void *) GT_LOAD_P(void, object4->voidptr_0);
        }
        FUN_00358094(object_ptr);
        aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-0xc));
        if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-4)), 0xffffffff), state < 1)))
        {
          FUN_0038142c(aux_ptr, frame.slot_4f);
        }
        thunk_FUN_00331254(object_ptr, 0xc, 4);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_40[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ad350);
          object_ptr = 0;
        }
        else
        {
          object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_40[0])->voidptr_0);
        }
        GT_LOAD_FN(Vcall_0027ad20_2, GT_LOAD_P(Vtable_0027ad20_object4, *((GT_PTR32(void) *) (void *) (GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_40[0]))))->ptr_100)(GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_40[0]), object2, value3, object4);
        state = object4->s32_0;
        object_ptr = (void *) FUN_00257c20(0xc, 4);
        if (((__UINTPTR_TYPE__) (&object_ptr->voidptr_8)) != 0)
        {
          FUN_00384f44(&object_ptr->voidptr_8, &frame.slot_48);
        }
        FUN_00358078(object_ptr, state);
      }
      FUN_002579ec(frame.slot_40);
    }
    FUN_002579ec(&frame.slot_44);
    if ((((void *) (((LocalView_p2r9g_b09_00_0027ad20_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_48) + (-0xc))))) != gen_arru8_00570fd0) && ((object_ptr = (void *) FUN_f2d4_0035c804(((LocalView_p2r9g_b09_00_0027ad20_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_48) + (-4))), 0xffffffff), ((s32) ((__INTPTR_TYPE__) object_ptr)) < 1)))
    {
      FUN_0038142c(((LocalView_p2r9g_b09_00_0027ad20_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b09_00_0027ad20_tmp, frame.slot_48) + (-0xc))), &frame.slot_50);
    }
  }
  return;
}
