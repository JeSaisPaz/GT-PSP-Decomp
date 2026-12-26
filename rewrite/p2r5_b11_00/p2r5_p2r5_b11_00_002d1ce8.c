/* GT PSP EBOOT 0x002d1ce8 - leaf helper */
#include "p2r5_b11_00.h"
void p2r5_p2r5_b11_00_002d1ce8(Arg0Object_fcf27d *value, u32 value2, u32 value3, u32 value4)
{
  u32 result;
  s8 word;
  LocalView_p2r5_b11_00_002d1ce8_tmp2 *object_ptr;
  s32 offset;
  void *aux_ptr;
  LocalView_p2r5_b11_00_002d1ce8_ptr *item_ptr;
  s32 state;
  s32 delta;
  LocalView_p2r5_b11_00_002d1ce8_tmp7 *node_ptr;
  u32 *temp_ptr;
  s8 distance;
  FUN_002d1834(value);
  FUN_002d4334(value, value2, value3, value4);
  state = value->s32_28;
  if (0 < state)
  {
    distance = '\0';
    delta = 0;
    temp_ptr = ((void *) value) + 0x84;
    node_ptr = (void *) value;
    do
    {
      object_ptr = GT_LOAD_P(LocalView_p2r5_b11_00_002d1ce8_tmp2, value->ptr_24);
      aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) object_ptr) + (delta * 0x10))) + 0xc)));
      if (delta < 1)
      {
        label_1:
        result = fn_sgxres_8385_002d7508(aux_ptr, 0);

        state = value->s32_28;
        *temp_ptr = result;
        temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
        word = distance;
        distance = distance + '\x01';
      }
      else
      {
        item_ptr = ((void *) object_ptr) + 0x1c;
        offset = 0;
        word = '\0';
        if (aux_ptr != GT_LOAD_P(void, object_ptr->voidptr_c))
        {
          do
          {
            offset = offset + 1;
            if (delta == offset)
              goto label_1;
            object_ptr = GT_LOAD_P(LocalView_p2r5_b11_00_002d1ce8_tmp2, item_ptr->ptr_0);
            item_ptr = ((void *) item_ptr) + 0x10;
          }
          while (aux_ptr != object_ptr);
          word = (s8) offset;
          if (offset < 0)
            goto label_1;
        }
      }
      delta = delta + 1;
      node_ptr->s8_64 = word;
      node_ptr = ((void *) node_ptr) + 1;
    }
    while (delta < state);
  }
  return;
}
