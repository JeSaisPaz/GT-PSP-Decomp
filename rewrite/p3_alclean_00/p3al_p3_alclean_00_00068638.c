/* GT PSP EBOOT 0x00068638 - leaf helper */
#include "p3_alclean_00.h"
u32 p3al_p3_alclean_00_00068638(Arg0Object_8bd0b0 *value, s32 value2)
{
  Frame_00068638 frame;
  LocalView_p3_alclean_00_00068638_tmp *object_ptr;
  u32 word;
  void *aux_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  void *cursor;
  cursor = GT_LOAD_P(void, value->voidptr_4);
  call_ptr = cursor + 0x1c4;
  frame.slot_30[0] = value2;
  object_ptr = FUN_0038fab0(call_ptr, frame.slot_30);
  if (((cursor + 0x1c8) == object_ptr) || (frame.slot_30[0] < object_ptr->s32_10))
  {
    GT_STORE_P(frame.slot_3c , (void *) gen_arru8_005712a4);
    frame.slot_38 = frame.slot_30[0];
    FUN_0039032c(&frame.slot_34, &frame.slot_3c);
    object_ptr = FUN_00390ed0(call_ptr, object_ptr, &frame.slot_38);
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_34), gen_arru8_00571298))
    {
      thunk_FUN_182d_00331254(GT_LOAD_P(u8, frame.slot_34) + (-0xc), frame.slot_3f);
    }
    temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_3c), gen_arru32_00571298))
    {
      thunk_FUN_182d_00331254(temp_ptr, &frame.slot_40);
    }
    word = object_ptr->u32_14;
  }
  else
  {
    word = object_ptr->u32_14;
  }
  return word;
}
