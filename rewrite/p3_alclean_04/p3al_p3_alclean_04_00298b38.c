/* GT PSP EBOOT 0x00298b38 - leaf helper */
#include "p3_alclean_04.h"
void p3al_p3_alclean_04_00298b38(void *value, Arg1Object_ca5ef5 *object2, u32 value3)
{
  Frame_00298b38 frame;
  LocalView_p3_alclean_04_00298b38_tmp *object_ptr;
  s32 state;
  s32 status;
  u32 *aux_ptr;
  u32 offset;
  u32 delta;
  FUN_003304e0(value + 0x4c);
  object_ptr = FUN_0042bb58(value + 0xc, object2);
  if ((value + 0x10) != object_ptr)
  {
    offset = *((u32 *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc)));
    frame.slot_4c = offset;
    delta = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc)));
    frame.slot_48 = delta;
    aux_ptr = &frame.slot_48;
    if (offset <= delta)
    {
      aux_ptr = &frame.slot_4c;
    }
    state = FUN_a961_00332170(GT_LOAD_P(u8, object2->ptr_0), GT_LOAD_P(u8, object_ptr->ptr_10), *aux_ptr);
    status = offset - delta;
    if (state != 0)
    {
      status = state;
    }
    if ((-1) < status)
    {
      object_ptr->u32_14 = value3;
      goto label_1;
    }
  }
  FUN_00384f44(frame.slot_44, object2);
  GT_STORE_P(frame.slot_44[1] , 0);
  object_ptr = FUN_0042bed8(value + 0xc, object_ptr, frame.slot_44);
  if ((((void *) (((LocalView_p3_alclean_04_00298b38_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_00298b38_tmp, frame.slot_44[0]) + (-0xc))))) != gen_arru8_00570fd0) && ((status = FUN_0035c804(((LocalView_p3_alclean_04_00298b38_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_00298b38_tmp, frame.slot_44[0]) + (-4))), 0xffffffff), status < 1)))
  {
    FUN_0038142c(((LocalView_p3_alclean_04_00298b38_tmp *) ((void *) GT_LOAD_P(LocalView_p3_alclean_04_00298b38_tmp, frame.slot_44[0]) + (-0xc))), frame.slot_50);
  }
  object_ptr->u32_14 = value3;
  label_1:
  FUN_73c9_0033057c(value + 0x4c);

  return;
}
