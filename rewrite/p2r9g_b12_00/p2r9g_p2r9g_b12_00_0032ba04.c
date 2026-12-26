/* GT PSP EBOOT 0x0032ba04 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_0032ba04(u8 *value, Arg1Object_06fa9e *object2)
{
  Frame_0032ba04 frame;
  s32 *aux_ptr;
  s32 *temp_ptr;
  u8 word;
  LocalView_p2r9g_b12_00_0032ba04_tmp *object_ptr;
  s32 offset;
  void *call_ptr;
  void *data_ptr;
  data_ptr = value + 0x8fc;
  call_ptr = value + 0x9d0;
  FUN_003304e0(data_ptr);
  offset = 1;
  object_ptr = (void *) (value + 0x9b8);
  do
  {
    aux_ptr = (void *) (value + 0x9c0);
    temp_ptr = (void *) (value + 0x9c4);
    value = value + 0x98;
    if (((*aux_ptr) == 0) && ((*temp_ptr) == 0))
    {
      object_ptr->u32_8 = object2->u32_0;
      object_ptr->u8_c = object2->u8_4;
      word = object2->u8_5;
      object_ptr->s32_10 = offset;
      object_ptr->u8_d = word;
      object_ptr = (void *) sceNetAdhocctlGetNameByAddr_00476f00(object2, frame.slot_a0);
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) object_ptr)))
      {
        FUN_5697_00378830(call_ptr, frame.slot_a0, 0x80);
      }
      break;
    }
    offset = offset + 1;
    object_ptr = ((void *) object_ptr) + 0x98;
    call_ptr = ((u8 *) call_ptr) + 0x98;
  }
  while (offset != 0x10);
  FUN_0033057c(data_ptr);
  return;
}
