/* GT PSP EBOOT 0x0038733c - leaf helper */
#include "p2r8_b14_00.h"
void p2r8_p2r8_b14_00_0038733c(Arg0Object_fc3e71 *value, u32 *object2)
{
  Frame_0038733c frame;
  u32 offset;
  void *aux_ptr;
  LocalView_p2r8_b14_00_0038733c_ptr *object_ptr;
  if ((((s32) ((u32) ((((u8 *) object2) - ((u8 *) value)) >> 3) * 0xaaaaaaabu))) < 0x11)
  {
    FUN_003870bc(value, object2);
  }
  else
  {
    object_ptr = ((void *) value) + 0x180;
    FUN_6c6e_003870bc(value, object_ptr);
    if (((void *) object_ptr) != object2)
    {
      frame.slot_44 = value->u32_184;
      while (1)
      {
        frame.slot_48 = object_ptr->u32_0;
        GT_STORE_P(frame.slot_40 , 0);
        offset = (object_ptr->u32_c - object_ptr->u32_8) & 0xfffffffe;
        GT_STORE_P(frame.slot_3c , 0);
        GT_STORE_P(frame.slot_38 , 0);
        GT_STORE_P(frame.slot_40 , FUN_2dd3_00257c20(offset, 4));
        aux_ptr = GT_LOAD_P(void, frame.slot_40) + offset;
        GT_STORE_P(frame.slot_3c , GT_LOAD_P(void, frame.slot_40));
        GT_STORE_P(frame.slot_38 , aux_ptr);
        GT_STORE_P(frame.slot_3c , FUN_ea2f_fix8f1b37_00386654(GT_LOAD_P(void, object_ptr->voidptr_8), GT_LOAD_P(void, object_ptr->voidptr_c), GT_LOAD_P(void, frame.slot_40), frame.slot_4f));
        FUN_00386fe8(object_ptr, &frame.slot_48, aux_ptr);
        FUN_00386644(GT_LOAD_P(void, frame.slot_40), GT_LOAD_P(void, frame.slot_3c), &frame.slot_50);
        if (GT_LOAD_P(void, frame.slot_40) != 0)
        {
          thunk_FUN_2d65_00257c54(GT_LOAD_P(void, frame.slot_40), ((((u8 *) GT_LOAD_P(void, frame.slot_38)) - ((u8 *) GT_LOAD_P(void, frame.slot_40))) >> 1) << 1, 4);
        }
        if (((void *) object2) == (((void *) object_ptr) + 0x18))
          break;
        frame.slot_44 = object_ptr->u32_1c;
        object_ptr = ((void *) object_ptr) + 0x18;
      }

    }
  }
  return;
}
