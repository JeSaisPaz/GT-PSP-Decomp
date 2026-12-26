/* GT PSP EBOOT 0x0005ea90 - leaf helper */
#include "p3_alclean_00.h"
void *p3al_p3_alclean_00_0005ea90(Arg0Object_d09974 *object)
{
  Frame_0005ea90 frame;
  LocalView_p3_alclean_00_0005ea90_tmp *object_ptr;
  void *aux_ptr;
  u32 *temp_ptr;
  u32 offset;
  u32 word;
  void *call_ptr;
  u32 state;
  s32 delta;
  s32 status;
  call_ptr = (LocalView_p3_alclean_00_NestedView_0005ea90_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005ea90_1, object->ptr_0)) + 0x3f80);
  delta = GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005ea90_1, object->ptr_0)->s32_5ac;
  status = FUN_0008d608(call_ptr);
  if ((status == 0) || ((status = FUN_0008d544(call_ptr), status == 0)))
  {
    aux_ptr = 0;
  }
  else
  {
    aux_ptr = FUN_0008d5c8(call_ptr);
    FUN_888e_000d25dc(frame.slot_30);
    FUN_0008c478(aux_ptr, frame.slot_30);
    status = FUN_000d2114(delta + 4, frame.slot_30);
    if (status == 0)
    {
      aux_ptr = 0;
    }
    else
    {
      object_ptr = FUN_0008d5d4(call_ptr);
      offset = object_ptr->u32_d8;
      state = (((offset << 0x18) | (((offset >> 8) & 0xff) << 0x10)) | (((offset >> 0x10) & 0xff) << 8)) | (offset >> 0x18);
      offset = FUN_000d9870(delta);
      if (state == offset)
      {
        if (((s32) state) < 1)
        {
          aux_ptr = (void *) 1;
        }
        else
        {
          offset = 0;
          do
          {
            FUN_000a39ac(frame.slot_28, 0);
            FUN_b925_0008c2ec(aux_ptr, offset, frame.slot_28);
            temp_ptr = FUN_0008c9bc(aux_ptr, offset);
            word = *temp_ptr;
            offset = offset + 1;
            status = FUN_000d8d90(delta, (((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18));
            if ((status == 0) || ((status = FUN_000a01cc(status, frame.slot_28), status == 0)))
            {
              FUN_000a3548(frame.slot_28);
              aux_ptr = 0;
              goto label_1;
            }
            FUN_000a3548(frame.slot_28);
          }
          while (state != offset);
          aux_ptr = (void *) 1;
        }
      }
      else
      {
        aux_ptr = 0;
      }
    }
    label_1:
    FUN_73c9_000d1cf0(frame.slot_30);

  }
  return aux_ptr;
}
