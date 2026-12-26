/* GT PSP EBOOT 0x00066074 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_00066074(Arg0Object_686c9e *value, void *value2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  LocalView_p3_alclean_00_00066074_tmp *object_ptr;
  LocalView_p3_alclean_00_00066074_ptr *item_ptr;
  u32 state;
  if (value3 == '\0')
  {
    FUN_000710c8((void *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_00066074_tmp, value->ptr_4)) + 8), value2);
    return;
  }
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_00_00066074_tmp, value->ptr_4);
  FUN_003304e0(((void *) object_ptr) + 0x4210);
  item_ptr = (void *) (((u8 *) (((void *) object_ptr) + 0xc)) + (((u32) object_ptr->u16_420c) * 0x84));
  state = (object_ptr->u16_420c + 1) & 0x7f;
  if (object_ptr->u16_420e != state)
  {
    item_ptr->u8_4 = 1;
    FUN_183c_00378830(((u8 *) item_ptr) + 5, value2, 0x7e);
    item_ptr->u32_0 = 0;
    object_ptr->s16_420c = (s16) state;
  }
  FUN_0033057c(((void *) object_ptr) + 0x4210);
  return;
}
