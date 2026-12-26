/* GT PSP EBOOT 0x0032d20c - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_0032d20c(Arg0Object_e9b855 *value)
{
  s32 offset;
  s32 word;
  s32 delta;
  s32 state;
  s32 status;
  s32 mode;
  LocalView_p2r9g_b12_00_0032d20c_tmp7 *object_ptr;
  LocalView_p2r9g_b12_00_0032d20c_ptr *item_ptr;
  s32 distance;
  s32 buffer[4];
  s32 stride;
  u8 *buffer_bytes = (u8 *) buffer;
  distance = 0;
  delta = value->s32_10 * 0x10;
  offset = (s32) ((u8 *) __builtin_alloca(delta + 0x20) - buffer_bytes);
  stride = delta + 4;
  FUN_deaa_00332018(buffer_bytes + offset, 0, stride);
  *((u32 *) (buffer_bytes + offset)) = value->u32_10;
  item_ptr = (LocalView_p2r9g_b12_00_0032d20c_ptr *) ((buffer_bytes + offset) + 4);
  FUN_003304e0(((void *) value) + 0x8fc);
  status = value->s32_928;
  object_ptr = (void *) value;
  do
  {
    mode = object_ptr->s32_92c;
    if ((status != 0) || (mode != 0))
    {
      state = value->s32_10;
      word = object_ptr->s32_930;
      distance = distance + 1;
      item_ptr->s32_0 = status;
      item_ptr->s32_4 = mode;
      item_ptr->s32_8 = word;
      item_ptr = ((void *) item_ptr) + 0x10;
      if (distance == state)
      {
        label_1:
        FUN_73c9_0033057c(((void *) value) + 0x8fc);

        if (0 < distance)
        {
          object_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
          *((s32 *) (buffer_bytes + offset)) = distance;
          FUN_385d_0032c8fc(value, buffer_bytes + offset, stride + (((s32) (((s32) ((__INTPTR_TYPE__) ((void *) object_ptr))) - distance)) * (-0x10)), 4, 1, 1);
        }
        return;
      }
    }
    if ((((void *) object_ptr) + 0x98) == (((void *) value) + 0x980))
      goto label_1;
    status = object_ptr->s32_9c0;
    object_ptr = (LocalView_p2r9g_b12_00_0032d20c_tmp7 *) (((u8 *) object_ptr) + 0x98);
  }
  while (1);
}
