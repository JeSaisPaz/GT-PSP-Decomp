/* GT PSP EBOOT 0x0006613c - leaf helper */
#include "p3_alclean_00.h"
u32 p3al_p3_alclean_00_0006613c(Arg0Object_7316d5 *value)
{
  Frame_0006613c frame;
  s32 state;
  LocalView_p3_alclean_00_0006613c_ptr *object_ptr;
  s8 status;
  void *aux_ptr;
  u32 result;
  u32 word;
  aux_ptr = ((void *) value) + 8;
  word = 1;
  FUN_00071088(aux_ptr);
  do
  {
    state = FUN_00071090(aux_ptr);
    if (state != 0)
    {
      return word;
    }
    FUN_003304e0(((void *) value) + 0x4210);
    status = -1;
    result = 0;
    if (((u32) value->u16_420c) != ((u32) value->u16_420e))
    {
      object_ptr = (void *) (((u8 *) (((void *) value) + 0xc)) + (((u32) value->u16_420e) * 0x84));
      FUN_2d65_00378830(frame.slot_420, ((u8 *) object_ptr) + 5, 0x7e);
      result = object_ptr->u32_0;
      value->u16_420e = (value->u16_420e + 1U) & 0x7f;
      status = object_ptr->s8_4;
    }
    FUN_0033057c(((void *) value) + 0x4210);
    if (status < '\0')
    {
      return word;
    }
    FUN_00071108(aux_ptr, result);
    if (status == '\0')
    {
      state = FUN_000710ac(aux_ptr, frame.slot_420);
      label_1:
      if (state == 0)
      {
        word = 0;
      }

    }
    else
      if (status == '\x01')
    {
      state = FUN_1250_000710c8(aux_ptr, frame.slot_420);
      goto label_1;
    }
    FUN_00071108(aux_ptr, 0);
  }
  while (1);
}
