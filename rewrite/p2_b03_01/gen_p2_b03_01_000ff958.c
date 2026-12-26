/* GT PSP EBOOT 0x000ff958 - leaf helper */
#include "p2_b03_01.h"
void gen_p2_b03_01_000ff958(Arg0Object_5ee179 *value)
{
  u16 state;
  s32 offset;
  s32 delta;
  void *cursor;
  cursor = ((u8 *) value) - value->s32_4;
  if (cursor != 0)
  {
    GT_STORE_P(value->ptr_4 , (void *) value);
    if (value->s32_58 != 0)
    {
      GT_STORE_P(value->ptr_58 , cursor + value->s32_58);
    }
    if (value->s32_5c != 0)
    {
      GT_STORE_P(value->ptr_5c , cursor + value->s32_5c);
    }
    if (value->s32_60 != 0)
    {
      GT_STORE_P(value->ptr_60 , cursor + value->s32_60);
    }
    if (value->s32_64 != 0)
    {
      GT_STORE_P(value->ptr_64 , cursor + value->s32_64);
    }
    if (value->s32_68 != 0)
    {
      GT_STORE_P(value->ptr_68 , cursor + value->s32_68);
    }
    if (value->s32_6c != 0)
    {
      GT_STORE_P(value->ptr_6c , cursor + value->s32_6c);
    }
    if (value->s32_70 != 0)
    {
      GT_STORE_P(value->ptr_70 , cursor + value->s32_70);
    }
    if (value->s32_74 != 0)
    {
      GT_STORE_P(value->ptr_74 , cursor + value->s32_74);
    }
    if (value->s32_78 != 0)
    {
      GT_STORE_P(value->ptr_78 , cursor + value->s32_78);
    }
    if (value->s32_7c != 0)
    {
      GT_STORE_P(value->ptr_7c , cursor + value->s32_7c);
    }
    if (value->s32_80 != 0)
    {
      GT_STORE_P(value->ptr_80 , cursor + value->s32_80);
    }
    if (value->s32_84 != 0)
    {
      GT_STORE_P(value->ptr_84 , cursor + value->s32_84);
    }
    if (value->s32_8c != 0)
    {
      GT_STORE_P(value->ptr_8c , cursor + value->s32_8c);
    }
    if (value->s32_90 != 0)
    {
      GT_STORE_P(value->ptr_90 , cursor + value->s32_90);
    }
    if (value->s32_9c != 0)
    {
      GT_STORE_P(value->ptr_9c , cursor + value->s32_9c);
    }
    if (value->u16_38 == 0)
    {
      state = value->u16_4a;
    }
    else
    {
      delta = 0;
      offset = value->s32_58;
      while (1)
      {
        FUN_3d38_000f7578(offset + (delta * 8), cursor);
        delta = delta + 1;
        if (((s32) ((u32) value->u16_38)) <= delta)
          break;
        offset = value->s32_58;
      }

      state = value->u16_4a;
    }
    if (state == 0)
    {
      state = value->u16_54;
    }
    else
    {
      delta = 0;
      offset = value->s32_7c;
      while (1)
      {
        FUN_000f7560((delta * 0x10) + offset, cursor);
        delta = delta + 1;
        if (((s32) ((u32) value->u16_4a)) <= delta)
          break;
        offset = value->s32_7c;
      }

      state = value->u16_54;
    }
    if (state != 0)
    {
      delta = 0;
      offset = value->s32_9c;
      while (1)
      {
        FUN_000f7970(offset + (delta * 0x20), cursor);
        delta = delta + 1;
        if (((s32) ((u32) value->u16_54)) <= delta)
          break;
        offset = value->s32_9c;
      }

    }
  }
  return;
}
