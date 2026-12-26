/* GT PSP EBOOT 0x002d8a78 - leaf helper */
#include "p2r4_b11_00.h"
u32 fn_str_getwaveinfo_002d8a78(u32 value, s32 value2, Arg2Object_124a76 *object3)
{
  LocalView_p2r4_b11_00_002d8a78_tmp *object_ptr;
  u32 word;
  s32 offset;
  LocalView_p2r4_b11_00_002d8a78_tmp *state;
  state = (LocalView_p2r4_b11_00_002d8a78_tmp *) fn_sgxres_2f74_002d7278(value, gen_str_0048cf50);
  if (state == 0)
  {
    word = 0;
  }
  else
    if (state->s32_24 == 0)
  {
    word = 0;
  }
  else
    if (value2 < 0)
  {
    word = 0;
  }
  else
    if ((state->s32_30 + (-1)) < value2)
  {
    word = 0;
  }
  else
  {
    object_ptr = (LocalView_p2r4_b11_00_002d8a78_tmp *) (((u8 *) GT_LOAD_P(void, state->voidptr_24)) + (value2 * 0x38));
    if (object3 != 0)
    {
      object3->s32_0 = (s32) object_ptr->s8_10;
      object3->s32_4 = (s32) object_ptr->s8_11;
      object3->s32_8 = object_ptr->s32_14;
      if (object_ptr->s32_2c < 0)
      {
        object3->s32_10 = -1;
        offset = object_ptr->s32_28;
      }
      else
      {
        object3->s32_10 = object_ptr->s32_2c - object_ptr->s32_24;
        offset = object_ptr->s32_30;
      }
      object3->s32_c = offset - object_ptr->s32_24;
      object3->s32_14 = object_ptr->s32_18;
      object3->s32_18 = object_ptr->s32_1c;
      object3->s32_1c = object_ptr->s32_38;
      if (object3->s32_0 == 4)
      {
        offset = object_ptr->s32_34;
      }
      else
      {
        offset = object_ptr->s32_34;
        if (object3->s32_0 != 6)
        {
          offset = offset * object_ptr->s8_11;
        }
      }
      object3->s32_20 = offset;
    }
    word = 1;
  }
  return word;
}
