/* GT PSP EBOOT 0x001b78f4 - leaf helper */
#include "p2_b06_01.h"
void gen_p2_b06_01_001b78f4(Arg0Object_68a541 *object, s32 *object2, s32 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  Frame_001b78f4 frame;
  s32 state;
  s32 *aux_ptr;
  FUN_00272e3c(object, object2, object3, value4, value5, value6, fvalue7, fvalue8);
  if (((*object2) == 0) && (object != 0))
  {
    while (state = FUN_00278230(object), (state != 0) || ((aux_ptr = FUN_00277cc0(object), (*aux_ptr) != (*object3))))
    {
      GT_LOAD_FN(Vcall_001b78f4_1, GT_LOAD_P(Vtable_001b78f4_object, object->ptr_0)->ptr_10c)(object, object2, object3);
      if ((*object2) != 0)
      {
        return;
      }
      object = GT_LOAD_P(Arg0Object_68a541, object->ptr_4c);
      if (object == 0)
      {
        return;
      }
    }

    FUN_00214f14(frame.slot_30, object);
    if (object2 != frame.slot_30)
    {
      FUN_f599_00257ad8(object2, frame.slot_30[0]);
    }
    FUN_4202_002579ec(frame.slot_30);
  }
  return;
}
