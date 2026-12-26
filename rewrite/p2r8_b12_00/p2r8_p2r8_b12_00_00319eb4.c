/* GT PSP EBOOT 0x00319eb4 - leaf helper */
#include "p2r8_b12_00.h"
void *p2r8_p2r8_b12_00_00319eb4(Arg0Object_d6c9af *value, void *value2)
{
  Frame_00319eb4 frame;
  s8 *aux_ptr;
  s32 state;
  void *temp_ptr;
  LocalView_p2r8_b12_00_00319eb4_tmp3 *object_ptr;
  u32 status;
  aux_ptr = FUN_00331ed0(value2, 0x2f);
  status = ((u8 *) aux_ptr) - ((u8 *) value2);
  if (status < 0x40)
  {
    FUN_9dd0_00378830(frame.slot_60, value2, status);
    object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00319eb4_tmp3, value->ptr_c);
    frame.slot_60[status] = 0;
    if (object_ptr != 0)
    {
      temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
      while (state = FUN_003778c4(frame.slot_60, temp_ptr), 0 < state)
      {
        object_ptr = GT_LOAD_P(LocalView_p2r8_b12_00_00319eb4_tmp3, object_ptr->ptr_14);
        if (object_ptr == 0)
        {
          return 0;
        }
        temp_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
      }

      if (state == 0)
      {
        if ((*aux_ptr) == '/')
        {
          object_ptr = (LocalView_p2r8_b12_00_00319eb4_tmp3 *) p2r8_p2r8_b12_00_00319eb4((void *) object_ptr, (void *) (((u8 *) aux_ptr) + 1));
          return object_ptr;
        }
        return object_ptr;
      }
    }
  }
  return 0;
}
