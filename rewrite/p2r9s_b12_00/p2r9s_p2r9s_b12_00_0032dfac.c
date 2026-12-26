/* GT PSP EBOOT 0x0032dfac - leaf helper */
#include "p2r9s_b12_00.h"
s32 p2r9s_p2r9s_b12_00_0032dfac(Arg0Object_9266ff *value, Arg1Object_97caec *object2, s32 value3)
{
  Frame_0032dfac frame;
  s32 state;
  s32 offset;
  LocalView_p2r9s_b12_00_0032dfac_ptr *object_ptr;
  offset = -1;
  if (value->s32_4 == 2)
  {
    frame.slot_1f0 = 0;
    state = sceNetAdhocctlGetScanInfo_00476ef8(&frame.slot_1f0, 0);
    if ((-1) < state)
    {
      if (frame.slot_1f0 == 0)
      {
        offset = 0;
      }
      else
      {
        object_ptr = (void *) (&frame.slot_1ec);
        state = sceNetAdhocctlGetScanInfo_1250_00476ef8(&frame.slot_1f0, object_ptr);
        if (((-1) < state) && ((offset = 0, frame.slot_1f0 != 0)))
        {
          while (1)
          {
            object2->u32_0 = frame.slot_1e8;
            FUN_00378830(((void *) object2) + 4, ((void *) object_ptr) + 8, 8);
            offset = offset + 1;
            object2->u32_c = object_ptr->s32_10;
            object2->s8_10 = (s8) object_ptr->s32_14;
            object2->u8_11 = object_ptr->u8_15;
            if (offset == value3)
              break;
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_0032dfac_ptr, object_ptr->ptr_0);
            if (object_ptr == 0)
            {
              return offset;
            }
            frame.slot_1e8 = object_ptr->s32_4;
            object2 = ((void *) object2) + 0x14;
          }

        }
      }
    }
  }
  return offset;
}
