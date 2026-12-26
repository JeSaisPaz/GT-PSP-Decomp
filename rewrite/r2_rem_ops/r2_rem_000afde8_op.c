/* GT PSP EBOOT 0x000afde8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000afde8_op(GenObj_rem_arg0_8fb9a9 *object, GenObj_rem_arg1_3c2509 *object2)
{
  GenFrame_000afde8 frame;
  s8 state;
  u32 *handle;
  s8 *handle2;
  s8 offset;
  u32 word;
  u32 offset2;
  u32 offset3;
  u8 *buf_base;
  u32 state2;
  s32 offset5;
  u32 offset6;
  u32 offset7;
  u32 offset8;
  offset = object->f_12;
  object->f_13 = 1;
  state = offset + '\x01';
  object->f_12 = state;
  if (state == '\x03')
  {
    object->f_12_u8 = 0;
  }
  if (offset == '\0')
  {
    frame.f_20[0] = 0xffffffff;
    gen_callee_564844_003ad6ec(GT_LOAD_P(void, object->f_0_ptr), ((u8 *) GT_LOAD_P(void, object->f_0_ptr)) + object->f_4, frame.f_20);
    gen_callee_e5cf48_00332018(GT_LOAD_P(u32, object->f_8), 0, ((object->f_c + 0x1fU) >> 5) << 2);
    object->f_10 = 0;
    GT_LOAD_FN(GenVfn_000afde8_1, GT_LOAD_P(GenVt_000afde8_object2, object2->f_0)->f_8)(object2, object);
    state2 = object->f_4;
    if (state2 != 0)
    {
      buf_base = (u8 *) GT_LOAD_P(void, object->f_0_ptr);
      offset2 = 0;
      offset3 = 0xffffffff;
      offset8 = 0xffffffff;
      offset6 = 0;
      offset7 = 0;
      offset5 = 1;
      do
      {
        if ((((s32) offset2) < 0) && (offset5 != 1))
        {
          handle = ((void *) (((void *) GT_LOAD_P(u32, object->f_8)) + ((s32) ((((u32) (-offset5)) >> 5) * (-4))))) + (-4);
          word = 0;
        }
        else
        {
          handle = ((void *) GT_LOAD_P(u32, object->f_8)) + ((offset2 >> 5) * 4);
          word = offset2 & 0x1f;
        }
        if (((*handle) & (1 << word)) == 0)
        {
          handle2 = (s8 *) (buf_base + offset2);
          if (1 < offset7)
            goto label_1;
          offset = *handle2;
          if (offset == '\0')
          {
            offset7 = offset7 + 1;
            if (offset7 == 1)
            {
              offset8 = offset2;
            }
            goto label_2;
          }
        }
        else
        {
          offset6 = offset6 + 1;
          if (offset6 < 2)
          {
            offset3 = offset2;
          }
          else
          {
            *(buf_base + offset2) = 1;
            buf_base = (u8 *) GT_LOAD_P(void, object->f_0_ptr);
            state2 = object->f_4;
          }
          label_2:
          handle2 = (s8 *) (buf_base + offset2);

          label_1:
          offset = *handle2;

        }
        if ((-1) < offset)
        {
          object->f_10 = (s16) offset5;
        }
        offset2 = offset2 + 1;
        offset5 = offset5 + 1;
      }
      while (offset2 < state2);
      if ((offset7 == 1) && ((*(buf_base + (s32) offset8) = 0xff, (offset8 + 1) == ((u32) object->f_10))))
      {
        object->f_10 = (s16) offset8;
      }
      if (1 < offset6)
      {
        *((u8 *) (((void *) GT_LOAD_P(void, object->f_0_ptr)) + (s32) offset3)) = 1;
      }
    }
  }
  return;
}
