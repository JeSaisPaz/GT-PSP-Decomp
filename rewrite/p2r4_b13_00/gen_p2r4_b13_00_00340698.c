/* GT PSP EBOOT 0x00340698 - leaf helper */
#include "p2r4_b13_00.h"
u32 gen_p2r4_b13_00_00340698(Arg0Object_fe5afd *object, s32 *object2)
{
  Frame_00340698 frame;
  u16 result;
  LocalView_p2r4_b13_00_00340698_ptr *object_ptr;
  s32 state;
  object_ptr = FUN_0033b210(((void *) object) + 0x8dc, *object2);
  if (((object_ptr != 0) || ((object_ptr = FUN_9d48_0033b144(((void *) object) + 0x8dc, ((u8 *) object2) + 0x1a), object_ptr != 0))) && (object_ptr->s32_8 != (*object2)))
  {
    return 0;
  }
  state = GT_LOAD_FN(Vcall_00340698_1, GT_LOAD_P(Vtable_00340698_object, object->ptr_0)->ptr_a0)(object);
  if (state == 0)
  {
    if (object_ptr == 0)
      goto label_1;
    result = object_ptr->u16_0;
  }
  else
  {
    if (object_ptr == 0)
      goto label_1;
    FUN_0033b478(frame.slot_78);
    FUN_2d65_00332018(frame.slot_80, 0, 0x58);
    FUN_0033a7fc(frame.slot_78, object_ptr);
    FUN_1618_0033ea90(object, 0x4e25, frame.slot_80, 0x58, 0, 1, 0, 0);
    result = object_ptr->u16_0;
  }
  FUN_0033df70(object, result);
  label_1:
  FUN_73c9_0033c2ac(object);

  FUN_0033fa38(object);
  return 1;
}
