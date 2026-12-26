/* GT PSP EBOOT 0x0032bc48 - leaf helper */
#include "p2r5_b12_00.h"
s32 p2r5_p2r5_b12_00_0032bc48(Arg0Object_d03d33 *value, void *value2, s32 value3, s8 value4, s8 value5)
{
  Frame_0032bc48 frame;
  u8 word;
  LocalView_p2r5_b12_00_0032bc48_tmp *object_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r5_b12_00_0032bc48_ptr *item_ptr;
  s32 *aux_ptr;
  LocalView_p2r5_b12_00_0032bc48_ptr3 *node_ptr;
  s32 state;
  delta = 0;
  if ((-1) < value->s32_c)
  {
    node_ptr = (void *) frame.slot_fc;
    frame.slot_180 = 0xc0;
    state = sceNetAdhocMatchingGetMembers_00476ea0(value->s32_c, &frame.slot_180, node_ptr);
    delta = -1;
    if ((-1) < state)
    {
      delta = 0;
      if (value3 == 0)
      {
        delta = -1;
      }
      else
      {
        do
        {
          item_ptr = (delta * 0x98) + value2;
          aux_ptr = ((void *) node_ptr) + 4;
          FUN_2d65_00332018(item_ptr, 0, 0x98);
          offset = 0;
          item_ptr->s32_0 = *aux_ptr;
          item_ptr->u8_4 = node_ptr->u8_8;
          word = node_ptr->u8_9;
          item_ptr->s32_8 = -1;
          item_ptr->u8_5 = word;
          object_ptr = (void *) value;
          do
          {
            if ((object_ptr->s32_928 == item_ptr->s32_0) && (object_ptr->s32_92c == item_ptr->s32_4))
            {
              item_ptr->s32_8 = *((s32 *) (((u8 *) (((void *) value) + (offset * 0x98))) + 0x930));
              break;
            }
            offset = offset + 1;
            object_ptr = ((void *) object_ptr) + 0x98;
          }
          while (offset != 0x10);
          if ((value5 == '\0') || (item_ptr->s32_8 != (-1)))
          {
            state = FUN_48cc_00332170(aux_ptr, ((void *) value) + 0xa0, 6);
            if (state == 0)
            {
              item_ptr->u8_90 = 1;
            }
            if (value4 != '\0')
            {
              if (((s8) item_ptr->s32_90) == '\0')
              {
                state = sceNetAdhocctlGetNameByAddr_1250_00476f00(aux_ptr, frame.slot_17c);
                if ((-1) < state)
                {
                  FUN_00378830(((void *) item_ptr) + 0x10, frame.slot_17c, 0x80);
                }
              }
              else
              {
                FUN_00378830(((void *) item_ptr) + 0x10, (Arg0Object_d03d33 *) (((u8 *) value) + 0x1c), 0x80);
              }
            }
            delta = delta + 1;
            node_ptr = GT_LOAD_P(LocalView_p2r5_b12_00_0032bc48_ptr3, node_ptr->ptr_0);
          }
          else
          {
            node_ptr = GT_LOAD_P(LocalView_p2r5_b12_00_0032bc48_ptr3, node_ptr->ptr_0);
          }
          if (node_ptr == 0)
          {
            return delta;
          }
        }
        while (delta != value3);
        delta = -1;
      }
    }
  }
  return delta;
}
