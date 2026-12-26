/* GT PSP EBOOT 0x0026a5b0 - leaf helper */
#include "p2_b09_00.h"
u32 gen_p2_b09_00_0026a5b0(u32 *object, Arg1Object_3a65eb *object2, s32 value3, Arg1Object_3a65eb *object4)
{
  Frame_0026a5b0 frame;
  s8 state;
  u32 result;
  s32 offset;
  u8 *cursor;
  LocalView_p2_b09_00_0026a5b0_ptr *object_ptr;
  s32 status;
  s32 delta;
  s32 distance;
  result = 0;
  if (0 < value3)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026a5b0_ptr, object2->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      status = 0;
    }
    else
    {
      (void) status;
    }
    GT_LOAD_FN(Vcall_0026a5b0_1, GT_LOAD_P(Vtable_0026a5b0_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_38, object_ptr);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026a5b0_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac6b8);
      status = 0;
    }
    else
    {
      (void) status;
    }
    GT_LOAD_FN(Vcall_0026a5b0_1, GT_LOAD_P(Vtable_0026a5b0_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_34, object_ptr);
    status = *((s32 *) (GT_LOAD_P(u8, frame.slot_34) + (-0xc)));
    result = 1;
    if (status != 0)
    {
      offset = *((s32 *) (GT_LOAD_P(u8, frame.slot_38) + (-0xc)));
      result = 0;
      if ((offset != 0) && (status <= offset))
      {
        if (status < 1)
        {
          result = 1;
        }
        else
        {
          delta = 0;
          cursor = GT_LOAD_P(u8, frame.slot_34);
          distance = status;
          do
          {
            offset = offset + (-1);
            distance = distance + (-1);
            delta = delta + 1;
            if ((-1) < (*((s32 *) (GT_LOAD_P(u8, frame.slot_38) + (-4)))))
            {
              FUN_00384ff8(&frame.slot_38);
              cursor = GT_LOAD_P(u8, frame.slot_34);
            }
            state = *((s8 *) (GT_LOAD_P(u8, frame.slot_38) + offset));
            if ((-1) < (*((s32 *) (cursor + (-4)))))
            {
              FUN_00384ff8(&frame.slot_34);
              cursor = GT_LOAD_P(u8, frame.slot_34);
            }
            if (state != (*((s8 *) (cursor + distance))))
            {
              result = 0;
              GT_STORE_P(frame.slot_34 , cursor);
              goto label_1;
            }
          }
          while (status != delta);
          result = 1;
          GT_STORE_P(frame.slot_34 , cursor);
        }
      }
    }
    label_1:
    if (((GT_LOAD_P(u8, frame.slot_34) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff), status < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), frame.slot_3f);
    }

    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), status < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), &frame.slot_40);
    }
  }
  FUN_00293a6c(&frame.slot_3c, result);
  if (object != (&frame.slot_3c))
  {
    FUN_00257ad8(object, frame.slot_3c);
  }
  return FUN_002579ec(&frame.slot_3c);
}
