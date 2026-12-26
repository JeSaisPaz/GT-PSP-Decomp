/* GT PSP EBOOT 0x0024d59c - leaf helper */
#include "r4u_props.h"

void r4u_props_0024d59c(R4uObj_0024d59c_object *object)
{
  R4uFrame_0024d59c frame;
  u8 word;
  u8 result;
  s16 state;
  u32 offset;
  s32 state2;
  u32 offset2;
  object->f_5c_u8 = 0;
  do
  {
    r4u_callee_003304e0(r4u_arru8_004f2d34);
    offset = object->f_24;
    offset2 = offset + 1;
    if (object->f_1c <= offset2)
    {
      offset2 = offset2 - object->f_1c;
    }
    label_1:
    if ((((*((u8 *) (GT_LOAD_P(void, object->f_28) + (s32) offset))) ^ 1) & 1) != 0)
    {
      state = *((s16 *) (GT_LOAD_P(void, object->f_10) + ((s32) (offset * 2))));
      if (state != 0)
      {
        if ((((*((u8 *) (GT_LOAD_P(void, object->f_28) + (s32) offset))) & 7) >> 1) == 3)
        {
          state2 = object->f_4;
          if (state2 == 0)
          {
            state2 = object->f_0;
            goto label_2;
          }
          label_3:
          sceFontGetCharInfo(state2, state, frame.f_68);

          word = object->f_9;
          frame.f_6c = object->f_c + (offset * object->f_1e);
          result = object->f_8;
          frame.f_7c = frame.f_60 << 6;
          frame.f_78 = ((((u32) word) - frame.f_5c) - ((u32) object->f_b)) * 0x40;
          frame.f_70 = (u16) (result >> 1);
          frame.f_74 = (u16) result;
          frame.f_72 = (u16) word;
          frame.f_80 = 0;
          frame.f_6e = 0;
          sceFontGetCharGlyphImage_Clip(state2, *((u16 *) (((s32) (offset * 2)) + GT_LOAD_P(void, object->f_10))), &frame.f_80, 0, 0, result, (u32) word);
        }
        else
        {
          state2 = object->f_0;
          label_2:
          if (state2 != 0)
            goto label_3;

        }
        *((u8 *) ((s32) offset + GT_LOAD_P(void, object->f_28))) = (*((u8 *) ((s32) offset + GT_LOAD_P(void, object->f_28)))) | 1;
        if (object->f_24 == 0)
        {
          object->f_24 = object->f_1c - 1;
        }
        else
        {
          object->f_24 = offset - 1;
        }
      }
    }

    if (offset2 != offset)
    {
      if (offset == 0)
      {
        offset = object->f_1c - 1;
      }
      else
      {
        offset = offset - 1;
      }
      goto label_1;
    }
    r4u_callee_0033057c(r4u_arru8_004f2d34);
    r4u_callee_00324c44(((void *) object) + 0x30);
    if (((s8) object->f_5c) != '\0')
    {
      return;
    }
  }
  while (1);
}
