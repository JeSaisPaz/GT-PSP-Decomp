/* GT PSP EBOOT 0x001c7534 - leaf helper */
#include "p2r9g_b07_00.h"
#include "../include/gt_div.h"
void p2r9g_p2r9g_b07_00_001c7534(Arg0Object_eab02a *value, u32 value2)
{
  Frame_001c7534 frame;
  void *cursor;
  u8 *aux_ptr;
  void *scan_ptr;
  void *walk_ptr;
  float *temp_ptr;
  s8 *call_ptr;
  void *offset_ptr;
  s32 col;
  u32 offset;
  s32 delta;
  s32 count;
  LocalView_p2r9g_b07_00_001c7534_ptr4 *object_ptr;
  LocalView_p2r9g_b07_00_001c7534_ptr4 *item_ptr;
  LocalView_p2r9g_b07_00_001c7534_ptr6 *node_ptr;
  LocalView_p2r9g_b07_00_001c7534_ptr6 *record_ptr;
  float scale_f;
  float ratio_f;
  float factor_f;
  void *data_ptr;
  FUN_001fcab0(value, value2);
  cursor = (void *) FUN_00164de4(value);
  record_ptr = (void *) (&value->s32_144);
  if (cursor == 0)
  {
    return;
  }
  data_ptr = (void *) GT_LOAD_P(void, value->voidptr_120);
  offset = value->u32_120;
  frame.slot_50 = gt_sdiv(value->s32_f0 + (-1), (s32) ((__INTPTR_TYPE__) data_ptr));
  cursor = (void *) GT_LOAD_P(void, value->voidptr_148);
  walk_ptr = ((u8 *) cursor) - value->s32_144;
  count = frame.slot_50 + 1;
  if (data_ptr != walk_ptr)
  {
    frame.slot_7f[0] = 0;
    if (((s32) (__INTPTR_TYPE__) (data_ptr)) < ((s32) (__INTPTR_TYPE__) (walk_ptr)))
    {
      FUN_fixf3244a_003fddfc(record_ptr, ((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) GT_LOAD_P(void, value->voidptr_144)) + (u32) (__UINTPTR_TYPE__) data_ptr)), cursor);
      offset = value->u32_120;
    }
    else
    {
      fn_str_vector_m_fill_insert_fix1b6cd9_003fdfb8(record_ptr, cursor, offset - ((s32) ((__INTPTR_TYPE__) walk_ptr)), frame.slot_7f);
      offset = value->u32_120;
    }
  }
  item_ptr = (void *) (&value->s32_12c);
  cursor = (void *) GT_LOAD_P(void, value->voidptr_130);
  walk_ptr = (void *) ((__INTPTR_TYPE__) (((u32) (((s32) (((s32) ((__INTPTR_TYPE__) cursor)) - value->s32_12c)) >> 2))));
  if (((u32) ((__UINTPTR_TYPE__) walk_ptr)) != offset)
  {
    frame.slot_78 = 0;
    if (offset < ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
    {
      FUN_003eb1a8(item_ptr, value->s32_12c + (offset * 4), cursor);
    }
    else
    {
      fn_str_vector_m_fill_insert_fixfc832b_003eb324(item_ptr, cursor, offset - ((s32) ((__INTPTR_TYPE__) walk_ptr)), &frame.slot_78);
    }
  }
  node_ptr = (void *) (&value->s32_150);
  walk_ptr = ((u8 *) GT_LOAD_P(void, value->voidptr_154)) - value->s32_150;
  if (count != ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
  {
    frame.slot_80 = 0;
    if (count < ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
    {
      FUN_fixf3244a_003fddfc(node_ptr, ((u8 *) ((__INTPTR_TYPE__) value->s32_150)) + count, GT_LOAD_P(void, value->voidptr_154));
    }
    else
    {
      fn_str_vector_m_fill_insert_0200_fix4eea0b_003fdfb8(node_ptr, value->s32_154, count - ((s32) ((__INTPTR_TYPE__) walk_ptr)), &frame.slot_80);
    }
  }
  object_ptr = (void *) (&value->s32_138);
  walk_ptr = (void *) ((__INTPTR_TYPE__) ((value->s32_13c - value->s32_138) >> 2));
  if (count != ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
  {
    frame.slot_7c = 0;
    if (count < ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
    {
      FUN_003eb1a8(object_ptr, value->s32_138 + (count * 4), (void *) ((__INTPTR_TYPE__) value->s32_13c));
      cursor = (void *) GT_LOAD_P(void, value->voidptr_120);
      goto label_1;
    }
    fn_str_vector_m_fill_insert_1301_fixf0e366_003eb324(object_ptr, value->s32_13c, count - ((s32) ((__INTPTR_TYPE__) walk_ptr)), &frame.slot_7c);
  }
  cursor = (void *) GT_LOAD_P(void, value->voidptr_120);
  label_1:
  /* the column/row counters are integers: null-derived pointer counters let
     gcc fold the wrap compare away and run col past n */
  if (0 < ((s32) value->u32_120))
  {
    col = 0;
    cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    while (1)
    {
      *((u32 *) (((u8 *) cursor) + (col * 4))) = 0;
      *(((u8 *) GT_LOAD_P(void, record_ptr->voidptr_0)) + col) = 0;
      col = col + 1;
      if (((s32) value->u32_120) <= col)
        break;
      cursor = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    }

  }

  if (count < 1)
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_f4);
  }
  else
  {
    walk_ptr = 0;
    do
    {
      *((u32 *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_0)) + (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4))) = 0;
      aux_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_0))) + walk_ptr;
      walk_ptr = walk_ptr + 1;
      *aux_ptr = 0;
    }
    while (count != ((u32) ((__UINTPTR_TYPE__) walk_ptr)));
    cursor = (void *) GT_LOAD_P(void, value->voidptr_f4);
  }
  if (cursor == 0)
  {
    cursor = (void *) GT_LOAD_P(void, value->voidptr_120);
  }
  else
  {
    col = 0;
    delta = 0;
    do
    {
      scan_ptr = (void *) FUN_001fc448(value, cursor);
      if (scan_ptr != 0)
      {
        FUN_001677ac(cursor, &frame.slot_74, &frame.slot_70);
        FUN_00162b20(cursor, &frame.slot_6c, &frame.slot_68, &frame.slot_64, frame.slot_60);
        temp_ptr = (void *) (((u8 *) GT_LOAD_P(void, item_ptr->voidptr_0)) + (col * 4));
        frame.slot_74 = GenAddF((float) (frame.slot_6c + frame.slot_68), frame.slot_74);
        frame.slot_70 = GenAddF((float) (frame.slot_64 + frame.slot_60[0]), frame.slot_70);
        if ((*temp_ptr) < frame.slot_74)
        {
          *temp_ptr = frame.slot_74;
          scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        }
        else
        {
          scan_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        }
        temp_ptr = scan_ptr + (delta * 4);
        if ((*temp_ptr) < frame.slot_70)
        {
          *temp_ptr = frame.slot_70;
        }
        scan_ptr = (void *) FUN_001630dc(cursor);
        if (scan_ptr != 0)
        {
          *(((u8 *) GT_LOAD_P(void, record_ptr->voidptr_0)) + col) = 1;
        }
        scan_ptr = (void *) FUN_00163124(cursor);
        if (scan_ptr != 0)
        {
          *(((u8 *) GT_LOAD_P(void, node_ptr->voidptr_0)) + delta) = 1;
        }
        col = col + 1;
        if (col == ((s32) value->u32_120))
        {
          delta = delta + 1;
          col = 0;
        }
      }
      cursor = (void *) FUN_00164a38(cursor);
    }
    while (cursor != 0);
    cursor = (void *) GT_LOAD_P(void, value->voidptr_120);
  }
  value->u32_15c = 0;
  factor_f = 0.0f;
  if (cursor != 0)
  {
    delta = 0;
    offset_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    while (1)
    {
      scan_ptr = (void *) ((__INTPTR_TYPE__) (delta * 4));
      call_ptr = (void *) (((u8 *) GT_LOAD_P(void, record_ptr->voidptr_0)) + delta);
      delta = delta + 1;
      factor_f = GenAddF(factor_f, *((float *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) scan_ptr) + (u32) (__UINTPTR_TYPE__) offset_ptr)))));
      if ((*call_ptr) != '\0')
      {
        value->s32_15c = value->s32_15c + 1;
      }
      if (((u32) ((__UINTPTR_TYPE__) cursor)) <= ((u32) delta))
        break;
      offset_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    }

  }
  value->u32_160 = 0;
  ratio_f = 0.0f;
  if (0 < count)
  {
    walk_ptr = 0;
    cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    while (1)
    {
      offset_ptr = (void *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) walk_ptr)) * 4));
      call_ptr = ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, node_ptr->voidptr_0))) + walk_ptr;
      walk_ptr = walk_ptr + 1;
      ratio_f = GenAddF(ratio_f, *((float *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) offset_ptr) + (u32) (__UINTPTR_TYPE__) cursor)))));
      if ((*call_ptr) != '\0')
      {
        value->s32_160 = value->s32_160 + 1;
      }
      if (count == ((u32) ((__UINTPTR_TYPE__) walk_ptr)))
        break;
      cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }

  }
  scale_f = 0.0f;
  if ((0.0f < factor_f) || (0.0f < ratio_f))
  {
    FUN_00209048(value, &frame.slot_6c, &frame.slot_68, &frame.slot_64, frame.slot_60);
    if (scale_f < factor_f)
    {
      factor_f = GenAddF(GenAddF(GenMulF((float) (value->s32_120 + (-1)), value->f32_124), factor_f), (float) (frame.slot_6c + frame.slot_68));
    }
    if (scale_f < ratio_f)
    {
      ratio_f = GenAddF(GenAddF(GenMulF((float) frame.slot_50, value->f32_128), ratio_f), (float) (frame.slot_64 + frame.slot_60[0]));
    }
  }
  FUN_00162cf0(factor_f, ratio_f, value);
  return;
}
