/* GT PSP EBOOT 0x00335b80 - leaf helper */
#include "p2r9g_b12_01.h"
Arg0Object_e871ed *fn_str_closed_brace_is_expected_00335b80(Arg0Object_e871ed *object, u32 value2, s32 *object3)
{
  Frame_00335b80 frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  void *cursor;
  void *scan_ptr;
  GT_PTR32(GT_PTR32(u8)) *aux_ptr;
  GT_PTR32(u8) *slot_ptr GT_SLOT_INIT;
  GT_PTR32(u8) *out_slot GT_SLOT_INIT;
  GT_PTR32(u8) *ref_slot GT_SLOT_INIT;
  GT_PTR32(u8) *frame_slot GT_SLOT_INIT;
  GT_PTR32(u8) *address_slot GT_SLOT_INIT;
  GT_PTR32(u8) *result_slot GT_SLOT_INIT;
  GT_PTR32(u8) *store_slot GT_SLOT_INIT;
  fn_str_closed_parentheses_is_expect_003358cc(&store_slot, gt_ptr_from_u32(value2), object3);
  if (GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44) != 0)
  {
    scan_ptr = (void *) ((__INTPTR_TYPE__) (*object3));
    if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 6)))
    {
      aux_ptr = &frame.slot_58;
      GT_STORE_P(frame.slot_58 , (void *) gen_tbl_004d6908);
      frame.slot_54 = 0;
      FUN_0044cda8(&result_slot, 3, &store_slot, aux_ptr);
      if (((GT_PTR32(GT_PTR32(u8)) *) &store_slot) != ((GT_PTR32(GT_PTR32(u8)) *) &result_slot))
      {
        if ((GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44) != 0) && ((scan_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1], (void *) (scan_ptr + (-1))), ((__UINTPTR_TYPE__) (scan_ptr + (-1))) == 0)))
        {
          GT_LOAD_FN(Vcall_00335b80_1, GT_LOAD_P(Vtable_00335b80_obj1, GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44)->ptr_0)->ptr_4)(GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44));
        }
        GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(s32, frame.slot_4c));
        if (GT_LOAD_P(s32, frame.slot_4c) != 0)
        {
          GT_LOAD_P(s32, frame.slot_4c)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_4c)[1])) + 1))));
        }
      }
      FUN_0044cccc(&result_slot, 0, 0, 0.0f);
    }
    else
      if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 7)))
    {
      aux_ptr = &frame.slot_70;
      GT_STORE_P(frame.slot_70 , (void *) gen_tbl_004d6908);
      frame.slot_6c = 0;
      FUN_0044cda8(frame.slot_68, 3, &store_slot, aux_ptr);
      FUN_003355ac(&address_slot, value2, &store_slot, frame.slot_68);
      if (((GT_PTR32(GT_PTR32(u8)) *) &store_slot) != ((GT_PTR32(GT_PTR32(u8)) *) &address_slot))
      {
        if ((GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44) != 0) && ((scan_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1], (void *) (scan_ptr + (-1))), ((__UINTPTR_TYPE__) (scan_ptr + (-1))) == 0)))
        {
          GT_LOAD_FN(Vcall_00335b80_1, GT_LOAD_P(Vtable_00335b80_obj1, GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44)->ptr_0)->ptr_4)(GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44));
        }
        GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(s32, frame.slot_5c));
        if (GT_LOAD_P(s32, frame.slot_5c) != 0)
        {
          GT_LOAD_P(s32, frame.slot_5c)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_5c)[1])) + 1))));
        }
      }
      FUN_0044cccc(&address_slot, 0, 0, 0.0f);
      FUN_0044cccc(frame.slot_68, 0, 0, 0.0f);
    }
    else
    {
      if (scan_ptr != ((void *) ((__INTPTR_TYPE__) 8)))
      {
        if (scan_ptr == ((void *) ((__INTPTR_TYPE__) 4)))
        {
          scan_ptr = (void *) FUN_00334b40(value2, &frame.slot_f0, &frame.slot_ec);
          *object3 = (s32) ((__INTPTR_TYPE__) scan_ptr);
          if (scan_ptr != ((void *) ((__INTPTR_TYPE__) 5)))
          {
            scan_ptr = (void *) FUN_003348d4(gen_str_004b1620);
            *object3 = (s32) ((__INTPTR_TYPE__) scan_ptr);
            GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d6908);
            GT_STORE_P(object->ptr_4 , 0);
            goto label_1;
          }
          if (frame.slot_ec == 0)
          {
            GT_STORE_P(frame.slot_98 , (void *) gen_tbl_004d6908);
            frame.slot_94 = 0;
            FUN_0044cda8(&frame.slot_40, 3, &store_slot, &frame.slot_98);
            FUN_0044cccc(&frame.slot_98, 0, 0, 0.0f);
          }
          else
          {
            GT_STORE_P(frame.slot_40 , (void *) gen_tbl_004d6908);
            GT_STORE_P(frame.slot_3c , 0);
          }
          if (frame.slot_f0 < frame.slot_ec)
          {
            scan_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_f0);
            do
            {
              if (GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c) == 0)
              {
                frame.slot_ac = 0;
                GT_STORE_P(frame.slot_b0 , (void *) gen_tbl_004d6908);
                frame.slot_b4 = 0;
                GT_STORE_P(frame.slot_b8 , (void *) gen_tbl_004d6908);
                FUN_0044cda8(frame.slot_a8, 5, &frame.slot_b0, &frame.slot_b8);
                FUN_0044cda8(&ref_slot, 2, frame.slot_a8, &store_slot);
                if ((&frame.slot_40) != (&ref_slot))
                {
                  if ((GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1], (void *) (cursor + (-1))), ((__UINTPTR_TYPE__) (cursor + (-1))) == 0)))
                  {
                    GT_LOAD_FN(Vcall_00335b80_1, GT_LOAD_P(Vtable_00335b80_obj2, ((LocalView_p2r9g_b12_01_00335b80_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_01_00335b80_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c)));
                  }
                  GT_STORE_P(frame.slot_3c , (void *) GT_LOAD_P(s32, frame.slot_9c));
                  if (GT_LOAD_P(s32, frame.slot_9c) != 0)
                  {
                    GT_LOAD_P(s32, frame.slot_9c)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_9c)[1])) + 1))));
                  }
                }
                FUN_0044cccc(&ref_slot, 0, 0, 0.0f);
                FUN_0044cccc(frame.slot_a8, 0, 0, 0.0f);
                FUN_0044cccc(&frame.slot_b8, 0, 0, 0.0f);
                FUN_0044cccc(&frame.slot_b0, 0, 0, 0.0f);
              }
              else
              {
                frame.slot_d4 = 0;
                GT_STORE_P(frame.slot_d8 , (void *) gen_tbl_004d6908);
                frame.slot_dc = 0;
                GT_STORE_P(frame.slot_e0 , (void *) gen_tbl_004d6908);
                FUN_0044cda8(frame.slot_d0, 5, &frame.slot_d8, &frame.slot_e0);
                FUN_0044cda8(frame.slot_c8, 2, frame.slot_d0, &store_slot);
                FUN_0044cda8(&out_slot, 1, frame.slot_c8, &frame.slot_40);
                if ((&frame.slot_40) != (&out_slot))
                {
                  if ((GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c) != 0) && ((cursor = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1], (void *) (cursor + (-1))), ((__UINTPTR_TYPE__) (cursor + (-1))) == 0)))
                  {
                    GT_LOAD_FN(Vcall_00335b80_1, GT_LOAD_P(Vtable_00335b80_obj2, ((LocalView_p2r9g_b12_01_00335b80_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_01_00335b80_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c)));
                  }
                  GT_STORE_P(frame.slot_3c , (void *) GT_LOAD_P(s32, frame.slot_bc));
                  if (GT_LOAD_P(s32, frame.slot_bc) != 0)
                  {
                    GT_LOAD_P(s32, frame.slot_bc)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) (((u8 *) ((__INTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_bc)[1])) + 1))));
                  }
                }
                FUN_0044cccc(&out_slot, 0, 0, 0.0f);
                FUN_0044cccc(frame.slot_c8, 0, 0, 0.0f);
                FUN_0044cccc(frame.slot_d0, 0, 0, 0.0f);
                FUN_0044cccc(&frame.slot_e0, 0, 0, 0.0f);
                FUN_0044cccc(&frame.slot_d8, 0, 0, 0.0f);
              }
              scan_ptr = scan_ptr + 1;
            }
            while (((s32) (((u32) ((__UINTPTR_TYPE__) scan_ptr)))) < ((s32) (((u32) frame.slot_ec))));
          }
          if (0 < frame.slot_f0)
          {
            cursor = 0;
            scan_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_f0);
            do
            {
              if (GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c) == 0)
              {
                if ((&frame.slot_40) != (&store_slot))
                {
                  GT_STORE_P(frame.slot_3c , (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44));
                  if (GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44) != 0)
                  {
                    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1] + 1;
                    scan_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_f0);
                  }
                }
              }
              else
              {
                FUN_0044cda8(&slot_ptr, 1, &store_slot, &frame.slot_40);
                if ((&frame.slot_40) != (&slot_ptr))
                {
                  if ((GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c) != 0) && ((scan_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1], (void *) (scan_ptr + (-1))), ((__UINTPTR_TYPE__) (scan_ptr + (-1))) == 0)))
                  {
                    GT_LOAD_FN(Vcall_00335b80_1, GT_LOAD_P(Vtable_00335b80_obj2, ((LocalView_p2r9g_b12_01_00335b80_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_01_00335b80_obj2 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c)));
                  }
                  GT_STORE_P(frame.slot_3c , (void *) GT_LOAD_P(s32, frame.slot_e4));
                  if (GT_LOAD_P(s32, frame.slot_e4) != 0)
                  {
                    GT_LOAD_P(s32, frame.slot_e4)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) ((s32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_e4)[1])) + 1))))));
                  }
                }
                FUN_0044cccc(&slot_ptr, 0, 0, 0.0f);
                scan_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_f0);
              }
              cursor = cursor + 1;
            }
            while (((s32) (__INTPTR_TYPE__) cursor) < ((s32) (__INTPTR_TYPE__) scan_ptr));
          }
          if (((GT_PTR32(GT_PTR32(u8)) *) &store_slot) != (&frame.slot_40))
          {
            if ((GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44) != 0) && ((scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1], (void *) ((void *) ((void *) (scan_ptr + (-1))))), ((__UINTPTR_TYPE__) (scan_ptr + (-1))) == 0)))
            {
              GT_LOAD_FN(Vcall_00335b80_1, GT_LOAD_P(Vtable_00335b80_obj1, ((LocalView_p2r9g_b12_01_00335b80_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_01_00335b80_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44)));
            }
            GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c));
            if (GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c) != 0)
            {
              ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_3c))[1] + 1;
            }
          }
          scan_ptr = (void *) FUN_00335148(value2);
          *object3 = (s32) ((__INTPTR_TYPE__) scan_ptr);
          FUN_0044cccc(&frame.slot_40, 0, 0, 0.0f);
        }
        goto label_2;
      }
      aux_ptr = &frame.slot_88;
      GT_STORE_P(frame.slot_90 , (void *) gen_tbl_004d6908);
      frame.slot_84 = 0;
      GT_STORE_P(frame.slot_88 , (void *) gen_tbl_004d6908);
      frame.slot_8c = 0;
      FUN_0044cda8(frame.slot_80, 5, aux_ptr, &frame.slot_90);
      FUN_0044cda8(&frame_slot, 2, frame.slot_80, &store_slot);
      if (((GT_PTR32(GT_PTR32(u8)) *) &store_slot) != ((GT_PTR32(GT_PTR32(u8)) *) &frame_slot))
      {
        if ((GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44) != 0) && ((scan_ptr = (void *) ((__INTPTR_TYPE__) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1]), GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1], (void *) ((void *) ((void *) (scan_ptr + (-1))))), ((__UINTPTR_TYPE__) (scan_ptr + (-1))) == 0)))
        {
          GT_LOAD_FN(Vcall_00335b80_1, GT_LOAD_P(Vtable_00335b80_obj1, ((LocalView_p2r9g_b12_01_00335b80_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))->ptr_0)->ptr_4)(((LocalView_p2r9g_b12_01_00335b80_obj1 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44)));
        }
        GT_STORE_P(frame.slot_44 , (void *) GT_LOAD_P(s32, frame.slot_74));
        if (GT_LOAD_P(s32, frame.slot_74) != 0)
        {
          GT_LOAD_P(s32, frame.slot_74)[1] = (s32) ((__UINTPTR_TYPE__) ((void *) ((void *) ((s32 *) ((__INTPTR_TYPE__) (((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(s32, frame.slot_74)[1])) + 1))))));
        }
      }
      FUN_0044cccc(&frame_slot, 0, 0, 0.0f);
      FUN_0044cccc(frame.slot_80, 0, 0, 0.0f);
      FUN_0044cccc(&frame.slot_90, 0, 0, 0.0f);
    }
    FUN_0044cccc(aux_ptr, 0, 0, 0.0f);
    scan_ptr = (void *) FUN_00335148(value2);
    *object3 = (s32) ((__INTPTR_TYPE__) scan_ptr);
  }
  label_2:
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d68f8);

  GT_STORE_P(object->ptr_4 , (void *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44));
  if (GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44) != 0)
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9g_b12_01_00335b80_obj1, frame.slot_44))[1] + 1;
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d6908);
  label_1:
  FUN_0044cccc(&store_slot, 0, 0, 0.0f);

  return object;
}
