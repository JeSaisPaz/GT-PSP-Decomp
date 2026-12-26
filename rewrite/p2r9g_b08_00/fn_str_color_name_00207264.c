/* GT PSP EBOOT 0x00207264 - leaf helper */
#include "p2r9g_b08_00.h"
void fn_str_color_name_00207264(Arg0Object_8cb587 *value, u32 value2)
{
  Frame_00207264 frame;
  void *aux_ptr;
  u8 *cursor;
  void *temp_ptr;
  u32 result;
  u32 offset;
  LocalView_p2r9g_b08_00_00207264_ptr *object_ptr;
  LocalView_p2r9g_b08_00_00207264_fval *item_ptr;
  void *call_ptr;
  u32 *data_ptr;
  u32 *work_ptr;
  LocalView_p2r9g_b08_00_00207264_ptr4 *node_ptr;
  void *state_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  u64 call_result;
  void *value_ptr;
  void *context_ptr;
  void *target;
  state_ptr = ((void *) value) + 4;
  FUN_422e_00384f44(&frame.slot_9c, state_ptr);
  FUN_00381eb8(&frame.slot_b0, gen_arru8_004a524c, frame.slot_c0);
  cursor = (void *) GT_LOAD_P(u8, frame.slot_9c);
  value_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_9c) + (-0xc))));
  frame.slot_94 = (u32) ((__UINTPTR_TYPE__) value_ptr);
  offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_b0) + (-0xc)));
  frame.slot_98 = offset;
  data_ptr = &frame.slot_98;
  if (((u32) ((__UINTPTR_TYPE__) value_ptr)) <= offset)
  {
    data_ptr = &frame.slot_94;
  }
  context_ptr = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, frame.slot_9c), GT_LOAD_P(u8, frame.slot_b0), *data_ptr));
  target = ((u8 *) value_ptr) - offset;
  if (context_ptr != 0)
  {
    target = context_ptr;
  }
  if ((GT_LOAD_P(u8, frame.slot_b0) + (-0xc)) != gen_arru8_00570fd0)
  {
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_b0) + (-4), 0xffffffff) < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_b0) + (-0xc), &frame.slot_c1);
      cursor = (void *) GT_LOAD_P(u8, frame.slot_9c);
    }
    else
    {
      cursor = (void *) GT_LOAD_P(u8, frame.slot_9c);
    }
  }
  if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((context_ptr = (void *) FUN_0035c804(cursor + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) context_ptr)) < 1)))
  {
    FUN_0038142c(cursor + (-0xc), &frame.slot_c2);
  }
  if (target == 0)
  {
    GT_STORE_P(frame.slot_90 , (void *) gen_arru8_00570fdc);
    FUN_00183a74(value2, &frame.slot_90);
    object_ptr = (void *) frame.slot_8c;
    GT_STORE_P(frame.slot_8c[0] , (void *) GT_LOAD_P(void, gen_ptr_00489f1c));
    GT_STORE_P(frame.slot_8c[1] , (void *) GT_LOAD_P(void, gen_ptr_00489f20));
    GT_STORE_P(frame.slot_8c[2] , (void *) GT_LOAD_P(void, gen_ptr_00489f24));
    GT_STORE_P(frame.slot_8c[3] , (void *) GT_LOAD_P(void, gen_ptr_00489f28));
    do
    {
      cursor = (void *) FUN_dcd8_00183a74(value2, &frame.slot_90);
      if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
        break;
      if (cursor == ((void *) ((__INTPTR_TYPE__) 0x7d)))
        goto label_1;
      cursor = (void *) FUN_00373bfc(GT_LOAD_P(u8, frame.slot_90));
      GT_STORE_P(object_ptr->ptr_0 , (void *) cursor);
      object_ptr = (void *) (&object_ptr->ptr_4);
    }
    while (((void *) (&frame.slot_8c[4])) != object_ptr);
    FUN_0018282c(value2, 1);
    label_1:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr4, value->ptr_c);

    scale_f = 0.0f;
    if (((-1) < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[0])))) && ((scale_f = 255.0f, ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[0]))) < 0x100)))
    {
      scale_f = (float) ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[0])));
    }
    ratio_f = 0.0f;
    if (((-1) < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[1])))) && ((ratio_f = 255.0f, ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[1]))) < 0x100)))
    {
      ratio_f = (float) ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[1])));
    }
    factor_f = 0.0f;
    if (((-1) < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[2])))) && ((factor_f = 255.0f, ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[2]))) < 0x100)))
    {
      factor_f = (float) ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[2])));
    }
    value_f = 0.0f;
    if (((-1) < ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[3])))) && ((value_f = 255.0f, ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[3]))) < 0x100)))
    {
      value_f = (float) ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[3])));
    }
    item_ptr->f32_10 = GenBitsF32(0xffffffffu);
    item_ptr->f32_0 = GenDivF(scale_f, 255.0f);
    item_ptr->f32_4 = GenDivF(ratio_f, 255.0f);
    item_ptr->f32_8 = GenDivF(factor_f, 255.0f);
    item_ptr->f32_c = GenDivF(value_f, 255.0f);
    work_ptr = (void *) (GT_LOAD_P(u8, frame.slot_90) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_90), gen_arru32_00570fd0))
    {
      FUN_0038142c(work_ptr, &frame.slot_c3);
    }
  }
  else
  {
    FUN_422e_00384f44(&frame.slot_a0, state_ptr);
    FUN_00381eb8(&frame.slot_b4, gen_str_004a5254, &frame.slot_c4);
    cursor = (void *) GT_LOAD_P(u8, frame.slot_a0);
    value_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_a0) + (-0xc))));
    frame.slot_98 = (u32) ((__UINTPTR_TYPE__) value_ptr);
    offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc)));
    data_ptr = &frame.slot_94;
    if (((u32) ((__UINTPTR_TYPE__) value_ptr)) <= offset)
    {
      data_ptr = &frame.slot_98;
    }
    frame.slot_94 = offset;
    context_ptr = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, frame.slot_a0), GT_LOAD_P(u8, frame.slot_b4), *data_ptr));
    target = ((u8 *) value_ptr) - offset;
    if (context_ptr != 0)
    {
      target = context_ptr;
    }
    if ((GT_LOAD_P(u8, frame.slot_b4) + (-0xc)) != gen_arru8_00570fd0)
    {
      if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_b4) + (-4), 0xffffffff) < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_b4) + (-0xc), &frame.slot_c5);
        cursor = (void *) GT_LOAD_P(u8, frame.slot_a0);
      }
      else
      {
        cursor = (void *) GT_LOAD_P(u8, frame.slot_a0);
      }
    }
    if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((context_ptr = (void *) FUN_0035c804(cursor + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) context_ptr)) < 1)))
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_c6);
    }
    if (target == 0)
    {
      GT_STORE_P(frame.slot_90 , (void *) gen_arru8_00570fdc);
      FUN_00183a74(value2, &frame.slot_90);
      object_ptr = (void *) frame.slot_8c;
      GT_STORE_P(frame.slot_8c[0] , (void *) GT_LOAD_P(void, gen_ptr_00489f0c));
      GT_STORE_P(frame.slot_8c[1] , (void *) GT_LOAD_P(void, gen_ptr_00489f10));
      GT_STORE_P(frame.slot_8c[2] , (void *) GT_LOAD_P(void, gen_ptr_00489f14));
      GT_STORE_P(frame.slot_8c[3] , (void *) GT_LOAD_P(void, gen_ptr_00489f18));
      do
      {
        cursor = (void *) FUN_dcd8_00183a74(value2, &frame.slot_90);
        if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
          break;
        if (cursor == ((void *) ((__INTPTR_TYPE__) 0x7d)))
        {
          object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr4, value->ptr_c);
          goto label_2;
        }
        call_result = FUN_00373bf4(GT_LOAD_P(u8, frame.slot_90));
        /* strtod-style double in v0:v1 → float in $f0; the slot keeps the float bits */
        cursor = (void *) ((__UINTPTR_TYPE__) gt_fpu_bits(FUN_0036dec8((s32) call_result, (s32) (((u64) call_result) >> 0x20))));
        GT_STORE_P(object_ptr->ptr_0 , (void *) cursor);
        object_ptr = (void *) (&object_ptr->ptr_4);
      }
      while (((void *) object_ptr) != ((void *) (&frame.slot_8c[4])));
      FUN_0018282c(value2, 1);
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr4, value->ptr_c);
      label_2:
      object_ptr->s32_10 = -1;

      GT_STORE_P(object_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[0]));
      GT_STORE_P(object_ptr->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[1]));
      GT_STORE_P(object_ptr->ptr_8 , (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[2]));
      GT_STORE_P(object_ptr->ptr_c , (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr, frame.slot_8c[3]));
      work_ptr = (void *) (GT_LOAD_P(u8, frame.slot_90) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_90), gen_arru32_00570fd0))
      {
        FUN_0038142c(work_ptr, &frame.slot_c7);
      }
    }
    else
    {
      FUN_422e_00384f44(&frame.slot_a4, state_ptr);
      FUN_00381eb8(&frame.slot_b8, gen_str_004a525c, &frame.slot_c8);
      cursor = (void *) GT_LOAD_P(u8, frame.slot_a4);
      value_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_a4) + (-0xc))));
      frame.slot_94 = (u32) ((__UINTPTR_TYPE__) value_ptr);
      offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_b8) + (-0xc)));
      data_ptr = &frame.slot_98;
      if (((u32) ((__UINTPTR_TYPE__) value_ptr)) <= offset)
      {
        data_ptr = &frame.slot_94;
      }
      frame.slot_98 = offset;
      context_ptr = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, frame.slot_a4), GT_LOAD_P(u8, frame.slot_b8), *data_ptr));
      target = ((u8 *) value_ptr) - offset;
      if (context_ptr != 0)
      {
        target = context_ptr;
      }
      if ((GT_LOAD_P(u8, frame.slot_b8) + (-0xc)) != gen_arru8_00570fd0)
      {
        if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_b8) + (-4), 0xffffffff) < 1)
        {
          FUN_0038142c(GT_LOAD_P(u8, frame.slot_b8) + (-0xc), &frame.slot_c9);
          cursor = (void *) GT_LOAD_P(u8, frame.slot_a4);
        }
        else
        {
          cursor = (void *) GT_LOAD_P(u8, frame.slot_a4);
        }
      }
      if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((context_ptr = (void *) FUN_0035c804(cursor + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) context_ptr)) < 1)))
      {
        FUN_0038142c(cursor + (-0xc), &frame.slot_ca);
      }
      if (target == 0)
      {
        GT_STORE_P(frame.slot_90 , (void *) gen_arru8_00570fdc);
        FUN_00183a74(value2, &frame.slot_90);
        cursor = (void *) FUN_dcd8_00183a74(value2, &frame.slot_90);
        if (cursor == ((void *) ((__INTPTR_TYPE__) 0x102)))
        {
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr4, value->ptr_c);
          FUN_002070cc(frame.slot_50, &frame.slot_90);
          if (((void *) node_ptr) != frame.slot_50)
          {
            FUN_6c6e_001601c4(node_ptr, frame.slot_50);
            node_ptr->u32_10 = frame.slot_40;
          }
        }
        FUN_0018282c(value2, 1);
        work_ptr = (void *) (GT_LOAD_P(u8, frame.slot_90) + (-0xc));
        if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_90), gen_arru32_00570fd0))
        {
          FUN_0038142c(work_ptr, &frame.slot_cb);
        }
      }
      else
      {
        FUN_422e_00384f44(&frame.slot_a8, state_ptr);
        FUN_00381eb8(&frame.slot_bc, gen_str_004a5268, &frame.slot_cc);
        cursor = (void *) GT_LOAD_P(u8, frame.slot_a8);
        value_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc))));
        frame.slot_98 = (u32) ((__UINTPTR_TYPE__) value_ptr);
        offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_bc) + (-0xc)));
        data_ptr = &frame.slot_94;
        if (((u32) ((__UINTPTR_TYPE__) value_ptr)) <= offset)
        {
          data_ptr = &frame.slot_98;
        }
        frame.slot_94 = offset;
        target = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, frame.slot_a8), GT_LOAD_P(u8, frame.slot_bc), *data_ptr));
        state_ptr = ((u8 *) value_ptr) - offset;
        if (target != 0)
        {
          state_ptr = target;
        }
        if ((GT_LOAD_P(u8, frame.slot_bc) + (-0xc)) != gen_arru8_00570fd0)
        {
          if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_bc) + (-4), 0xffffffff) < 1)
          {
            FUN_0038142c(GT_LOAD_P(u8, frame.slot_bc) + (-0xc), &frame.slot_cd);
            cursor = (void *) GT_LOAD_P(u8, frame.slot_a8);
          }
          else
          {
            cursor = (void *) GT_LOAD_P(u8, frame.slot_a8);
          }
        }
        if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((target = (void *) FUN_0035c804(cursor + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) target)) < 1)))
        {
          FUN_0038142c(cursor + (-0xc), &frame.slot_ce);
        }
        if (state_ptr == 0)
        {
          GT_STORE_P(frame.slot_90 , (void *) gen_arru8_00570fdc);
          FUN_00183a74(value2, &frame.slot_90);
          cursor = (void *) FUN_dcd8_00183a74(value2, &frame.slot_90);
          if (cursor == ((void *) ((__INTPTR_TYPE__) 0x101)))
          {
            node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b08_00_00207264_ptr4, value->ptr_c);
            result = FUN_73c9_00373bfc(GT_LOAD_P(u8, frame.slot_90));
            FUN_001f5ed4(&frame.slot_ac, result);
            FUN_002070cc(frame.slot_70, &frame.slot_ac);
            if (((void *) node_ptr) != frame.slot_70)
            {
              FUN_6c6e_001601c4(node_ptr, frame.slot_70);
              node_ptr->u32_10 = frame.slot_60;
            }
            if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_ac), gen_arru8_00570fd0))
            {
              FUN_0038142c(GT_LOAD_P(u8, frame.slot_ac) + (-0xc), &frame.slot_cf);
            }
          }
          FUN_0018282c(value2, 1);
          work_ptr = (void *) (GT_LOAD_P(u8, frame.slot_90) + (-0xc));
          if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_90), gen_arru32_00570fd0))
          {
            FUN_0038142c(work_ptr, &frame.slot_d0);
          }
        }
      }
    }
  }
  return;
}
