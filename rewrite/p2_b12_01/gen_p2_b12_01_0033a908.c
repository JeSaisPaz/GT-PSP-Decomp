/* GT PSP EBOOT 0x0033a908 - leaf helper */
#include "p2_b12_01.h"
void gen_p2_b12_01_0033a908(Arg0Object_ec6a6f *object)
{
  u32 word;
  s32 offset;
  u32 value;
  u32 state;
  u32 data_word;
  LocalView_p2_b12_01_0033a908_ptr *object_ptr;
  u32 status;
  LocalView_p2_b12_01_0033a908_ptr2 *item_ptr;
  u32 mode;
  s32 delta;
  LocalView_p2_b12_01_0033a908_ptr3 *node_ptr;
  u32 flag;
  u32 field_value;
  s32 kind;
  s32 distance;
  object_ptr = (void *) object;
  item_ptr = ((void *) object) + 0x320;
  do
  {
    word = object_ptr->u32_4;
    value = object_ptr->u32_8;
    data_word = object_ptr->u32_c;
    item_ptr->u32_0 = object_ptr->u32_0;
    object_ptr = ((void *) object_ptr) + 0x10;
    item_ptr->u32_4 = word;
    item_ptr->u32_8 = value;
    item_ptr->u32_c = data_word;
    item_ptr = ((void *) item_ptr) + 0x10;
  }
  while (((void *) object_ptr) != (((void *) object) + 0x320));
  distance = object->u32_644;
  if (0 < (distance + (-1)))
  {
    offset = 0;
    object_ptr = (void *) object;
    do
    {
      field_value = object_ptr->u32_320;
      kind = offset + 1;
      word = object_ptr->u32_324;
      flag = ((s32) field_value) >> 0x1f;
      state = field_value;
      if (kind < distance)
      {
        mode = (((u8 *) (((void *) object) + ((kind * 2) * 4))) + 800)[1];
        delta = kind;
        node_ptr = (LocalView_p2_b12_01_0033a908_ptr3 *) (((u8 *) (((void *) object) + ((kind * 2) * 4))) + 800);
        do
        {
          status = node_ptr->u32_0;
          if (((s32) flag) < ((s32) mode))
          {
            label_1:
            flag = ((s32) status) >> 0x1f;

            offset = delta;
            state = status;
          }
          else
            if ((flag == mode) && (state < status))
            goto label_1;
          delta = delta + 1;
          if (delta == distance)
            break;
          mode = node_ptr->u32_c;
          node_ptr = (LocalView_p2_b12_01_0033a908_ptr3 *) (((u8 *) node_ptr) + 8);
        }
        while (1);
      }
      ((u32 *) object)[(offset * 2) + 200] = field_value;
      ((u32 *) object)[(offset * 2) + 0xc9] = word;
      object_ptr->u32_320 = state;
      object_ptr->u32_324 = flag;
      offset = kind;
      object_ptr = (LocalView_p2_b12_01_0033a908_ptr *) (((u8 *) object_ptr) + 8);
    }
    while (kind < (distance + (-1)));
  }
  return;
}
