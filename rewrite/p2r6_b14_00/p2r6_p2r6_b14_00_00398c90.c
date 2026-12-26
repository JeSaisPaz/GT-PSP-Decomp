/* GT PSP EBOOT 0x00398c90 - leaf helper */
#include "p2r6_b14_00.h"
void p2r6_p2r6_b14_00_00398c90(Arg0Object_8dc3d3 *object, u32 value2)
{
  Frame_00398c90 frame;
  s32 state;
  LocalView_p2r6_b14_00_00398c90_ptr *object_ptr;
  s32 offset;
  u32 *aux_ptr;
  aux_ptr = thunk_FUN_00397cb8();
  if ((aux_ptr != 0) && ((FUN_1250_00315154(frame.slot_4c, aux_ptr), 0 < frame.slot_48)))
  {
    offset = 0;
    (void) aux_ptr;
    while (1)
    {
      GT_STORE_P(frame.slot_80 , 0);
      aux_ptr = (void *) GT_LOAD_FN(Vcall_00398c90_3, GT_LOAD_P(Vtable_00398c90_object, object->ptr_0)->ptr_c)(object, &frame.slot_80, ((u32 *) GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_ptr, frame.slot_40))[2]);
      if (aux_ptr != 0)
      {
        FUN_00398c58(frame.slot_70, value2);
        FUN_003156b8(frame.slot_64, frame.slot_70, GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_ptr, frame.slot_40))[2]), 0);
        FUN_00314a98(frame.slot_70);
        object_ptr = (void *) GT_LOAD_FN(Vcall_00398c90_1, GT_LOAD_P(Vtable_00398c90_obj1, ((LocalView_p2r6_b14_00_00398c90_obj1 *) GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_ptr, frame.slot_40))->ptr_0)->ptr_c)((LocalView_p2r6_b14_00_00398c90_obj1 *) GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_ptr, frame.slot_40));
        GT_LOAD_FN(Vcall_00398c90_4, GT_LOAD_P(Vtable_00398c90_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_7c, object_ptr, &frame.slot_80);
        FUN_00314a58(frame.slot_58, frame.slot_7c);
        FUN_00314a98(frame.slot_7c);
        FUN_00314bf0(frame.slot_64, frame.slot_58);
        FUN_00314a98(frame.slot_58);
        FUN_00314a98(frame.slot_64);
      }
      state = FUN_00314cec(frame.slot_4c);
      if (state == 0)
        break;
      if (GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_obj2, frame.slot_80) != 0)
      {
        GT_LOAD_FN(Vcall_00398c90_2, GT_LOAD_P(Vtable_00398c90_obj2, GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_obj2, frame.slot_80)->ptr_0)->ptr_4)(GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_obj2, frame.slot_80));
      }
      offset = offset + 1;
      if (frame.slot_48 <= offset)
      {
        return;
      }
      (void) state;
    }

    if (GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_obj2, frame.slot_80) != 0)
    {
      GT_LOAD_FN(Vcall_00398c90_2, GT_LOAD_P(Vtable_00398c90_obj2, GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_obj2, frame.slot_80)->ptr_0)->ptr_4)(GT_LOAD_P(LocalView_p2r6_b14_00_00398c90_obj2, frame.slot_80));
    }
  }
  return;
}
