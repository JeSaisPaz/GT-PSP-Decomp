/* GT PSP EBOOT 0x00160b48 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_00160b48(u32 value, s32 value2, Arg2Object_e5ea77 *object3)
{
  Frame_00160b48 frame;
  s32 state;
  void *cursor;
  LocalView_p2r9g_b05_00_00160b48_tmp3 *object_ptr;
  s32 status;
  LocalView_p2r9g_b05_00_00160b48_obj8 *item_ptr;
  u32 *aux_ptr;
  LocalView_p2r9g_b05_00_00160b48_ptr3 *node_ptr;
  float *temp_ptr;
  s32 offset;
  s32 delta;
  float value_f;
  float scale_f;
  Vtable_00160b48_tmp4 *record_ptr;
  Vtable_00160b48_tmp3 *owner_ptr;
  Vtable_00160b48_ptr *target_ptr;
  (void) value;
  if (value2 == 1)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, object3->ptr_0);
    GT_STORE_P(frame.slot_50 , (void *) object3);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049e30c);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0);
    }
    state = GT_LOAD_FN(Vcall_00160b48_1, GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0)->ptr_7c)(item_ptr);
    FUN_001f73a4(state);
    if (0 < state)
    {
      delta = 0;
      do
      {
        item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_50)->voidptr_0);
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_0049e30c);
          cursor = 0;
        }
        target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) item_ptr)[0]);
        GT_LOAD_FN(Vcall_00160b48_2, target_ptr->ptr_84)(&frame.slot_c8, item_ptr, delta);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8);
        if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8) == 0)
        {
          FUN_00257b7c(gen_str_0049e30c);
          cursor = 0;
        }
        target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8))[0]);
        GT_LOAD_FN(Vcall_00160b48_2, target_ptr->ptr_84)(&frame.slot_cc, item_ptr, 0);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_cc);
        if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_cc) == 0)
        {
          FUN_00257b7c(gen_str_0049e30c);
          cursor = 0;
        }
        target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_cc))[0]);
        GT_LOAD_FN(Vcall_00160b48_4, target_ptr->ptr_c)(&frame.slot_c4, item_ptr);
        FUN_002579ec(&frame.slot_cc);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8);
        if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8) == 0)
        {
          FUN_00257b7c(gen_str_0049e30c);
          cursor = 0;
        }
        target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8))[0]);
        GT_LOAD_FN(Vcall_00160b48_2, target_ptr->ptr_84)(&frame.slot_d0, item_ptr, 1);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d0);
        if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d0) == 0)
        {
          FUN_00257b7c(gen_str_0049e30c);
          cursor = 0;
        }
        target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d0))[0]);
        cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00160b48_3, target_ptr->ptr_78)(item_ptr));
        FUN_002579ec(&frame.slot_d0);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8);
        if (cursor == 0)
        {
          frame.slot_60 = 0xffffffff;
          frame.slot_64 = 1.0f;
          frame.slot_68 = 1.0f;
          frame.slot_6c = 1.0f;
          frame.slot_70 = 1.0f;
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
          }
          GT_LOAD_FN(Vcall_00160b48_2, GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0)->ptr_84)(&frame.slot_d4, item_ptr, 1);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d4);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d4) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
            cursor = 0;
          }
          target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d4))[0]);
          cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00160b48_3, target_ptr->ptr_3c)(item_ptr));
          frame.slot_70 = 0.0f;
          if (((s32) ((__UINTPTR_TYPE__) cursor)) < 0)
          {
            label_1:
            frame.slot_70 = GenDivF(frame.slot_70, 255.0f);

          }
          else
          {
            if (((s32) (__INTPTR_TYPE__) cursor) < 0x100)
            {
              frame.slot_70 = (float) ((__INTPTR_TYPE__) cursor);
              goto label_1;
            }
            frame.slot_70 = 1.0f;
          }
          FUN_002579ec(&frame.slot_d4);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
            cursor = 0;
          }
          target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8))[0]);
          GT_LOAD_FN(Vcall_00160b48_2, target_ptr->ptr_84)(&frame.slot_d8, item_ptr, 2);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d8);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d8) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
            cursor = 0;
          }
          target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_d8))[0]);
          cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00160b48_3, target_ptr->ptr_3c)(item_ptr));
          frame.slot_6c = 0.0f;
          if (((s32) ((__UINTPTR_TYPE__) cursor)) < 0)
          {
            label_2:
            frame.slot_6c = GenDivF(frame.slot_6c, 255.0f);

          }
          else
          {
            if (((s32) (__INTPTR_TYPE__) cursor) < 0x100)
            {
              frame.slot_6c = (float) ((__INTPTR_TYPE__) cursor);
              goto label_2;
            }
            frame.slot_6c = 1.0f;
          }
          FUN_002579ec(&frame.slot_d8);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
            cursor = 0;
          }
          target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8))[0]);
          GT_LOAD_FN(Vcall_00160b48_2, target_ptr->ptr_84)(&frame.slot_dc, item_ptr, 3);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_dc);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_dc) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
            cursor = 0;
          }
          target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_dc))[0]);
          cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00160b48_3, target_ptr->ptr_3c)(item_ptr));
          frame.slot_68 = 0.0f;
          if (((s32) ((__UINTPTR_TYPE__) cursor)) < 0)
          {
            label_3:
            frame.slot_68 = GenDivF(frame.slot_68, 255.0f);

          }
          else
          {
            if (((s32) (__INTPTR_TYPE__) cursor) < 0x100)
            {
              frame.slot_68 = (float) ((__INTPTR_TYPE__) cursor);
              goto label_3;
            }
            frame.slot_68 = 1.0f;
          }
          FUN_002579ec(&frame.slot_dc);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
            cursor = 0;
          }
          target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8))[0]);
          GT_LOAD_FN(Vcall_00160b48_2, target_ptr->ptr_84)(&frame.slot_e0, item_ptr, 4);
          item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_e0);
          if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_e0) == 0)
          {
            FUN_00257b7c(gen_str_0049e30c);
            cursor = 0;
          }
          target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_e0))[0]);
          cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00160b48_3, target_ptr->ptr_3c)(item_ptr));
          frame.slot_64 = 0.0f;
          if (((s32) ((__UINTPTR_TYPE__) cursor)) < 0)
          {
            label_4:
            frame.slot_64 = GenDivF(frame.slot_64, 255.0f);

          }
          else
          {
            if (((s32) (__INTPTR_TYPE__) cursor) < 0x100)
            {
              frame.slot_64 = (float) ((__INTPTR_TYPE__) cursor);
              goto label_4;
            }
            frame.slot_64 = 1.0f;
          }
          FUN_002579ec(&frame.slot_e0);
          FUN_001f6fd4(delta, &frame.slot_c4, &frame.slot_70);
        }
        else
        {
          frame.slot_70 = 0.0f;
          offset = 0;
          cursor = 0;
          frame.slot_6c = 0.0f;
          scale_f = 255.0f;
          frame.slot_68 = 0.0f;
          frame.slot_70 = gt_fpu_from_bits(gt_u32_from_ptr(fn_str_pdi_ablock_00331840(0x10, 0x80)));
          frame.slot_68 = gt_fpu_from_bits((s32) gt_fpu_bits(frame.slot_70) + 0x80);
          frame.slot_a0 = 0xffffffff;
          frame.slot_a4 = 0x3f800000;
          frame.slot_a8 = 0x3f800000;
          frame.slot_ac = 0x3f800000;
          frame.slot_b0 = 0x3f800000;
          frame.slot_6c = frame.slot_70;
          FUN_003e2028(gt_ptr_from_u32(gt_fpu_bits(frame.slot_70)), 4, &frame.slot_b0, &frame.slot_fd);
          frame.slot_6c = gt_fpu_from_bits((s32) gt_fpu_bits(frame.slot_70) + 0x80);
          do
          {
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8);
            if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8) == 0)
            {
              FUN_00257b7c(gen_str_0049e30c);
              object_ptr = 0;
            }
            else
            {
              owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c8)->voidptr_0);
            }
            offset = offset + 1;
            GT_LOAD_FN(Vcall_00160b48_2, owner_ptr->ptr_84)(frame.slot_c0, item_ptr, offset);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]);
            if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]) == 0)
            {
              FUN_00257b7c(gen_str_0049e30c);
              object_ptr = 0;
            }
            owner_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]))[0]);
            GT_LOAD_FN(Vcall_00160b48_2, owner_ptr->ptr_84)(&frame.slot_e4, item_ptr, 0);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_e4);
            if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_e4) == 0)
            {
              FUN_00257b7c(gen_str_0049e30c);
              object_ptr = 0;
            }
            else
            {
              owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_e4)->voidptr_0);
            }
            object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00160b48_3, owner_ptr->ptr_78)(item_ptr));
            FUN_002579ec(&frame.slot_e4);
            item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]);
            if (object_ptr == 0)
            {
              node_ptr = cursor + (s32) gt_fpu_bits(frame.slot_70);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              GT_LOAD_FN(Vcall_00160b48_2, GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0)->ptr_84)(&frame.slot_ec, item_ptr, 0);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_ec);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_ec) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
                object_ptr = 0;
              }
              else
              {
                owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_ec)->voidptr_0);
              }
              GT_LOAD_FN(Vcall_00160b48_4, owner_ptr->ptr_c)(&frame.slot_e8, item_ptr);
              FUN_002070cc(frame.slot_90, &frame.slot_e8);
              if (((void *) node_ptr) != frame.slot_90)
              {
                FUN_001601c4(node_ptr, frame.slot_90);
                node_ptr->u32_10 = frame.slot_80;
              }
              aux_ptr = (void *) (((LocalView_p2r9g_b05_00_00160b48_tmp3 *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_tmp3, frame.slot_e8) + (-0xc))));
              if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_tmp3, frame.slot_e8), gen_arru32_00570fd0))
              {
                FUN_0038142c(aux_ptr, &frame.slot_fe);
              }
              FUN_002579ec(&frame.slot_ec);
            }
            else
            {
              temp_ptr = cursor + (s32) gt_fpu_bits(frame.slot_70);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              GT_LOAD_FN(Vcall_00160b48_2, GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0)->ptr_84)(&frame.slot_f0, item_ptr, 0);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f0);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f0) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
                object_ptr = 0;
              }
              else
              {
                owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f0)->voidptr_0);
              }
              object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00160b48_3, owner_ptr->ptr_3c)(item_ptr));
              value_f = 0.0f;
              if (((s32) ((__UINTPTR_TYPE__) object_ptr)) < 0)
              {
                label_5:
                value_f = GenDivF(value_f, scale_f);

              }
              else
              {
                if (((s32) (__INTPTR_TYPE__) object_ptr) < 0x100)
                {
                  value_f = (float) ((__INTPTR_TYPE__) object_ptr);
                  goto label_5;
                }
                value_f = GenDivF(255.0f, scale_f);
              }
              *temp_ptr = value_f;
              FUN_002579ec(&frame.slot_f0);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]);
              object_ptr = cursor + (s32) gt_fpu_bits(frame.slot_70);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              GT_LOAD_FN(Vcall_00160b48_2, GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0)->ptr_84)(&frame.slot_f4, item_ptr, 1);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f4);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f4) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f4)))[0]);
              status = GT_LOAD_FN(Vcall_00160b48_1, record_ptr->ptr_3c)(item_ptr);
              value_f = 0.0f;
              if (status < 0)
              {
                label_6:
                value_f = GenDivF(value_f, scale_f);

              }
              else
              {
                if (status < 0x100)
                {
                  value_f = gt_fpu_cvt_s_w(status);
                  goto label_6;
                }
                value_f = GenDivF(255.0f, scale_f);
              }
              object_ptr->f32_4 = value_f;
              FUN_002579ec(&frame.slot_f4);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]);
              object_ptr = cursor + (s32) gt_fpu_bits(frame.slot_70);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              GT_LOAD_FN(Vcall_00160b48_2, GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0)->ptr_84)(&frame.slot_f8, item_ptr, 2);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f8);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f8) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_f8)))[0]);
              status = GT_LOAD_FN(Vcall_00160b48_1, record_ptr->ptr_3c)(item_ptr);
              value_f = 0.0f;
              if (status < 0)
              {
                label_7:
                value_f = GenDivF(value_f, scale_f);

              }
              else
              {
                if (status < 0x100)
                {
                  value_f = gt_fpu_cvt_s_w(status);
                  goto label_7;
                }
                value_f = GenDivF(255.0f, scale_f);
              }
              object_ptr->f32_8 = value_f;
              FUN_002579ec(&frame.slot_f8);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]);
              object_ptr = cursor + (s32) gt_fpu_bits(frame.slot_70);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_c0[0]) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              GT_LOAD_FN(Vcall_00160b48_2, GT_LOAD_P(Vtable_00160b48_ptr, item_ptr->ptr_0)->ptr_84)(&frame.slot_fc, item_ptr, 3);
              item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_fc);
              if (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_fc) == 0)
              {
                FUN_00257b7c(gen_str_0049e30c);
              }
              record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2r9g_b05_00_00160b48_obj8, frame.slot_fc)))[0]);
              status = GT_LOAD_FN(Vcall_00160b48_1, record_ptr->ptr_3c)(item_ptr);
              value_f = 0.0f;
              if (status < 0)
              {
                label_8:
                value_f = GenDivF(value_f, scale_f);

              }
              else
              {
                if (status < 0x100)
                {
                  value_f = gt_fpu_cvt_s_w(status);
                  goto label_8;
                }
                value_f = GenDivF(255.0f, scale_f);
              }
              object_ptr->f32_c = value_f;
              FUN_002579ec(&frame.slot_fc);
            }
            FUN_002579ec(frame.slot_c0);
            cursor = cursor + 0x20;
          }
          while (offset != 4);
          FUN_001f748c(delta, &frame.slot_c4, &frame.slot_70);
          /* FUN_001f748c stores the vector's begin/end pointer bits in slot_70/slot_6c */
          FUN_003e1888(*((u32 *) &frame.slot_70), *((u32 *) &frame.slot_6c), &frame.slot_ff);
          if ((*((s32 *) &frame.slot_70)) != 0)
          {
            FUN_00331254(*((s32 *) &frame.slot_70));
          }
        }
        aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_c4) + (-0xc));
        if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_c4), gen_arru32_00570fd0))
        {
          FUN_0038142c(aux_ptr, &frame.slot_100);
        }
        delta = delta + 1;
        FUN_002579ec(&frame.slot_c8);
      }
      while (state != delta);
    }
  }
  return;
}
