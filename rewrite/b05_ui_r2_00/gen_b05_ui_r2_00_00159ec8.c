/* GT PSP EBOOT 0x00159ec8 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_00159ec8(Arg0Object_7ca452 *value, s32 value2)
{
  u8 state;
  u8 word;
  u8 data_word;
  s32 offset;
  u32 status;
  s8 delta;
  LocalView_b05_ui_r2_00_00159ec8_tmp3 *object_ptr;
  LocalView_b05_ui_r2_00_00159ec8_tmp4 *item_ptr;
  u32 distance;
  LocalView_b05_ui_r2_00_00159ec8_tmp6 *node_ptr;
  u8 *aux_ptr;
  float value_f;
  float scale_f;
  item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00159ec8_tmp4, value->ptr_8);
  node_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00159ec8_tmp6, value->ptr_c);
  delta = ((u8) item_ptr->s8_512);
  aux_ptr = ((void *) node_ptr) + 0x270;
  distance = (u32) item_ptr->u8_5f8;
  if (delta != '\0')
  {
    item_ptr->s8_512 = delta + (-1);
    node_ptr = FUN_00159c6c(item_ptr);
    if (node_ptr != ((void *) 2))
    {
      return 0xffffffff;
    }
    if (delta != '\x01')
    {
      return 0xffffffff;
    }
    if (item_ptr->s8_511 == '\0')
    {
      return 0xffffffff;
    }
    item_ptr->u8_512 = 1;
    return 0xffffffff;
  }
  if (item_ptr->s8_510 != '\0')
  {
    if (distance == 0)
    {
      return 0xffffffff;
    }
    return 0;
  }
  offset = FUN_001517bc(value);
  if (offset != 0)
  {
    return 0xffffffff;
  }
  scale_f = item_ptr->f32_6c4;
  if ((0.2777778f < scale_f) && (distance == 0))
  {
    return 1;
  }
  value_f = item_ptr->f32_530;
  if (0.0f < value_f)
  {
    if (scale_f < 0.2777778f)
    {
      if (distance == 1)
      {
        return 0xffffffff;
      }
      return 1;
    }
    label_1:
    if (((distance != 0) && (distance < node_ptr->u8_280)) && (GenDivF(GenMulF((float) (node_ptr->u16_23c + 500), 0.10471976f), *((float *) ((aux_ptr + ((s32) (distance * 4))) + 0x80))) < scale_f))
    {
      return distance + 1;
    }

  }
  else
  {
    if ((-0.2777778f) <= scale_f)
      goto label_1;
    if (distance != 0)
    {
      return 0;
    }
  }
  offset = FUN_77e4_00159c6c(item_ptr);
  if (offset == 1)
  {
    if (item_ptr->s8_511 != '\0')
    {
      return 0xffffffff;
    }
    delta = ((u8) item_ptr->s8_5f9);
  }
  else
    if (offset == 2)
  {
    if (('\0' < item_ptr->s8_511) && (distance < node_ptr->u8_280))
    {
      item_ptr->u8_512 = 1;
      return distance + 1;
    }
    if (item_ptr->s8_511 < '\0')
    {
      if (1 < ((s32) distance))
      {
        item_ptr->u8_512 = 1;
        return distance - 1;
      }
      delta = ((u8) item_ptr->s8_5f9);
    }
    else
    {
      delta = ((u8) item_ptr->s8_5f9);
    }
  }
  else
  {
    delta = ((u8) item_ptr->s8_5f9);
  }
  if (delta != '\x01')
  {
    return 0xffffffff;
  }
  if (value2 != 0)
  {
    if (distance == 0)
    {
      return 0xffffffff;
    }
    status = FUN_00159d80(scale_f, value, 0);
    if (((s32) ((u32) node_ptr->u8_280)) < ((s32) status))
    {
      status = (u32) node_ptr->u8_280;
    }
    if (status == distance)
    {
      return 0xffffffff;
    }
    return status;
  }
  if (distance == 0)
  {
    return 0xffffffff;
  }
  if (distance == 1)
  {
    if (node_ptr->u8_280 == 1)
    {
      return 0xffffffff;
    }
    offset = FUN_00159d1c(value, 1);
    object_ptr = (LocalView_b05_ui_r2_00_00159ec8_tmp3 *) (-20000);
    label_2:
    state = *aux_ptr;

  }
  else
  {
    offset = 20000;
    if (distance < node_ptr->u8_280)
    {
      offset = FUN_00159d1c(value, distance);
    }
    object_ptr = FUN_00159cb8(value, distance);
    if (value_f < 0.05f)
    {
      object_ptr = ((void *) object_ptr) + (((u32) gen_data_004da236) * 100);
    }
    if (0.8f < item_ptr->f32_538)
    {
      object_ptr = ((void *) object_ptr) + (((u32) gen_data_004da237) * 100);
    }
    if (0.25f < value_f)
    {
      object_ptr = ((void *) object_ptr) + ((s32) (((u32) gen_data_004da235) * (-100)));
      goto label_2;
    }
    state = *aux_ptr;
  }
  if (state < 0xc)
  {
    distance = 1 << (state & 0x1f);
    word = 1;
    data_word = 0;
    if ((((distance & 0xa06) != 0) || ((data_word = 1, (distance & 0x508) != 0))) || ((word = 0, (distance & 0xf1) != 0)))
      goto label_3;
  }
  word = 0;
  data_word = 0;
  label_3:
  if (((s32) *(s16 *) (void *) (((u8 *) item_ptr) + 0x58e)) < ((s32) (__INTPTR_TYPE__) object_ptr))
  {
    distance = item_ptr->u8_5f8 - 1;
    if (((node_ptr->s8_272 == '\x01') && ((node_ptr = FUN_00157bb4(aux_ptr), node_ptr != 0))) && (0.8f < item_ptr->f32_53c))
    {
      status = FUN_8195_00159d80(gt_fpu_from_bits(item_ptr->u32_6c4), value, 0);
      word = ((s32) status) < ((s32) distance);
      distance = 0xffffffff;
      if (word)
      {
        distance = status;
      }
    }
  }
  else
  {
    distance = 0xffffffff;
    if (offset < item_ptr->s16_58e)
    {
      offset = 0;
      distance = item_ptr->u8_5f8 + 1;
      do
      {
        if ((word && (offset < 2)) || (data_word && (1 < offset)))
        {
          item_ptr = FUN_f2d4_00151300(value, offset);
          if (item_ptr->f32_54 == 0.0f)
          {
            return 0xffffffff;
          }
          object_ptr = FUN_c9b8_0013e68c(node_ptr, offset, item_ptr->u8_e9);
          if (item_ptr->f32_3c < GenMulF(object_ptr->f32_164, item_ptr->f32_38))
          {
            return 0xffffffff;
          }
        }
        offset = offset + 1;
      }
      while (offset != 4);
    }
  }

  return distance;
}
