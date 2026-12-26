/* GT PSP EBOOT 0x0026a3d0 - leaf helper */
#include "p2_b09_00.h"
u32 gen_p2_b09_00_0026a3d0(u32 *object, Arg1Object_726dbd *object2, s32 value3, Arg1Object_726dbd *object4)
{
  Frame_0026a3d0 frame;
  s8 state;
  s8 *aux_ptr;
  u8 *cursor;
  LocalView_p2_b09_00_0026a3d0_ptr2 *object_ptr;
  s32 offset;
  s32 status;
  u8 result;
  result = 0;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026a3d0_ptr2, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      status = 0;
    }
    else
    {
      (void) status;
    }
    GT_LOAD_FN(Vcall_0026a3d0_1, GT_LOAD_P(Vtable_0026a3d0_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_28, object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026a3d0_ptr2, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      status = 0;
    }
    else
    {
      (void) status;
    }
    GT_LOAD_FN(Vcall_0026a3d0_1, GT_LOAD_P(Vtable_0026a3d0_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_24, object_ptr);
    status = *((s32 *) (GT_LOAD_P(u8, frame.slot_24) + (-0xc)));
    result = status == 0;
    if (((*((s32 *) (GT_LOAD_P(u8, frame.slot_28) + (-0xc)))) != 0) && (status <= (*((s32 *) (GT_LOAD_P(u8, frame.slot_28) + (-0xc))))))
    {
      offset = 0;
      cursor = GT_LOAD_P(u8, frame.slot_24);
      if (status < 1)
      {
        result = 1;
      }
      else
      {
        do
        {
          if ((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_28) + (-4)))))
          {
            FUN_00384ff8(&frame.slot_28);
            cursor = GT_LOAD_P(u8, frame.slot_24);
          }
          state = *((s8 *) (GT_LOAD_P(u8, frame.slot_28) + offset));
          if ((-1) < (*((s32 *) (cursor + (-4)))))
          {
            FUN_00384ff8(&frame.slot_24);
            cursor = GT_LOAD_P(u8, frame.slot_24);
          }
          aux_ptr = (void *) (cursor + offset);
          offset = offset + 1;
          if (state != (*aux_ptr))
          {
            result = 0;
            GT_STORE_P(frame.slot_24 , cursor);
            goto label_1;
          }
        }
        while (status != offset);
        result = 1;
        GT_STORE_P(frame.slot_24 , cursor);
      }
    }
    label_1:
    if (((GT_LOAD_P(u8, frame.slot_24) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_24) + (-4), 0xffffffff), status < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_24) + (-0xc), frame.slot_2f);
    }

    if (((GT_LOAD_P(u8, frame.slot_28) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28) + (-4), 0xffffffff), status < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), &frame.slot_30);
    }
  }
  FUN_00293a6c(&frame.slot_2c, result);
  if (object != (&frame.slot_2c))
  {
    FUN_00257ad8(object, frame.slot_2c);
  }
  return FUN_002579ec(&frame.slot_2c);
}
