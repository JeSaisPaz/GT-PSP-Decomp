/* GT PSP EBOOT 0x001e61c0 - leaf helper */
#include "p2r9g_b07_00.h"
void fn_str_mscriptevent_001e61c0(Arg0Object_8ba52a *value, Arg1Object_4a082b *value2)
{
  Frame_001e61c0 frame;
  LocalView_p2r9g_b07_00_001e61c0_tmp *object_ptr;
  LocalView_p2r9g_b07_00_001e61c0_tmp2 *item_ptr;
  s32 offset;
  void *cursor;
  void *scan_ptr;
  u8 *aux_ptr;
  LocalView_p2r9g_b07_00_001e61c0_tmp6 *node_ptr;
  u32 *temp_ptr;
  float value_f;
  s32 cell;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  float offset_f;
  float limit_f;
  float range_f;
  float amount_f;
  if (value->u8_1dc != '\0')
  {
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_1c0);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4);
    value->u8_1dc = 0;
    if (((s32) (__INTPTR_TYPE__) ((void *) node_ptr)) <= ((s32) (__INTPTR_TYPE__) ((void *) item_ptr)))
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
      scan_ptr = (void *) GT_LOAD_P(u8, value->ptr_1b8);
      while (1)
      {
        if (((s32) (__INTPTR_TYPE__) scan_ptr) <= ((s32) (__INTPTR_TYPE__) ((void *) object_ptr)))
        {
          do
          {
            cell = FUN_001e0de0(value, scan_ptr, node_ptr);
            FUN_001e35ac(value, cell, 0);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
            scan_ptr = ((u8 *) scan_ptr) + 1;
          }
          while (((s32) (__INTPTR_TYPE__) scan_ptr) <= ((s32) (__INTPTR_TYPE__) ((void *) object_ptr)));
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4);
        }
        node_ptr = ((void *) node_ptr) + 1;
        if (((s32) (__INTPTR_TYPE__) ((void *) item_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) node_ptr)))
          break;
        scan_ptr = (void *) GT_LOAD_P(u8, value->ptr_1b8);
      }

    }
    GT_STORE_P(value->ptr_1bc , (LocalView_p2r9g_b07_00_001e61c0_tmp *) ((__INTPTR_TYPE__) 0xffffffff));
    GT_STORE_P(value->ptr_1c4 , (LocalView_p2r9g_b07_00_001e61c0_tmp2 *) ((__INTPTR_TYPE__) 0xffffffff));
    GT_STORE_P(value->ptr_1b8 , 0);
    GT_STORE_P(value->ptr_1c0 , 0);
  }
  if (value->s32_1a8 < 0)
  {
    if (value->s32_1a8 == (-1))
    {
      value_f = FUN_001e1724(value);
      value->f32_194 = value_f;
      value_f = FUN_001e15e4(value);
      item_ptr = (void *) GT_LOAD_P(void, value->voidptr_19c);
      value->f32_198 = value_f;
      if ((-1) < ((s32) ((__UINTPTR_TYPE__) item_ptr)))
      {
        node_ptr = (void *) FUN_001e1814(value, item_ptr);
        GT_STORE_P(node_ptr->ptr_18 , (u8 *) ((__INTPTR_TYPE__) gt_fpu_bits(GenMulF(value->f32_160, value->f32_138))));
        item_ptr = (void *) FUN_001e1814(value, item_ptr);
        item_ptr->f32_1c = GenMulF(value->f32_164, value->f32_13c);
      }
      goto label_1;
    }
  }
  else
  {
    FUN_1eba_001e3c4c(value, *((u32 *) (((u8 *) value) + 0x1a8)));
    value_f = FUN_001e1724(value);
    value->f32_194 = value_f;
    value_f = FUN_001e15e4(value);
    item_ptr = (void *) GT_LOAD_P(void, value->voidptr_19c);
    value->f32_198 = value_f;
    if ((-1) < ((s32) ((__UINTPTR_TYPE__) item_ptr)))
    {
      node_ptr = (void *) FUN_001e1814(value, item_ptr);
      GT_STORE_P(node_ptr->ptr_18 , (u8 *) ((__INTPTR_TYPE__) gt_fpu_bits(GenMulF(value->f32_160, value->f32_138))));
      item_ptr = (void *) FUN_001e1814(value, item_ptr);
      item_ptr->f32_1c = GenMulF(value->f32_164, value->f32_13c);
    }
    label_1:
    value->u32_1a8 = 0xfffffffe;

  }
  level_f = value->f32_134;
  scale_f = (float) FUN_001a4e94(value2);
  amount_f = GenMulF(level_f, scale_f);
  if (value->s32_19c < 0)
    goto label_2;
  range_f = GenAddF(value->f32_160, gt_fpu_cvt_s_w((s32) value->s16_128));
  offset_f = GenAddF(value->f32_164, gt_fpu_cvt_s_w((s32) value->s16_12a));
  FUN_fix27afc8_001969e4(value, &frame.slot_80, &frame.slot_7c, &frame.slot_78, &frame.slot_74);
  scale_f = (float) FUN_001e16d4(value);
  ratio_f = (float) FUN_001e156c(value);
  factor_f = (float) FUN_001e1724(value);
  time_f = value->f32_194;
  if (factor_f != time_f)
  {
    if (scale_f < GenSubF(time_f, factor_f))
    {
      value->f32_194 = GenAddF(scale_f, factor_f);
    }
    else
      if (GenSubF(time_f, factor_f) < GenNegF(scale_f))
    {
      value->f32_194 = GenSubF(factor_f, scale_f);
    }
    else
    {
      value_f = FUN_001e1b5c(factor_f, time_f, value->f32_160, amount_f, value);
      value->f32_194 = value_f;
    }
  }
  item_ptr = (void *) FUN_00190810(value);
  if (item_ptr != 0)
  {
    FUN_0020a918(GenNegF(value->f32_194), scale_f, ratio_f, value->f32_160, item_ptr);
  }
  GT_STORE_P(value->ptr_1c8 , (void *) GT_LOAD_P(u8, value->ptr_1b8));
  GT_STORE_P(value->ptr_1cc , (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc));
  if (ratio_f < scale_f)
  {
    GT_STORE_P(value->ptr_1b8 , 0);
    GT_STORE_P(value->ptr_1bc , (LocalView_p2r9g_b07_00_001e61c0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154)) + (-1)));
  }
  else
  {
    item_ptr = (void *) FUN_001e0ea0(value);
    factor_f = GenAddF(GenMulF(range_f, (float) ((__INTPTR_TYPE__) item_ptr)), value->f32_160);
    ratio_f = GenSubF(GenNegF(value->f32_194), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_80)));
    scale_f = GenAddF(GenSubF(scale_f, value->f32_194), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_7c)));
    if (factor_f < ratio_f)
    {
      GT_STORE_P(value->ptr_1b8 , (void *) (((u8 *) (((void *) item_ptr) + gt_fpu_trunc_w(GenDivF(GenSubF(ratio_f, factor_f), range_f)))) + 1));
    }
    else
    {
      GT_STORE_P(value->ptr_1b8 , (u8 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(GenDivF(ratio_f, range_f))));
    }
    if (factor_f < scale_f)
    {
      scale_f = GenDivF(GenSubF(scale_f, factor_f), range_f);
      item_ptr = (void *) FUN_001e0ea0(value);
      GT_STORE_P(value->ptr_1bc , (void *) (((u8 *) (((void *) item_ptr) + gt_fpu_trunc_w(scale_f))) + 1));
    }
    else
    {
      GT_STORE_P(value->ptr_1bc , (LocalView_p2r9g_b07_00_001e61c0_tmp *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(GenDivF(scale_f, range_f))));
    }
    if (((s32) ((__UINTPTR_TYPE__) GT_LOAD_P(u8, value->ptr_1b8))) < 0)
    {
      GT_STORE_P(value->ptr_1b8 , 0);
    }
    if (((s32) (__INTPTR_TYPE__) ((void *) ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154)))) <= ((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc))))
    {
      GT_STORE_P(value->ptr_1bc , (LocalView_p2r9g_b07_00_001e61c0_tmp *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154)) + (-1)));
    }
  }
  scale_f = (float) FUN_001e0e3c(value);
  ratio_f = (float) FUN_001e15a8(value);
  factor_f = (float) FUN_001e15e4(value);
  time_f = value->f32_198;
  if (factor_f != time_f)
  {
    if (scale_f < GenSubF(time_f, factor_f))
    {
      value->f32_198 = GenAddF(scale_f, factor_f);
    }
    else
      if (GenSubF(time_f, factor_f) < GenNegF(scale_f))
    {
      value->f32_198 = GenSubF(factor_f, scale_f);
    }
    else
    {
      value_f = FUN_001e1b5c(factor_f, time_f, value->f32_164, amount_f, value);
      value->f32_198 = value_f;
    }
  }
  item_ptr = (void *) FUN_001908a8(value);
  if (item_ptr != 0)
  {
    FUN_0020a918(GenNegF(value->f32_198), scale_f, ratio_f, value->f32_164, item_ptr);
  }
  GT_STORE_P(value->ptr_1d0 , (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_1c0));
  GT_STORE_P(value->ptr_1d4 , (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4));
  if (ratio_f < scale_f)
  {
    ratio_f = value->f32_198;
    item_ptr = (LocalView_p2r9g_b07_00_001e61c0_tmp2 *) (((u8 *) GT_LOAD_P(void, value->voidptr_158)) + (-1));
    node_ptr = 0;
    GT_STORE_P(value->ptr_1c0 , 0);
    GT_STORE_P(value->ptr_1c4 , (void *) item_ptr);
  }
  else
  {
    item_ptr = (void *) FUN_001e0ec8(value);
    ratio_f = value->f32_198;
    factor_f = GenSubF(GenNegF(ratio_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_78)));
    time_f = GenAddF(GenMulF(offset_f, (float) ((__INTPTR_TYPE__) item_ptr)), value->f32_164);
    scale_f = GenAddF(GenSubF(scale_f, ratio_f), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_74)));
    if (time_f < factor_f)
    {
      GT_STORE_P(value->ptr_1c0 , (void *) (((u8 *) (((void *) item_ptr) + gt_fpu_trunc_w(GenDivF(GenSubF(factor_f, time_f), offset_f)))) + 1));
    }
    else
    {
      GT_STORE_P(value->ptr_1c0 , (LocalView_p2r9g_b07_00_001e61c0_tmp6 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(GenDivF(factor_f, offset_f))));
    }
    if (time_f < scale_f)
    {
      item_ptr = (void *) FUN_001e0ec8(value);
      GT_STORE_P(value->ptr_1c4 , (void *) (((u8 *) (((void *) item_ptr) + gt_fpu_trunc_w(GenDivF(GenSubF(scale_f, time_f), offset_f)))) + 1));
    }
    else
    {
      GT_STORE_P(value->ptr_1c4 , (LocalView_p2r9g_b07_00_001e61c0_tmp2 *) ((__INTPTR_TYPE__) gt_fpu_trunc_w(GenDivF(scale_f, offset_f))));
    }
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_1c0);
    if (((s32) ((__UINTPTR_TYPE__) node_ptr)) < 0)
    {
      GT_STORE_P(value->ptr_1c0 , 0);
      node_ptr = 0;
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_158);
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_158);
    }
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4);
    if (((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) <= ((s32) (__INTPTR_TYPE__) ((void *) item_ptr)))
    {
      item_ptr = ((void *) object_ptr) + (-1);
      GT_STORE_P(value->ptr_1c4 , (void *) item_ptr);
    }
  }
  scale_f = GenAddF(GenAddF(ratio_f, GenMulF(offset_f, (float) ((__INTPTR_TYPE__) node_ptr))), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_78)));
  if (((s32) (__INTPTR_TYPE__) ((void *) node_ptr)) <= ((s32) (__INTPTR_TYPE__) ((void *) item_ptr)))
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
    ratio_f = value->f32_164;
    do
    {
      scan_ptr = (void *) GT_LOAD_P(u8, value->ptr_1b8);
      factor_f = GenAddF(GenAddF(value->f32_194, GenMulF(range_f, (float) ((__INTPTR_TYPE__) scan_ptr))), gt_fpu_cvt_s_w((s32) gt_fpu_bits(frame.slot_80)));
      if (((s32) (__INTPTR_TYPE__) scan_ptr) <= ((s32) (__INTPTR_TYPE__) ((void *) object_ptr)))
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154);
        while (1)
        {
          if ((((s32) (__INTPTR_TYPE__) scan_ptr) < ((s32) (__INTPTR_TYPE__) ((void *) item_ptr))) && (((s32) (__INTPTR_TYPE__) ((void *) node_ptr)) < ((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_158))))
          {
            item_ptr = (void *) FUN_6b0e_001e0de0(value, scan_ptr, node_ptr);
            limit_f = value->f32_160;
            time_f = limit_f;
            offset_f = ratio_f;
            if (((void *) item_ptr) == GT_LOAD_P(void, value->voidptr_19c))
            {
              time_f = GenMulF(limit_f, value->f32_138);
              offset_f = GenMulF(ratio_f, value->f32_13c);
            }
            weight_f = (float) FUN_001e43a4(value, scan_ptr, node_ptr);
            delta_f = (float) FUN_001e4340(value, scan_ptr, node_ptr);
            if (weight_f <= 0.0f)
            {
              weight_f = limit_f;
            }
            if (delta_f <= 0.0f)
            {
              delta_f = ratio_f;
            }
            ratio_f = factor_f;
            rate_f = scale_f;
            if (time_f != weight_f)
            {
              weight_f = (float) FUN_001e1b5c(time_f, weight_f, GenSubF(time_f, limit_f), amount_f, value);
              ratio_f = GenAddF(factor_f, GenMulF(GenSubF(weight_f, value->f32_160), -0.5f));
              rate_f = scale_f;
            }
            scale_f = rate_f;
            if (offset_f != delta_f)
            {
              delta_f = (float) FUN_001e1b5c(offset_f, delta_f, GenSubF(offset_f, value->f32_164), amount_f, value);
              rate_f = GenAddF(scale_f, GenMulF(GenSubF(delta_f, value->f32_164), -0.5f));
            }
            if (((void *) item_ptr) == GT_LOAD_P(void, value->voidptr_19c))
            {
              ratio_f = GenAddF(factor_f, GenMulF(GenSubF(weight_f, value->f32_160), -0.5f));
              rate_f = GenAddF(scale_f, GenMulF(GenSubF(delta_f, value->f32_164), -0.5f));
            }
            FUN_001e42bc(ratio_f, rate_f, value, scan_ptr, node_ptr);
            FUN_001e4238(weight_f, delta_f, value, scan_ptr, node_ptr);
            factor_f = GenAddF(GenAddF(factor_f, value->f32_160), gt_fpu_cvt_s_w((s32) value->s16_128));
            if (value->s32_1a4 < 0)
            {
              FUN_001e2d0c(value, item_ptr, 0);
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
              ratio_f = value->f32_164;
            }
            else
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
              ratio_f = value->f32_164;
            }
          }
          scan_ptr = ((u8 *) scan_ptr) + 1;
          if (((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) < ((s32) (__INTPTR_TYPE__) scan_ptr))
            break;
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154);
        }

        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4);
      }
      node_ptr = (LocalView_p2r9g_b07_00_001e61c0_tmp6 *) (((u8 *) node_ptr) + 1);
      scale_f = GenAddF(GenAddF(scale_f, ratio_f), gt_fpu_cvt_s_w((s32) value->s16_12a));
    }
    while (((s32) (__INTPTR_TYPE__) ((void *) node_ptr)) <= ((s32) (__INTPTR_TYPE__) ((void *) item_ptr)));
  }
  if (value->s32_1a4 < 0)
  {
    FUN_2d65_001e2d0c(value, value->u32_19c, value->u32_150 & 1);
  }
  thunk_FUN_00257ab8(&frame.slot_70, gen_arrs32_004f2ed8);
  thunk_FUN_00257ab8(&frame.slot_6c, gen_arrs32_004f2ed8);
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_1c0);
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4);
  if (((s32) (__INTPTR_TYPE__) ((void *) item_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) node_ptr)))
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1d0);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
    scan_ptr = (void *) GT_LOAD_P(u8, value->ptr_1b8);
    while (1)
    {
      if (((s32) (__INTPTR_TYPE__) scan_ptr) <= ((s32) (__INTPTR_TYPE__) ((void *) object_ptr)))
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154);
        while (1)
        {
          if ((((s32) (__INTPTR_TYPE__) scan_ptr) < ((s32) (__INTPTR_TYPE__) ((void *) item_ptr))) && (((s32) (__INTPTR_TYPE__) ((void *) node_ptr)) < ((s32) (__INTPTR_TYPE__) GT_LOAD_P(void, value->voidptr_158))))
          {
            cell = FUN_e505_001e0de0(value, scan_ptr, node_ptr);
            if ((((s32) (__INTPTR_TYPE__) ((void *) scan_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1c8)))) || (((((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1cc))) < ((s32) (__INTPTR_TYPE__) scan_ptr)) || (((s32) (__INTPTR_TYPE__) ((void *) ((void *) node_ptr))) < ((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1d0))))) || (((s32) (__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1d4)) < ((s32) (__INTPTR_TYPE__) node_ptr))))
            {
              item_ptr = (void *) FUN_001e3700(value, cell);
              if (item_ptr == 0)
              {
                FUN_17ad_001e35ac(value, cell, 1);
                FUN_001e3020(value, cell, 0);
                item_ptr = (void *) FUN_001e3520(value, cell);
                if (item_ptr == 0)
                {
                  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
                }
                else
                {
                  item_ptr = (void *) FUN_001e3340(value, cell);
                  if (item_ptr == 0)
                  {
                    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
                  }
                  else
                  {
                    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70);
                    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70) == 0)
                    {
                      FUN_00294a70(&frame.slot_8c);
                      FUN_70d5_00257ad8(&frame.slot_70, frame.slot_8c);
                      FUN_002579ec(&frame.slot_8c);
                      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70);
                      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70) == 0)
                      {
                        FUN_00257b7c(gen_str_004a3c84);
                      }
                    }
                    FUN_3825_00281b1c(frame.slot_90, cell);
                    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, item_ptr->ptr_18);
                    if (((void *) object_ptr) == GT_LOAD_P(void, item_ptr->voidptr_1c))
                    {
                      fn_str_vector_m_insert_aux_b23f_0038603c((LocalView_p2r9g_b07_00_001e61c0_tmp2 *) (((u8 *) item_ptr) + 0x14), object_ptr, frame.slot_90);
                    }
                    else
                    {
                      cursor = 0;
                      if (object_ptr != 0)
                      {
                        thunk_FUN_6c6e_00272abc(object_ptr, frame.slot_90);
                        cursor = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, item_ptr->ptr_18);
                      }
                      GT_STORE_P(item_ptr->ptr_18 , (void *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) cursor)) + 4)));
                    }
                    FUN_002579ec(frame.slot_90);
                    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
                  }
                }
              }
              else
              {
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
              }
            }
            else
            {
              item_ptr = (void *) FUN_001e316c(value, cell);
              if (((u32) ((__UINTPTR_TYPE__) item_ptr)) < 1)
              {
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
              }
              else
              {
                if (((__UINTPTR_TYPE__) (((void *) item_ptr) + (-1))) == 0)
                {
                  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, frame.slot_6c);
                  if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, frame.slot_6c) == 0)
                  {
                    FUN_3825_00294a70(&frame.slot_84, cell);
                    FUN_70d5_00257ad8(&frame.slot_6c, frame.slot_84);
                    FUN_002579ec(&frame.slot_84);
                    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, frame.slot_6c);
                    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, frame.slot_6c) == 0)
                    {
                      FUN_00257b7c(gen_str_004a3c84);
                    }
                  }
                  FUN_3825_00281b1c(frame.slot_88, cell);
                  cursor = (void *) GT_LOAD_P(void, object_ptr->voidptr_18);
                  if (cursor == GT_LOAD_P(void, object_ptr->voidptr_1c))
                  {
                    fn_str_vector_m_insert_aux_0038603c(((void *) object_ptr) + 0x14, cursor, frame.slot_88);
                  }
                  else
                  {
                    offset = 0;
                    if (cursor != 0)
                    {
                      thunk_FUN_03b0_00257a78(cursor, frame.slot_88);
                      offset = object_ptr->s32_18;
                    }
                    object_ptr->s32_18 = offset + 4;
                  }
                  FUN_002579ec(frame.slot_88);
                }
                FUN_3890_001e3020(value, cell, ((void *) (((u8 *) item_ptr) + (-1))));
                object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc);
              }
            }
          }
          scan_ptr = scan_ptr + 1;
          if (((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) < ((s32) (__INTPTR_TYPE__) scan_ptr))
            break;
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154);
        }

        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4);
      }
      node_ptr = (void *) (((u8 *) node_ptr) + 1);
      if (((s32) (__INTPTR_TYPE__) ((void *) item_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) node_ptr)))
        break;
      scan_ptr = (void *) GT_LOAD_P(u8, value->ptr_1b8);
    }

    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1d0);
  }
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1d4);
  if (((s32) (__INTPTR_TYPE__) ((void *) node_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) item_ptr)))
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_188);
  }
  else
  {
    scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1cc);
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1c8);
    while (1)
    {
      if (((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) <= ((s32) (__INTPTR_TYPE__) scan_ptr))
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154);
        while (1)
        {
          if (((((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) node_ptr))) && (((s32) (__INTPTR_TYPE__) ((void *) ((void *) item_ptr))) < ((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(void, value->voidptr_158))))) && (((cell = FUN_e505_001e0de0(value, object_ptr, item_ptr), (((s32) (__INTPTR_TYPE__) ((void *) object_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(u8, value->ptr_1b8)))) || ((((s32) (__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1bc)) < ((s32) (__INTPTR_TYPE__) object_ptr)) || (((s32) (__INTPTR_TYPE__) ((void *) item_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_1c0))))))) || (((s32) (__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1c4)) < ((s32) (__INTPTR_TYPE__) item_ptr))))
          {
            node_ptr = (void *) FUN_001e3700(value, cell);
            if (node_ptr == 0)
            {
              scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1cc);
            }
            else
            {
              FUN_17ad_001e35ac(value, cell, 0);
              FUN_001e3020(value, cell, 0);
              node_ptr = (void *) FUN_001e3520(value, cell);
              if (node_ptr == 0)
              {
                scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1cc);
              }
              else
              {
                node_ptr = (void *) FUN_001e3340(value, cell);
                if (node_ptr == 0)
                {
                  scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1cc);
                }
                else
                {
                  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70);
                  if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70) == 0)
                  {
                    FUN_00294a70(&frame.slot_94);
                    FUN_70d5_00257ad8(&frame.slot_70, frame.slot_94);
                    FUN_002579ec(&frame.slot_94);
                    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70);
                    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70) == 0)
                    {
                      FUN_00257b7c(gen_str_004a3c84);
                    }
                  }
                  FUN_3825_00281b1c(frame.slot_98, cell);
                  scan_ptr = (void *) GT_LOAD_P(u8, node_ptr->ptr_18);
                  if (scan_ptr == GT_LOAD_P(void, node_ptr->voidptr_1c))
                  {
                    fn_str_vector_m_insert_aux_0038603c(((void *) node_ptr) + 0x14, scan_ptr, frame.slot_98);
                  }
                  else
                  {
                    cursor = 0;
                    if (scan_ptr != 0)
                    {
                      thunk_FUN_03b0_00257a78(scan_ptr, frame.slot_98);
                      cursor = (void *) GT_LOAD_P(u8, node_ptr->ptr_18);
                    }
                    GT_STORE_P(node_ptr->ptr_18 , (void *) (cursor + 4));
                  }
                  FUN_002579ec(frame.slot_98);
                  scan_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1cc);
                }
              }
            }
          }
          object_ptr = (void *) (((u8 *) object_ptr) + 1);
          if (((s32) (__INTPTR_TYPE__) scan_ptr) < ((s32) (__INTPTR_TYPE__) ((void *) object_ptr)))
            break;
          node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, value->ptr_154);
        }

        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_1d4);
      }
      item_ptr = (void *) (((u8 *) item_ptr) + 1);
      if (((s32) (__INTPTR_TYPE__) ((void *) node_ptr)) < ((s32) (__INTPTR_TYPE__) ((void *) item_ptr)))
        break;
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, value->ptr_1c8);
    }

    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_188);
  }
  if (item_ptr == 0)
  {
    label_3:
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_184);

  }
  else
  {
    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70) != 0)
    {
      FUN_00294c1c(&frame.slot_68, 1);
      if (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_68)->voidptr_14) != (&frame.slot_70))
      {
        FUN_b3b3_00257ad8(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_68)->voidptr_14), GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp6, frame.slot_70));
      }
      FUN_0019897c(&frame.slot_64, value2, value, ((Arg0Object_8ba52a *) ((void *) value + 0x188)), &frame.slot_68);
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_64);
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_64) == 0)
      {
        FUN_00257b7c(gen_str_004a3c8c);
      }
      GT_STORE_P(item_ptr->ptr_18 , (LocalView_p2r9g_b07_00_001e61c0_tmp *) ((__INTPTR_TYPE__) 10));
      FUN_0017383c(value2->u32_14, &frame.slot_64);
      FUN_002579ec(&frame.slot_64);
      FUN_002579ec(&frame.slot_68);
      goto label_3;
    }
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, value->ptr_184);
  }
  if ((item_ptr != 0) && (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, frame.slot_6c) != 0))
  {
    FUN_00294c1c(&frame.slot_64, 1);
    if (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_64)->voidptr_14) != (&frame.slot_6c))
    {
      FUN_b3b3_00257ad8(GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_64)->voidptr_14), GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp, frame.slot_6c));
    }
    FUN_0019897c(&frame.slot_68, value2, value, ((Arg0Object_8ba52a *) ((void *) value + 0x184)), &frame.slot_64);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_68);
    if (GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_68) == 0)
    {
      FUN_00257b7c(gen_str_004a3c8c);
    }
    GT_STORE_P(item_ptr->ptr_18 , (LocalView_p2r9g_b07_00_001e61c0_tmp *) ((__INTPTR_TYPE__) 0x14));
    FUN_0017383c(value2->u32_14, &frame.slot_68);
    FUN_002579ec(&frame.slot_68);
    FUN_002579ec(&frame.slot_64);
  }
  FUN_002579ec(&frame.slot_6c);
  FUN_002579ec(&frame.slot_70);
  label_2:
  if (((value->s32_18c != 0) && ((-1) < value->s32_19c)) && (value->s32_19c != value->s32_1a0))
  {
    FUN_00294c1c(&frame.slot_68, 2);
    temp_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_68)->voidptr_14);
    FUN_70d5_00281b1c(&frame.slot_9c, value->u32_19c);
    if (temp_ptr != (&frame.slot_9c))
    {
      FUN_70d5_00257ad8(temp_ptr, frame.slot_9c);
    }
    FUN_002579ec(&frame.slot_9c);
    aux_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b07_00_001e61c0_tmp2, frame.slot_68)->voidptr_14) + 4;
    FUN_70d5_00281b1c(&frame.slot_a0, value->u32_1a0);
    if (((void *) aux_ptr) != (&frame.slot_a0))
    {
      FUN_70d5_00257ad8(aux_ptr, frame.slot_a0);
    }
    FUN_002579ec(&frame.slot_a0);
    value->u32_1a0 = value->u32_19c;
    FUN_0019897c(&frame.slot_64, value2, value, ((Arg0Object_8ba52a *) ((void *) value + 0x18c)), &frame.slot_68);
    FUN_0017383c(value2->u32_14, &frame.slot_64);
    FUN_002579ec(&frame.slot_64);
    FUN_002579ec(&frame.slot_68);
  }

  return;
}
