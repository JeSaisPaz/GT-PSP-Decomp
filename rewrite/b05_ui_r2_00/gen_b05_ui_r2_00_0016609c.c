/* GT PSP EBOOT 0x0016609c - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_0016609c(Arg0Object_2627ce *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  Frame_0016609c frame;
  void *aux_ptr;
  aux_ptr = FUN_91c7_00161bd4(object);
  if (aux_ptr != ((void *) 1))
  {
    FUN_f585_00165b98(object, &frame.slot_30, &frame.slot_2c, &frame.slot_28, &frame.slot_24);
    FUN_00162040(object, 1);
    frame.slot_14 = frame.slot_30;
    frame.slot_18 = frame.slot_2c;
    frame.slot_1c = frame.slot_28;
    frame.slot_20 = frame.slot_24;
    FUN_00165d2c(object, &frame.slot_14, &frame.slot_18, &frame.slot_1c, &frame.slot_20);
  }
  if ((value2 != '\0') && ((aux_ptr = (void *) GT_LOAD_FN(Vcall_0016609c_1, GT_LOAD_P(Vtable_0016609c_object, object->ptr_0)->ptr_19c)(object), aux_ptr != 0)))
  {
    for (aux_ptr = GT_LOAD_P(void, object->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_00164a38(aux_ptr))
    {
      gen_b05_ui_r2_00_0016609c(aux_ptr, 1);
    }

  }
  return;
}
