/* GT PSP EBOOT 0x00166178 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00166178(Arg0Object_87a7dc *object, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  Frame_00166178 frame;
  void *aux_ptr;
  aux_ptr = FUN_91c7_00161bd4(object);
  if (aux_ptr != ((void *) 2))
  {
    FUN_f585_00165b98(object, &frame.slot_30, &frame.slot_2c, &frame.slot_28, &frame.slot_24);
    FUN_00162040(object, 2);
    frame.slot_14 = frame.slot_30;
    frame.slot_18 = frame.slot_2c;
    frame.slot_1c = frame.slot_28;
    frame.slot_20 = frame.slot_24;
    FUN_00165d2c(object, &frame.slot_14, &frame.slot_18, &frame.slot_1c, &frame.slot_20);
  }
  if ((value2 != '\0') && ((aux_ptr = (void *) GT_LOAD_FN(Vcall_00166178_1, GT_LOAD_P(Vtable_00166178_object, object->ptr_0)->ptr_19c)(object), aux_ptr != 0)))
  {
    for (aux_ptr = GT_LOAD_P(void, object->voidptr_f4); aux_ptr != 0; aux_ptr = FUN_00164a38(aux_ptr))
    {
      gen_b05_ui_r2_00_00166178(aux_ptr, 1);
    }

  }
  return;
}
