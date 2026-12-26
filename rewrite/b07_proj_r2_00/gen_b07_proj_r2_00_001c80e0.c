/* GT PSP EBOOT 0x001c80e0 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c80e0(u32 value, u8 *object2, s32 value3, s32 value4, s32 value5)
{
  Frame_001c80e0 frame;
  u8 *aux_ptr;
  s32 offset;
  s32 delta;
  s32 distance;
  u8 *temp_ptr;
  s32 stride;
  *object2 = 0;
  FUN_001c8040(frame.slot_2c, value);
  stride = 0;
  temp_ptr = (void *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0]);
  if (value4 < 1)
  {
    label_1:
    if ((value5 - value4) < 1)
    {
      offset = 0;
      label_2:
      if (offset <= value3)
      {
        if (0 < offset)
        {
          temp_ptr = ((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (stride * 4);
          stride = 0;
          do
          {
            aux_ptr = object2 + stride;
            stride = stride + 1;
            *aux_ptr = *temp_ptr;
            temp_ptr = temp_ptr + 1;
          }
          while (offset != stride);
        }
        if (((void *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (-0xc))) == ((void *) gen_arru8_00570fd0))
        {
          return;
        }
        stride = FUN_0035c804((LocalView_b07_proj_r2_00_NestedView_001c80e0_1 *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (-4)), 0xffffffff);
        if (stride < 1)
        {
          FUN_0038142c((LocalView_b07_proj_r2_00_NestedView_001c80e0_1 *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (-0xc)), frame.slot_30);
          return;
        }
        return;
      }

    }
    else
    {
      delta = (s32) ((s8) gen_arru8_0048f16c[*temp_ptr]);
      distance = 0;
      for (offset = stride + delta; offset < (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (-0xc)))); offset = offset + delta)
      {
        distance = distance + 1;
        temp_ptr = temp_ptr + delta;
        if (distance == (value5 - value4))
        {
          offset = offset - stride;
          goto label_2;
        }
        delta = (s32) ((s8) gen_arru8_0048f16c[*temp_ptr]);
      }

    }

  }
  else
  {
    delta = 0;
    offset = (s32) ((s8) gen_arru8_0048f16c[GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])->u32_0]);
    for (stride = offset; stride < (*((s32 *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (-0xc)))); stride = stride + offset)
    {
      delta = delta + 1;
      temp_ptr = temp_ptr + offset;
      if (value4 == delta)
        goto label_1;
      offset = (s32) ((s8) gen_arru8_0048f16c[*temp_ptr]);
    }

  }
  if ((((void *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (-0xc))) != ((void *) gen_arru8_00570fd0)) && ((stride = FUN_0035c804((LocalView_b07_proj_r2_00_NestedView_001c80e0_1 *) (((u8 *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0])) + (-4)), 0xffffffff), stride < 1)))
  {
    FUN_0038142c(((LocalView_b07_proj_r2_00_NestedView_001c80e0_1 *) ((void *) GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c80e0_1, frame.slot_2c[0]) + (-0xc))), frame.slot_30);
  }
  return;
}
