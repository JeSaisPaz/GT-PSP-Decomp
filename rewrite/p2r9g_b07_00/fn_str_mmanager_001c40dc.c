/* GT PSP EBOOT 0x001c40dc - leaf helper */
#include "p2r9g_b07_00.h"
void fn_str_mmanager_001c40dc(u32 value, u32 value2, s32 value3, Arg3Object_63e900 *object4)
{
  Frame_001c40dc frame;
  u32 result;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b07_00_001c40dc_ptr *object_ptr;
  void *call_ptr;
  s32 *data_ptr;
  s32 state;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_001c1850(&frame.slot_2c, gt_ptr_from_u32(value2));
    FUN_001feab8(&frame.slot_28);
    call_ptr = (void *) GT_LOAD_P(Vtable_001c40dc_object4, object4->ptr_0);
    if (call_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2304);
    }
    result = FUN_001b52a4();
    state = FUN_00272f20(call_ptr, result);
    if (state == 0)
    {
      FUN_001fd338(&frame.slot_30, object4);
      FUN_00257ad8(&frame.slot_28, frame.slot_30);
      FUN_002579ec(&frame.slot_30);
    }
    else
    {
      FUN_fixa0436c_001b5660(GT_LOAD_P(Vtable_001c40dc_object4, object4->ptr_0), object4);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001c40dc_ptr, frame.slot_24) == 0)
      {
        FUN_00257b7c(gen_str_004a2608);
        object_ptr = (LocalView_p2r9g_b07_00_001c40dc_ptr *) ((__INTPTR_TYPE__) 0x24420004);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001c40dc_ptr, frame.slot_24)->voidptr_70);
      }
      if (object_ptr != 0)
      {
        (void) state;
        while (1)
        {
          data_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_54);
          aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001c40dc_1, GT_LOAD_P(Vtable_001c40dc_object4, *(GT_PTR32(Vtable_001c40dc_object4) *) object_ptr)->ptr_178)(object_ptr));
          temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001c40dc_1, GT_LOAD_P(Vtable_001c40dc_ptr, object_ptr->ptr_0)->ptr_16c)(object_ptr));
          state = frame.slot_28;
          if (aux_ptr == 0)
          {
            if (temp_ptr != 0)
            {
              if (frame.slot_28 == 0)
              {
                FUN_00257b7c(gen_str_004a25fc);
              }
              FUN_001b4f30((void *) ((__INTPTR_TYPE__) (((u32) state) + 0xe8)), temp_ptr);
            }
          }
          else
          {
            if (frame.slot_28 == 0)
            {
              FUN_00257b7c(gen_str_004a25fc);
            }
            FUN_001b4f30((void *) ((__INTPTR_TYPE__) (((u32) state) + 0x84)), aux_ptr);
          }
          if (data_ptr == 0)
            break;
          (void) state;
          object_ptr = (void *) data_ptr;
        }

      }
      FUN_002579ec(&frame.slot_24);
    }
    if (frame.slot_2c == 0)
    {
      FUN_00257b7c(gen_str_004a23a0);
    }
    fn_str_mcomposite_001c3f40(frame.slot_2c, &frame.slot_28);
    FUN_4202_002579ec(&frame.slot_28);
    FUN_4202_002579ec(&frame.slot_2c);
  }
  return;
}
