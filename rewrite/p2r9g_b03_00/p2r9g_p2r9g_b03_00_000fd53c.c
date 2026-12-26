/* GT PSP EBOOT 0x000fd53c - leaf helper */
#include "p2r9g_b03_00.h"
void p2r9g_p2r9g_b03_00_000fd53c(Arg0Object_45611f *value)
{
  s32 offset;
  void *cursor;
  s32 delta;
  cursor = ((u8 *) value) - value->s32_4;
  if (cursor != 0)
  {
    GT_STORE_P(value->ptr_4 , (void *) ((void *) value));
    if (value->s32_48 != 0)
    {
      GT_STORE_P(value->ptr_48 , (void *) (cursor + value->s32_48));
    }
    if (value->s32_50 != 0)
    {
      GT_STORE_P(value->ptr_50 , (void *) (cursor + value->s32_50));
    }
    if (value->s32_58 != 0)
    {
      GT_STORE_P(value->ptr_58 , (void *) (cursor + value->s32_58));
    }
    if (value->s32_60 != 0)
    {
      GT_STORE_P(value->ptr_60 , (void *) (cursor + value->s32_60));
    }
    if (value->s32_68 != 0)
    {
      GT_STORE_P(value->ptr_68 , (void *) (cursor + value->s32_68));
    }
    if (value->s32_70 != 0)
    {
      GT_STORE_P(value->ptr_70 , (void *) (cursor + value->s32_70));
    }
    if (value->s32_78 != 0)
    {
      GT_STORE_P(value->ptr_78 , (void *) (cursor + value->s32_78));
    }
    if (value->s32_80 != 0)
    {
      GT_STORE_P(value->ptr_80 , (void *) (cursor + value->s32_80));
    }
    if (value->s32_88 != 0)
    {
      GT_STORE_P(value->ptr_88 , (void *) (cursor + value->s32_88));
    }
    if (value->s32_90 != 0)
    {
      GT_STORE_P(value->ptr_90 , (void *) (cursor + value->s32_90));
    }
    if (value->s32_98 != 0)
    {
      GT_STORE_P(value->ptr_98 , (void *) (cursor + value->s32_98));
    }
    if (value->s32_a0 != 0)
    {
      GT_STORE_P(value->ptr_a0 , (void *) (cursor + value->s32_a0));
    }
    if (value->s32_a8 != 0)
    {
      GT_STORE_P(value->ptr_a8 , (void *) (cursor + value->s32_a8));
    }
    if (value->s32_b0 != 0)
    {
      GT_STORE_P(value->ptr_b0 , (void *) (cursor + value->s32_b0));
    }
    if (value->s32_b8 != 0)
    {
      GT_STORE_P(value->ptr_b8 , (void *) (cursor + value->s32_b8));
    }
    if (value->s32_44 < 1)
    {
      offset = value->s32_8c;
    }
    else
    {
      delta = 0;
      offset = value->s32_48;
      while (1)
      {
        FUN_000f7578(offset + (delta * 8), cursor);
        delta = delta + 1;
        if (value->s32_44 <= delta)
          break;
        offset = value->s32_48;
      }

      offset = value->s32_8c;
    }
    if (offset < 1)
    {
      offset = value->s32_b4;
    }
    else
    {
      delta = 0;
      offset = 0;
      do
      {
        delta = delta + 1;
        FUN_000fcf7c((void *) ((__INTPTR_TYPE__) (value->s32_90 + offset)), cursor);
        offset = offset + 0xc;
      }
      while (delta < value->s32_8c);
      offset = value->s32_b4;
    }
    if (0 < offset)
    {
      delta = 0;
      offset = 0;
      do
      {
        delta = delta + 1;
        FUN_000fd498((void *) ((__INTPTR_TYPE__) (offset + value->s32_b8)), cursor);
        offset = offset + 0x28;
      }
      while (delta < value->s32_b4);
    }
  }
  return;
}
