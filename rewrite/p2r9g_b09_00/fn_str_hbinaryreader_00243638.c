/* GT PSP EBOOT 0x00243638 - leaf helper */
#include "p2r9g_b09_00.h"
void fn_str_hbinaryreader_00243638(u32 *object, u32 value2, VtableObject_p2r9g_b09_00_004aace4 *object3)
{
  Frame_00243638 frame;
  s32 offset;
  s32 state;
  u32 index;
  void *aux_ptr;
  u32 result;
  s32 delta;
  void *temp_ptr;
  u8 *cursor;
  VtableObject_p2r9g_b09_00_004aace4 *object_ptr;
  s8 *scan_ptr;
  u32 *call_ptr;
  u32 count;
  float value_f;
  u64 call_result;
  Vtable_00243638_tmp6 *item_ptr;
  Vtable_00243638_tmp2 *node_ptr;
  (void) value2;
  object_ptr = (void *) GT_LOAD_P(Vtable_00243638_ptr2, object3->ptr_0);
  GT_STORE_P(frame.slot_4c , (void *) object);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004aab8c);
  }
  count = 0;
  GT_LOAD_FN(Vcall_00243638_2, GT_LOAD_P(Vtable_00243638_ptr2, object_ptr->ptr_0)->ptr_c)(&frame.slot_b4, object_ptr);
  frame.slot_50 = 0;
  GT_STORE_P(frame.slot_b0 , (void *) gen_arru8_00570fdc);
  do
  {
    if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc)))) <= count)
    {
      label_1:
      FUN_6016_00381eb8(&frame.slot_cc, GT_LOAD_P(u8, frame.slot_b0), &frame.slot_25f);

      FUN_002692d4(&frame.slot_c8, &frame.slot_cc);
      if (GT_LOAD_P(u32, frame.slot_4c) != (&frame.slot_c8))
      {
        FUN_00257ad8(GT_LOAD_P(u32, frame.slot_4c), frame.slot_c8);
      }
      FUN_002579ec(&frame.slot_c8);
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_cc), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_cc) + (-0xc), &frame.slot_2de);
      }
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_b0) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_b0), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_2df);
      }
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_b4), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_b4) + (-0xc), &frame.slot_2e0);
      }
      return;
    }
    delta = FUN_0041889c(&frame.slot_b4, 0x3c, count);
    offset = FUN_0041889c(&frame.slot_b4, 0x3e, delta);
    if ((delta == (-1)) || (offset == (-1)))
    {
      if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc)))) < count)
      {
        label_2:
        FUN_00356edc(gen_str_004aac34);

      }
      fn_str_basic_string_basic_string_0038996c(&frame.slot_b8, &frame.slot_b4, count, (*((u32 *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc)))) - count);
      FUN_00385054(&frame.slot_b0, &frame.slot_b8);
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_b8), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_b8) + (-0xc), &frame.slot_260);
      }
      goto label_1;
    }
    if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc)))) < count)
      goto label_2;
    fn_str_basic_string_basic_string_7570_0038996c(&frame.slot_bc, &frame.slot_b4, count, delta - count);
    FUN_00385054(&frame.slot_b0, &frame.slot_bc);
    call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_bc) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_bc), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_261);
    }
    if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc)))) < (delta + 1U))
      goto label_2;
    fn_str_basic_string_basic_string_7570_0038996c(&frame.slot_c0, &frame.slot_b4, delta + 1U, (offset - delta) + (-1));
    FUN_00381eb8(&frame.slot_ac, GT_LOAD_P(u8, frame.slot_c0), frame.slot_25e);
    call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_c0) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_c0), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_262);
    }
    GT_STORE_P(frame.slot_a8 , (void *) gen_arru8_00570fdc);
    GT_STORE_P(frame.slot_a4 , (void *) gen_arru8_00570fdc);
    if ((*((s32 *) (((u8 *) GT_LOAD_P(s8, frame.slot_ac)) + (-0xc)))) != 0)
    {
      count = 0;
      scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
      label_3:
      if ((*((s32 *) (((u8 *) scan_ptr) + (-4)))) < 0)
      {
        temp_ptr = (void *) ((__INTPTR_TYPE__) (*scan_ptr));
      }
      else
      {
        FUN_00384ff8(&frame.slot_ac);
        temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_ac)[0]);
        scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
      }

      frame.slot_50 = 1;
      if (temp_ptr != ((void *) ((__INTPTR_TYPE__) '#')))
      {
        frame.slot_50 = 0;
        delta = *((s32 *) (((u8 *) scan_ptr) + (-4)));
        goto label_4;
      }
      index = *((u32 *) (((u8 *) scan_ptr) + (-0xc)));
      label_5:
      do
      {
        count = count + 1;
        if (index <= count)
          break;
        if (count == 0)
          goto label_3;
        delta = *((s32 *) (((u8 *) scan_ptr) + (-4)));
        label_4:
        if ((-1) < delta)
        {
          FUN_00384ff8(&frame.slot_ac);
          scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
        }

        delta = *((s32 *) (((u8 *) scan_ptr) + (-4)));
        if (scan_ptr[count] < '0')
        {
          label_6:
          if ((-1) < delta)
          {
            FUN_00384ff8(&frame.slot_ac);
            scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
          }

          delta = *((s32 *) (((u8 *) scan_ptr) + (-4)));
          if (scan_ptr[count] == '.')
            goto label_7;
          if ((-1) < delta)
          {
            FUN_00384ff8(&frame.slot_ac);
            scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
          }
          delta = *((s32 *) (((u8 *) scan_ptr) + (-4)));
          if (scan_ptr[count] == ',')
            goto label_7;
          if ((-1) < delta)
          {
            FUN_00384ff8(&frame.slot_ac);
            scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
          }
          delta = *((s32 *) (((u8 *) scan_ptr) + (-4)));
          if (scan_ptr[count] == ' ')
            goto label_7;
          if ((-1) < delta)
          {
            FUN_00384ff8(&frame.slot_ac);
            scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
          }
          temp_ptr = (void *) ((__INTPTR_TYPE__) scan_ptr[count]);
          index = (*((s32 *) (GT_LOAD_P(u8, frame.slot_a4) + (-0xc)))) + 1;
          if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_a4) + (-8)))) < index) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_a4) + (-4))))))
          {
            FUN_003824ec(&frame.slot_a4, index);
          }
          GT_LOAD_P(u8, frame.slot_a4)[*((s32 *) (GT_LOAD_P(u8, frame.slot_a4) + (-0xc)))] = (u8) ((__UINTPTR_TYPE__) ((void *) temp_ptr));
          cursor = (void *) GT_LOAD_P(u8, frame.slot_a4);
        }
        else
        {
          if ((-1) < delta)
          {
            FUN_00384ff8(&frame.slot_ac);
            scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
          }
          delta = *((s32 *) (scan_ptr + (-4)));
          if ('9' < scan_ptr[count])
            goto label_6;
          label_7:
          if (delta < 0)
          {
            temp_ptr = (void *) ((__INTPTR_TYPE__) scan_ptr[count]);
          }
          else
          {
            FUN_00384ff8(&frame.slot_ac);
            temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_P(s8, frame.slot_ac)[count]);
            scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
          }

          if (temp_ptr == ((void *) ((__INTPTR_TYPE__) ' ')))
          {
            index = *((u32 *) (scan_ptr + (-0xc)));
            goto label_5;
          }
          if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
          {
            FUN_00384ff8(&frame.slot_ac);
            scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
          }
          if (scan_ptr[count] == ',')
          {
            index = (*((s32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc)))) + 1;
            if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-8)))) < index) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-4))))))
            {
              FUN_003824ec(&frame.slot_a8, index);
            }
            GT_LOAD_P(u8, frame.slot_a8)[*((s32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc)))] = (u8) ((__UINTPTR_TYPE__) ((void *) ((u8 *) ((__INTPTR_TYPE__) ((s32) 0x2e)))));
            cursor = (void *) GT_LOAD_P(u8, frame.slot_a8);
          }
          else
          {
            if ((-1) < (*((s32 *) (scan_ptr + (-4)))))
            {
              FUN_00384ff8(&frame.slot_ac);
              scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
            }
            temp_ptr = (void *) ((__INTPTR_TYPE__) scan_ptr[count]);
            index = (*((s32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc)))) + 1;
            if (((*((u32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-8)))) < index) || (0 < (*((s32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-4))))))
            {
              FUN_003824ec(&frame.slot_a8, index);
            }
            GT_LOAD_P(u8, frame.slot_a8)[*((s32 *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc)))] = (u8) ((__UINTPTR_TYPE__) ((void *) temp_ptr));
            cursor = (void *) GT_LOAD_P(u8, frame.slot_a8);
          }
        }
        *((u32 *) (cursor + (-4))) = 0;
        *((u32 *) (cursor + (-0xc))) = index;
        cursor[index] = 0;
        index = *((u32 *) (GT_LOAD_P(s8, frame.slot_ac) + (-0xc)));
        scan_ptr = (void *) GT_LOAD_P(s8, frame.slot_ac);
      }
      while (1);

    }
    FUN_00381eb8(&frame.slot_a0, gen_arru8_004aac4c, &frame.slot_263);
    cursor = (void *) GT_LOAD_P(u8, frame.slot_a4);
    GT_STORE_P(frame.slot_9c , (void *) gen_arru8_00570fdc);
    delta = FUN_00331fd8(GT_LOAD_P(u8, frame.slot_a4), gen_arru8_004aac50);
    if ((delta == 0) || ((delta = FUN_00331fd8(cursor, gen_arru8_004aac54), delta == 0)))
    {
      aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
      state = FUN_00331fd8(aux_ptr, gen_arru8_004aac54);
      delta = frame.slot_50;
      if (state == 0)
      {
        delta = 0;
      }
      FUN_00381eb8(&frame.slot_d4, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_264);
      FUN_002692d4(&frame.slot_d0, &frame.slot_d4);
      object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_d0);
      if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_d0) == 0)
      {
        FUN_00257b7c(gen_str_004aac58);
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_d0)))[0]);
      aux_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_00243638_1, node_ptr->ptr_54)(object_ptr)));
      aux_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_00344f04(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)), gen_arru8_0056550c)));
      call_result = FUN_0036cf28(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)));
      call_result = FUN_0036d328((s32) call_result, (s32) (((u64) call_result) >> 0x20), 0, 0x3fe00000);
      aux_ptr = (void *) FUN_0036ddc8((s32) call_result, (s32) (((u64) call_result) >> 0x20));
      FUN_002579ec(&frame.slot_d0);
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_d4) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_d4), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_283);
      }
      FUN_0033367c(frame.slot_98, 0x40, gen_arru8_004aac60, aux_ptr);
      FUN_00381eb8(&frame.slot_dc, frame.slot_98, &frame.slot_265);
      FUN_00385124(&frame.slot_d8, &frame.slot_dc, &frame.slot_a0);
      FUN_003815e0(&frame.slot_9c, &frame.slot_d8);
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_d8) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_d8), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_284);
      }
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_dc) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_dc), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_285);
      }
      aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
      result = FUN_00331f60(aux_ptr);
      fn_str_basic_string_append_003ead1c(&frame.slot_9c, aux_ptr, result);
      goto label_8;
    }
    delta = FUN_00331fd8(cursor, gen_arru8_004aad2c);
    if ((delta == 0) || ((delta = FUN_e30a_00331fd8(cursor, gen_tbl_004aac64), delta == 0)))
    {
      aux_ptr = (void *) FUN_00344cb8(gen_arru8_0056550c);
      delta = FUN_00331fd8(aux_ptr, gen_arru8_004aac68);
      if (delta != 0)
      {
        FUN_00381eb8(&frame.slot_f0, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_266);
        FUN_002692d4(&frame.slot_ec, &frame.slot_f0);
        object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_ec);
        if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_ec) == 0)
        {
          FUN_00257b7c(gen_str_004aac58);
        }
        item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_ec)))[0]);
        aux_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr)));
        aux_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_00344f54(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)), gen_arru8_0056550c)));
        FUN_002579ec(&frame.slot_ec);
        call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_f0) + (-0xc));
        if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_f0), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_289);
        }
        call_result = FUN_0036cf28(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)));
        FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aac70, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
        FUN_00381eb8(&frame.slot_fc, frame.slot_98, &frame.slot_267);
        FUN_002433d0(&frame.slot_f8, &frame.slot_fc);
        FUN_00385124(&frame.slot_f4, &frame.slot_f8, &frame.slot_a0);
        FUN_003815e0(&frame.slot_9c, &frame.slot_f4);
        call_ptr = GT_LOAD_P(void, frame.slot_f4) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_f4), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_28a);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_f8) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_f8), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_28b);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_fc) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_fc), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_28c);
        }
        aux_ptr = (void *) FUN_00344cb8(gen_arru8_0056550c);
        result = FUN_00331f60(aux_ptr);
        goto label_9;
      }
      FUN_002433d0(&frame.slot_e8, &frame.slot_a8);
      FUN_00385124(&frame.slot_e4, &frame.slot_e8, &frame.slot_a0);
      aux_ptr = (void *) FUN_00344cb8(gen_arru8_0056550c);
      FUN_00384f44(&frame.slot_e0, &frame.slot_e4);
      result = FUN_00331f60(aux_ptr);
      fn_str_basic_string_append_003ead1c(&frame.slot_e0, aux_ptr, result);
      FUN_003815e0(&frame.slot_9c, &frame.slot_e0);
      call_ptr = GT_LOAD_P(void, frame.slot_e0) + (-0xc);
      if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_e0), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_286);
      }
      call_ptr = GT_LOAD_P(void, frame.slot_e4) + (-0xc);
      if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_e4), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_287);
      }
      call_ptr = GT_LOAD_P(void, frame.slot_e8) + (-0xc);
      if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_e8), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_288);
      }
      goto label_10;
    }
    delta = FUN_00331fd8(cursor, gen_arru8_004aac80);
    if ((delta == 0) || ((delta = FUN_00331fd8(cursor, gen_arru8_004aac78), delta == 0)))
    {
      aux_ptr = (void *) fn_str_l_100_km_00344d68(gen_arru8_0056550c);
      state = FUN_00331fd8(aux_ptr, gen_arru8_004aac80);
      delta = frame.slot_50;
      if (state == 0)
      {
        delta = 0;
      }
      FUN_00381eb8(&frame.slot_104, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_268);
      FUN_002692d4(&frame.slot_100, &frame.slot_104);
      object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_100);
      if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_100) == 0)
      {
        FUN_00257b7c(gen_str_004aac58);
      }
      node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_100)))[0]);
      aux_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_00243638_1, node_ptr->ptr_54)(object_ptr)));
      aux_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_00344fa0(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)), gen_arru8_0056550c)));
      FUN_002579ec(&frame.slot_100);
      call_ptr = GT_LOAD_P(void, frame.slot_104) + (-0xc);
      if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_104), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_28d);
      }
      call_result = FUN_0036cf28(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)));
      FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aac70, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
      FUN_00381eb8(&frame.slot_110, frame.slot_98, &frame.slot_269);
      FUN_002433d0(&frame.slot_10c, &frame.slot_110);
      FUN_00385124(&frame.slot_108, &frame.slot_10c, &frame.slot_a0);
      FUN_003815e0(&frame.slot_9c, &frame.slot_108);
      call_ptr = GT_LOAD_P(void, frame.slot_108) + (-0xc);
      if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_108), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_28e);
      }
      call_ptr = GT_LOAD_P(void, frame.slot_10c) + (-0xc);
      if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_10c), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_28f);
      }
      call_ptr = GT_LOAD_P(void, frame.slot_110) + (-0xc);
      if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_110), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_290);
      }
      aux_ptr = (void *) fn_str_l_100_km_00344d68(gen_arru8_0056550c);
      result = FUN_00331f60(aux_ptr);
      fn_str_basic_string_append_003ead1c(&frame.slot_9c, aux_ptr, result);
      label_8:
      if (delta != 0)
      {
        FUN_002433d0(&frame.slot_25c, &frame.slot_a8);
        FUN_00385124(&frame.slot_258, &frame.slot_25c, &frame.slot_a0);
        FUN_00385124(&frame.slot_254, &frame.slot_258, &frame.slot_a4);
        FUN_00384f44(&frame.slot_250, &frame.slot_254);
        fn_str_basic_string_append_003ead1c(&frame.slot_250, gen_arru8_004aad24, 1);
        FUN_00385124(&frame.slot_24c, &frame.slot_250, &frame.slot_9c);
        FUN_00384f44(&frame.slot_248, &frame.slot_24c);
        fn_str_basic_string_append_003ead1c(&frame.slot_248, gen_arru8_004aad28, 1);
        FUN_003815e0(&frame.slot_9c, &frame.slot_248);
        call_ptr = GT_LOAD_P(void, frame.slot_248) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_248), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2d2);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_24c) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_24c), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2d3);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_250) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_250), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2d4);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_254) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_254), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2d5);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_258) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_258), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2d6);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_25c) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_25c), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2d7);
        }
      }

    }
    else
    {
      delta = FUN_00331fd8(cursor, gen_arru8_004aac90);
      if ((delta == 0) || ((delta = FUN_00331fd8(cursor, gen_arru8_004aac88), delta == 0)))
      {
        aux_ptr = (void *) FUN_00344bfc(gen_arrs32_0056550c);
        state = FUN_00331fd8(aux_ptr, gen_arru8_004aac90);
        delta = frame.slot_50;
        if (state == 0)
        {
          delta = 0;
        }
        FUN_00381eb8(&frame.slot_118, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_26a);
        FUN_002692d4(&frame.slot_114, &frame.slot_118);
        object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_114);
        if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_114) == 0)
        {
          FUN_00257b7c(gen_str_004aac58);
        }
        node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_114)))[0]);
        value_f = GT_LOAD_FN(Vcall_00243638_1, node_ptr->ptr_54)(object_ptr);
        aux_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_00344eac(GenDivF(GenMulF(value_f, 1000.0f), 3600.0f), gen_arrs32_0056550c)));
        call_result = FUN_0036cf28(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)));
        call_result = FUN_0036d328((s32) call_result, (s32) (((u64) call_result) >> 0x20), 0, 0x3fe00000);
        aux_ptr = (void *) FUN_0036ddc8((s32) call_result, (s32) (((u64) call_result) >> 0x20));
        FUN_002579ec(&frame.slot_114);
        call_ptr = GT_LOAD_P(void, frame.slot_118) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_118), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_291);
        }
        FUN_0033367c(frame.slot_98, 0x40, gen_arru8_004aac60, aux_ptr);
        FUN_00381eb8(&frame.slot_124, frame.slot_98, &frame.slot_26b);
        FUN_002433d0(&frame.slot_120, &frame.slot_124);
        FUN_00385124(&frame.slot_11c, &frame.slot_120, &frame.slot_a0);
        FUN_003815e0(&frame.slot_9c, &frame.slot_11c);
        call_ptr = GT_LOAD_P(void, frame.slot_11c) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_11c), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_292);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_120) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_120), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_293);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_124) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_124), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_294);
        }
        aux_ptr = (void *) FUN_00344bfc(gen_arrs32_0056550c);
        result = FUN_00331f60(aux_ptr);
        fn_str_basic_string_append_003ead1c(&frame.slot_9c, aux_ptr, result);
        goto label_8;
      }
      delta = FUN_00331fd8(cursor, gen_str_004aad30);
      if ((delta == 0) || ((delta = FUN_00331fd8(cursor, gen_str_004aac98), delta == 0)))
      {
        aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
        delta = FUN_00331fd8(aux_ptr, gen_arru8_004aac54);
        if (delta == 0)
        {
          FUN_002433d0(&frame.slot_130, &frame.slot_a8);
          FUN_00385124(&frame.slot_12c, &frame.slot_130, &frame.slot_a0);
          FUN_00385124(&frame.slot_128, &frame.slot_12c, &frame.slot_a4);
          FUN_003815e0(&frame.slot_9c, &frame.slot_128);
          call_ptr = GT_LOAD_P(void, frame.slot_128) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_128), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_295);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_12c) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_12c), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_296);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_130) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_130), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_297);
          }
          goto label_10;
        }
        aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
        delta = FUN_00331fd8(aux_ptr, gen_arru8_004aaca0);
        if (delta == 0)
        {
          FUN_00381eb8(&frame.slot_138, GT_LOAD_P(u8, frame.slot_a8), frame.slot_26d);
          FUN_002692d4(&frame.slot_134, &frame.slot_138);
          object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_134);
          if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_134) == 0)
          {
            FUN_00257b7c(gen_str_004aac58);
          }
          item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_134)))[0]);
          value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
          value_f = GenDivF(1.0f, GenMulF(value_f, 0.98619f));
          FUN_002579ec(&frame.slot_134);
          call_ptr = GT_LOAD_P(void, frame.slot_138) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_138), gen_arru32_00570fd0))
          {
            FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_298);
          }
          call_result = FUN_0036cf28(value_f);
          FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aaca4, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
          FUN_00381eb8(&frame.slot_144, frame.slot_98, frame.slot_26d);
          FUN_002433d0(&frame.slot_140, &frame.slot_144);
          FUN_00385124(&frame.slot_13c, &frame.slot_140, &frame.slot_a0);
          FUN_003815e0(&frame.slot_9c, &frame.slot_13c);
          call_ptr = GT_LOAD_P(void, frame.slot_13c) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_13c), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_299);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_140) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_140), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_29a);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_144) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_144), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_29b);
          }
          fn_str_basic_string_append_003ead1c(&frame.slot_9c, gen_str_004aacac, 5);
          delta = frame.slot_50;
        }
        else
        {
          aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
          delta = FUN_e30a_00331fd8(aux_ptr, gen_tbl_004aacb4);
          if (delta == 0)
          {
            FUN_00381eb8(&frame.slot_14c, GT_LOAD_P(u8, frame.slot_a8), frame.slot_26f);
            FUN_002692d4(&frame.slot_148, &frame.slot_14c);
            object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_148);
            if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_148) == 0)
            {
              FUN_00257b7c(gen_str_004aac58);
            }
            item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_148)))[0]);
            value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
            value_f = GenDivF(1.0f, GenMulF(value_f, 0.98619f));
            FUN_002579ec(&frame.slot_148);
            call_ptr = GT_LOAD_P(void, frame.slot_14c) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_14c), gen_arru32_00570fd0))
            {
              FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_29c);
            }
            call_result = FUN_0036cf28(value_f);
            FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aaca4, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
            FUN_00381eb8(&frame.slot_158, frame.slot_98, frame.slot_26f);
            FUN_002433d0(&frame.slot_154, &frame.slot_158);
            FUN_00385124(&frame.slot_150, &frame.slot_154, &frame.slot_a0);
            FUN_003815e0(&frame.slot_9c, &frame.slot_150);
            call_ptr = GT_LOAD_P(void, frame.slot_150) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_150), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_29d);
            }
            call_ptr = GT_LOAD_P(void, frame.slot_154) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_154), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_29e);
            }
            call_ptr = GT_LOAD_P(void, frame.slot_158) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_158), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_29f);
            }
            fn_str_basic_string_append_003ead1c(&frame.slot_9c, gen_str_004aacb8, 6);
            delta = frame.slot_50;
          }
          else
          {
            aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
            delta = FUN_00331fd8(aux_ptr, gen_arru8_004aacc0);
            if (delta == 0)
            {
              FUN_00381eb8(&frame.slot_160, GT_LOAD_P(u8, frame.slot_a8), frame.slot_271);
              FUN_002692d4(&frame.slot_15c, &frame.slot_160);
              object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_15c);
              if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_15c) == 0)
              {
                FUN_00257b7c(gen_str_004aac58);
              }
              item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_15c)))[0]);
              value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
              value_f = GenDivF(1.0f, value_f);
              FUN_002579ec(&frame.slot_15c);
              call_ptr = GT_LOAD_P(void, frame.slot_160) + (-0xc);
              if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_160), gen_arru32_00570fd0))
              {
                FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_2a0);
              }
              call_result = FUN_0036cf28(value_f);
              FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aaca4, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
              FUN_00381eb8(&frame.slot_16c, frame.slot_98, frame.slot_271);
              FUN_002433d0(&frame.slot_168, &frame.slot_16c);
              FUN_00385124(&frame.slot_164, &frame.slot_168, &frame.slot_a0);
              FUN_003815e0(&frame.slot_9c, &frame.slot_164);
              call_ptr = GT_LOAD_P(void, frame.slot_164) + (-0xc);
              if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_164), gen_arru32_00570fd0))
              {
                FUN_0038142c(call_ptr, &frame.slot_2a1);
              }
              call_ptr = GT_LOAD_P(void, frame.slot_168) + (-0xc);
              if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_168), gen_arru32_00570fd0))
              {
                FUN_0038142c(call_ptr, &frame.slot_2a2);
              }
              call_ptr = GT_LOAD_P(void, frame.slot_16c) + (-0xc);
              if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_16c), gen_arru32_00570fd0))
              {
                FUN_0038142c(call_ptr, &frame.slot_2a3);
              }
              fn_str_basic_string_append_003ead1c(&frame.slot_9c, gen_str_004aacc4, 5);
              delta = frame.slot_50;
            }
            else
            {
              aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
              delta = FUN_00331fd8(aux_ptr, gen_arru8_004aaccc);
              if (delta == 0)
              {
                FUN_00381eb8(&frame.slot_174, GT_LOAD_P(u8, frame.slot_a8), frame.slot_273);
                FUN_002692d4(&frame.slot_170, &frame.slot_174);
                object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_170);
                if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_170) == 0)
                {
                  FUN_00257b7c(gen_str_004aac58);
                }
                item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_170)))[0]);
                value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
                value_f = GenDivF(1.0f, GenMulF(value_f, 0.98619f));
                FUN_002579ec(&frame.slot_170);
                call_ptr = GT_LOAD_P(void, frame.slot_174) + (-0xc);
                if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_174), gen_arru32_00570fd0))
                {
                  FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_2a4);
                }
                call_result = FUN_0036cf28(value_f);
                FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aaca4, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
                FUN_00381eb8(&frame.slot_180, frame.slot_98, frame.slot_273);
                FUN_002433d0(&frame.slot_17c, &frame.slot_180);
                FUN_00385124(&frame.slot_178, &frame.slot_17c, &frame.slot_a0);
                FUN_003815e0(&frame.slot_9c, &frame.slot_178);
                call_ptr = GT_LOAD_P(void, frame.slot_178) + (-0xc);
                if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_178), gen_arru32_00570fd0))
                {
                  FUN_0038142c(call_ptr, &frame.slot_2a5);
                }
                call_ptr = GT_LOAD_P(void, frame.slot_17c) + (-0xc);
                if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_17c), gen_arru32_00570fd0))
                {
                  FUN_0038142c(call_ptr, &frame.slot_2a6);
                }
                call_ptr = GT_LOAD_P(void, frame.slot_180) + (-0xc);
                if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_180), gen_arru32_00570fd0))
                {
                  FUN_0038142c(call_ptr, &frame.slot_2a7);
                }
                fn_str_basic_string_append_003ead1c(&frame.slot_9c, gen_str_004aacd0, 5);
                delta = frame.slot_50;
              }
              else
              {
                aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
                delta = FUN_00331fd8(aux_ptr, gen_arru8_004aacd8);
                if (delta == 0)
                {
                  FUN_00381eb8(&frame.slot_188, GT_LOAD_P(u8, frame.slot_a8), frame.slot_275);
                  FUN_002692d4(&frame.slot_184, &frame.slot_188);
                  object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_184);
                  if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_184) == 0)
                  {
                    FUN_00257b7c(gen_str_004aac58);
                  }
                  item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_184)))[0]);
                  value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
                  value_f = GenDivF(1.0f, GenMulF(value_f, 0.7355f));
                  FUN_002579ec(&frame.slot_184);
                  call_ptr = GT_LOAD_P(void, frame.slot_188) + (-0xc);
                  if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_188), gen_arru32_00570fd0))
                  {
                    FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_2a8);
                  }
                  call_result = FUN_0036cf28(value_f);
                  FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aaca4, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
                  FUN_00381eb8(&frame.slot_194, frame.slot_98, frame.slot_275);
                  FUN_002433d0(&frame.slot_190, &frame.slot_194);
                  FUN_00385124(&frame.slot_18c, &frame.slot_190, &frame.slot_a0);
                  FUN_003815e0(&frame.slot_9c, &frame.slot_18c);
                  call_ptr = GT_LOAD_P(void, frame.slot_18c) + (-0xc);
                  if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_18c), gen_arru32_00570fd0))
                  {
                    FUN_0038142c(call_ptr, &frame.slot_2a9);
                  }
                  call_ptr = GT_LOAD_P(void, frame.slot_190) + (-0xc);
                  if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_190), gen_arru32_00570fd0))
                  {
                    FUN_0038142c(call_ptr, &frame.slot_2aa);
                  }
                  call_ptr = GT_LOAD_P(void, frame.slot_194) + (-0xc);
                  if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_194), gen_arru32_00570fd0))
                  {
                    FUN_0038142c(call_ptr, &frame.slot_2ab);
                  }
                  fn_str_basic_string_append_003ead1c(&frame.slot_9c, gen_str_004aacdc, 5);
                  delta = frame.slot_50;
                }
                else
                {
                  aux_ptr = (void *) FUN_00344c30(gen_arru8_0056550c);
                  delta = FUN_e30a_00331fd8(aux_ptr, gen_tbl_004aace4);
                  if (delta == 0)
                  {
                    FUN_00381eb8(&frame.slot_19c, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_276);
                    FUN_002692d4(&frame.slot_198, &frame.slot_19c);
                    object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_198);
                    if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_198) == 0)
                    {
                      FUN_00257b7c(gen_str_004aac58);
                    }
                    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_198)))[0]);
                    value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
                    value_f = GenDivF(1.0f, value_f);
                    FUN_002579ec(&frame.slot_198);
                    call_ptr = GT_LOAD_P(void, frame.slot_19c) + (-0xc);
                    if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_19c), gen_arru32_00570fd0))
                    {
                      FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_2ac);
                    }
                    call_result = FUN_0036cf28(value_f);
                    FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aaca4, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
                    FUN_00381eb8(&frame.slot_1a8, frame.slot_98, &frame.slot_277);
                    FUN_002433d0(&frame.slot_1a4, &frame.slot_1a8);
                    FUN_00385124(&frame.slot_1a0, &frame.slot_1a4, &frame.slot_a0);
                    FUN_003815e0(&frame.slot_9c, &frame.slot_1a0);
                    call_ptr = GT_LOAD_P(void, frame.slot_1a0) + (-0xc);
                    if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1a0), gen_arru32_00570fd0))
                    {
                      FUN_0038142c(call_ptr, &frame.slot_2ad);
                    }
                    call_ptr = GT_LOAD_P(void, frame.slot_1a4) + (-0xc);
                    if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1a4), gen_arru32_00570fd0))
                    {
                      FUN_0038142c(call_ptr, &frame.slot_2ae);
                    }
                    call_ptr = GT_LOAD_P(void, frame.slot_1a8) + (-0xc);
                    if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1a8), gen_arru32_00570fd0))
                    {
                      FUN_0038142c(call_ptr, &frame.slot_2af);
                    }
                    fn_str_basic_string_append_003ead1c(&frame.slot_9c, gen_str_004aace8, 5);
                    delta = frame.slot_50;
                  }
                  else
                  {
                    FUN_00385124(&frame.slot_1b0, &frame.slot_a8, &frame.slot_a0);
                    FUN_00385124(&frame.slot_1ac, &frame.slot_1b0, &frame.slot_a4);
                    FUN_003815e0(&frame.slot_9c, &frame.slot_1ac);
                    call_ptr = GT_LOAD_P(void, frame.slot_1ac) + (-0xc);
                    if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1ac), gen_arru32_00570fd0))
                    {
                      FUN_0038142c(call_ptr, &frame.slot_2b0);
                    }
                    call_ptr = GT_LOAD_P(void, frame.slot_1b0) + (-0xc);
                    delta = frame.slot_50;
                    if (call_ptr != gen_arru32_00570fd0)
                    {
                      delta = FUN_643a_0035c804(GT_LOAD_P(void, frame.slot_1b0) + (-4), 0xffffffff);
                      if (delta < 1)
                      {
                        FUN_0038142c(call_ptr, &frame.slot_2b1);
                        delta = frame.slot_50;
                      }
                      else
                      {
                        delta = frame.slot_50;
                      }
                    }
                  }
                }
              }
            }
          }
        }
        goto label_8;
      }
      delta = FUN_00331fd8(cursor, gen_arru8_004aacf4);
      if ((delta == 0) || ((delta = FUN_e30a_00331fd8(cursor, gen_tbl_004aacf0), delta == 0)))
      {
        aux_ptr = (void *) FUN_00344cfc(gen_arru8_0056550c);
        delta = FUN_00331fd8(aux_ptr, gen_arru8_004aacf4);
        if (delta == 0)
        {
          FUN_00385124(&frame.slot_1b8, &frame.slot_a8, &frame.slot_a0);
          aux_ptr = (void *) FUN_00344cfc(gen_arru8_0056550c);
          FUN_00384f44(&frame.slot_1b4, &frame.slot_1b8);
          result = FUN_00331f60(aux_ptr);
          fn_str_basic_string_append_003ead1c(&frame.slot_1b4, aux_ptr, result);
          FUN_003815e0(&frame.slot_9c, &frame.slot_1b4);
          call_ptr = GT_LOAD_P(void, frame.slot_1b4) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1b4), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2b2);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_1b8) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1b8), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2b3);
          }
          goto label_10;
        }
        FUN_00381eb8(&frame.slot_1c0, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_278);
        FUN_002692d4(&frame.slot_1bc, &frame.slot_1c0);
        object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1bc);
        if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1bc) == 0)
        {
          FUN_00257b7c(gen_str_004aac58);
        }
        item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1bc)))[0]);
        aux_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr)));
        call_result = FUN_0036cf28(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)));
        call_result = FUN_0036d328((s32) call_result, (s32) (((u64) call_result) >> 0x20), 0, 0x3fe00000);
        aux_ptr = (void *) FUN_0036ddc8((s32) call_result, (s32) (((u64) call_result) >> 0x20));
        FUN_0033367c(frame.slot_98, 0x40, gen_arru8_004aac60, aux_ptr);
        FUN_002579ec(&frame.slot_1bc);
        call_ptr = GT_LOAD_P(void, frame.slot_1c0) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1c0), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2b4);
        }
        FUN_00381eb8(&frame.slot_1c8, frame.slot_98, &frame.slot_279);
        FUN_00385124(&frame.slot_1c4, &frame.slot_1c8, &frame.slot_a0);
        FUN_003815e0(&frame.slot_9c, &frame.slot_1c4);
        call_ptr = GT_LOAD_P(void, frame.slot_1c4) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1c4), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2b5);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_1c8) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1c8), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2b6);
        }
        aux_ptr = (void *) FUN_00344cfc(gen_arru8_0056550c);
        result = FUN_00331f60(aux_ptr);
        label_9:
        fn_str_basic_string_append_2998_003ead1c(&frame.slot_9c, aux_ptr, result);

        delta = frame.slot_50;
        goto label_8;
      }
      delta = FUN_00331fd8(cursor, gen_arru8_004aacfc);
      if ((delta == 0) || ((delta = FUN_00331fd8(cursor, gen_arru8_004aacf8), delta == 0)))
      {
        aux_ptr = (void *) FUN_00344e10(gen_arrs32_0056550c);
        state = FUN_00331fd8(aux_ptr, gen_arru8_004aacfc);
        delta = frame.slot_50;
        if (state == 0)
        {
          delta = 0;
        }
        FUN_00381eb8(&frame.slot_1d0, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_27a);
        FUN_002692d4(&frame.slot_1cc, &frame.slot_1d0);
        object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1cc);
        if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1cc) == 0)
        {
          FUN_00257b7c(gen_str_004aac58);
        }
        node_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1cc)))[0]);
        value_f = GT_LOAD_FN(Vcall_00243638_1, node_ptr->ptr_54)(object_ptr);
        aux_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_00345150(GenMulF(value_f, 1000.0f), gen_arrs32_0056550c)));
        FUN_002579ec(&frame.slot_1cc);
        call_ptr = GT_LOAD_P(void, frame.slot_1d0) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1d0), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2b7);
        }
        call_result = FUN_0036cf28(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)));
        FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aac70, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
        FUN_00381eb8(&frame.slot_1dc, frame.slot_98, &frame.slot_27b);
        FUN_002433d0(&frame.slot_1d8, &frame.slot_1dc);
        FUN_00385124(&frame.slot_1d4, &frame.slot_1d8, &frame.slot_a0);
        FUN_003815e0(&frame.slot_9c, &frame.slot_1d4);
        call_ptr = GT_LOAD_P(void, frame.slot_1d4) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1d4), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2b8);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_1d8) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1d8), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2b9);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_1dc) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1dc), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2ba);
        }
        aux_ptr = (void *) FUN_00344e10(gen_arrs32_0056550c);
        result = FUN_00331f60(aux_ptr);
        fn_str_basic_string_append_003ead1c(&frame.slot_9c, aux_ptr, result);
        goto label_8;
      }
      delta = FUN_00331fd8(cursor, gen_arru8_004aad04);
      if ((delta == 0) || ((delta = FUN_00331fd8(cursor, gen_arru8_004aad00), delta == 0)))
      {
        aux_ptr = (void *) FUN_00344e44(gen_arrs32_0056550c);
        delta = FUN_00331fd8(aux_ptr, gen_arru8_004aad04);
        if (delta != 0)
        {
          FUN_00381eb8(&frame.slot_1f0, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_27c);
          FUN_002692d4(&frame.slot_1ec, &frame.slot_1f0);
          object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1ec);
          if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1ec) == 0)
          {
            FUN_00257b7c(gen_str_004aac58);
          }
          item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_1ec)))[0]);
          aux_ptr = (void *) ((__INTPTR_TYPE__) gt_fpu_bits(GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr)));
          aux_ptr = (void *) gt_ptr_from_u32(gt_fpu_bits(FUN_003451a8(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)), gen_arrs32_0056550c)));
          FUN_002579ec(&frame.slot_1ec);
          call_ptr = GT_LOAD_P(void, frame.slot_1f0) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1f0), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2be);
          }
          call_result = FUN_0036cf28(gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)));
          FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aac70, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
          FUN_00381eb8(&frame.slot_1fc, frame.slot_98, &frame.slot_27d);
          FUN_002433d0(&frame.slot_1f8, &frame.slot_1fc);
          FUN_00385124(&frame.slot_1f4, &frame.slot_1f8, &frame.slot_a0);
          FUN_003815e0(&frame.slot_9c, &frame.slot_1f4);
          call_ptr = GT_LOAD_P(void, frame.slot_1f4) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1f4), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2bf);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_1f8) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1f8), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2c0);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_1fc) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1fc), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2c1);
          }
          aux_ptr = (void *) FUN_00344e44(gen_arrs32_0056550c);
          result = FUN_00331f60(aux_ptr);
          goto label_9;
        }
        FUN_002433d0(&frame.slot_1e8, &frame.slot_a8);
        FUN_00385124(&frame.slot_1e4, &frame.slot_1e8, &frame.slot_a0);
        aux_ptr = (void *) FUN_00344e44(gen_arrs32_0056550c);
        FUN_00384f44(&frame.slot_1e0, &frame.slot_1e4);
        result = FUN_00331f60(aux_ptr);
        fn_str_basic_string_append_003ead1c(&frame.slot_1e0, aux_ptr, result);
        FUN_003815e0(&frame.slot_9c, &frame.slot_1e0);
        call_ptr = GT_LOAD_P(void, frame.slot_1e0) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1e0), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2bb);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_1e4) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1e4), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2bc);
        }
        call_ptr = GT_LOAD_P(void, frame.slot_1e8) + (-0xc);
        if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_1e8), gen_arru32_00570fd0))
        {
          FUN_0038142c(call_ptr, &frame.slot_2bd);
        }
      }
      else
      {
        delta = FUN_00331fd8(cursor, gen_arru8_004aad18);
        if ((delta == 0) || ((delta = FUN_00331fd8(cursor, gen_arru8_004aad08), delta == 0)))
        {
          aux_ptr = (void *) FUN_00344e44(gen_arrs32_0056550c);
          delta = FUN_00331fd8(aux_ptr, gen_arru8_004aad0c);
          if (delta == 0)
          {
            FUN_00381eb8(&frame.slot_204, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_27e);
            FUN_002692d4(&frame.slot_200, &frame.slot_204);
            object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_200);
            if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_200) == 0)
            {
              FUN_00257b7c(gen_str_004aac58);
            }
            item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_200)))[0]);
            value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
            value_f = GenDivF(value_f, 2.54f);
            FUN_002579ec(&frame.slot_200);
            call_ptr = GT_LOAD_P(void, frame.slot_204) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_204), gen_arru32_00570fd0))
            {
              FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_2c2);
            }
            call_result = FUN_0036cf28(value_f);
            FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aac70, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
            FUN_00381eb8(&frame.slot_210, frame.slot_98, &frame.slot_27f);
            FUN_002433d0(&frame.slot_20c, &frame.slot_210);
            FUN_00385124(&frame.slot_208, &frame.slot_20c, &frame.slot_a0);
            FUN_003815e0(&frame.slot_9c, &frame.slot_208);
            call_ptr = GT_LOAD_P(void, frame.slot_208) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_208), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_2c3);
            }
            call_ptr = GT_LOAD_P(void, frame.slot_20c) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_20c), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_2c4);
            }
            call_ptr = GT_LOAD_P(void, frame.slot_210) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_210), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_2c5);
            }
            goto label_11;
          }
          FUN_00385124(&frame.slot_218, &frame.slot_a8, &frame.slot_a0);
          FUN_00384f44(&frame.slot_214, &frame.slot_218);
          fn_str_basic_string_append_003ead1c(&frame.slot_214, gen_arru8_004aad18, 2);
          FUN_003815e0(&frame.slot_9c, &frame.slot_214);
          call_ptr = GT_LOAD_P(void, frame.slot_214) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_214), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2c6);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_218) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_218), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2c7);
          }
        }
        else
        {
          delta = FUN_00331fd8(cursor, gen_arru8_004aad20);
          if (delta != 0)
          {
            delta = FUN_00331fd8(cursor, gen_arru8_004aad1c);
            if (delta != 0)
            {
              FUN_002433d0(&frame.slot_244, &frame.slot_a8);
              FUN_00385124(&frame.slot_240, &frame.slot_244, &frame.slot_a0);
              FUN_00385124(&frame.slot_23c, &frame.slot_240, &frame.slot_a4);
              FUN_003815e0(&frame.slot_9c, &frame.slot_23c);
              call_ptr = GT_LOAD_P(void, frame.slot_23c) + (-0xc);
              if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_23c), gen_arru32_00570fd0))
              {
                FUN_0038142c(call_ptr, &frame.slot_2cf);
              }
              call_ptr = GT_LOAD_P(void, frame.slot_240) + (-0xc);
              if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_240), gen_arru32_00570fd0))
              {
                FUN_0038142c(call_ptr, &frame.slot_2d0);
              }
              call_ptr = GT_LOAD_P(void, frame.slot_244) + (-0xc);
              if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_244), gen_arru32_00570fd0))
              {
                FUN_0038142c(call_ptr, &frame.slot_2d1);
              }
              goto label_10;
            }
          }
          aux_ptr = (void *) FUN_00344e44(gen_arrs32_0056550c);
          delta = FUN_00331fd8(aux_ptr, gen_arru8_004aad0c);
          if (delta == 0)
          {
            FUN_00381eb8(&frame.slot_220, GT_LOAD_P(u8, frame.slot_a8), &frame.slot_280);
            FUN_002692d4(&frame.slot_21c, &frame.slot_220);
            object_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_21c);
            if (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_21c) == 0)
            {
              FUN_00257b7c(gen_str_004aac58);
            }
            item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(VtableObject_p2r9g_b09_00_004aace4, frame.slot_21c)))[0]);
            value_f = GT_LOAD_FN(Vcall_00243638_1, item_ptr->ptr_54)(object_ptr);
            value_f = GenDivF(value_f, 25.4f);
            FUN_002579ec(&frame.slot_21c);
            call_ptr = GT_LOAD_P(void, frame.slot_220) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_220), gen_arru32_00570fd0))
            {
              FUN_2e56_0038142c(value_f, call_ptr, &frame.slot_2c8);
            }
            call_result = FUN_0036cf28(value_f);
            FUN_56fb_0033367c(frame.slot_98, 0x40, gen_arru8_004aac70, 0, (u32) call_result, (u32) (((u64) call_result) >> 32));
            FUN_00381eb8(&frame.slot_22c, frame.slot_98, &frame.slot_281);
            FUN_002433d0(&frame.slot_228, &frame.slot_22c);
            FUN_00385124(&frame.slot_224, &frame.slot_228, &frame.slot_a0);
            FUN_003815e0(&frame.slot_9c, &frame.slot_224);
            call_ptr = GT_LOAD_P(void, frame.slot_224) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_224), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_2c9);
            }
            call_ptr = GT_LOAD_P(void, frame.slot_228) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_228), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_2ca);
            }
            call_ptr = GT_LOAD_P(void, frame.slot_22c) + (-0xc);
            if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_22c), gen_arru32_00570fd0))
            {
              FUN_0038142c(call_ptr, &frame.slot_2cb);
            }
            label_11:
            fn_str_basic_string_append_2998_003ead1c(&frame.slot_9c, gen_str_004aad10, 6);

            delta = frame.slot_50;
            goto label_8;
          }
          FUN_002433d0(&frame.slot_238, &frame.slot_a8);
          FUN_00385124(&frame.slot_234, &frame.slot_238, &frame.slot_a0);
          FUN_00384f44(&frame.slot_230, &frame.slot_234);
          fn_str_basic_string_append_003ead1c(&frame.slot_230, gen_arru8_004aad20, 2);
          FUN_003815e0(&frame.slot_9c, &frame.slot_230);
          call_ptr = GT_LOAD_P(void, frame.slot_230) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_230), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2cc);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_234) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_234), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2cd);
          }
          call_ptr = GT_LOAD_P(void, frame.slot_238) + (-0xc);
          if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_238), gen_arru32_00570fd0))
          {
            FUN_0038142c(call_ptr, &frame.slot_2ce);
          }
        }
      }
    }
    label_10:
    FUN_6016_00381eb8(&frame.slot_c4, GT_LOAD_P(u8, frame.slot_9c), &frame.slot_282);

    call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_9c) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_9c), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_2d8);
    }
    call_ptr = GT_LOAD_P(void, frame.slot_a0) + (-0xc);
    if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_a0), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_2d9);
    }
    FUN_00385054(&frame.slot_b0, &frame.slot_c4);
    call_ptr = GT_LOAD_P(void, frame.slot_c4) + (-0xc);
    if (GenNeedsDestroy(GT_LOAD_P(void, frame.slot_c4), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_2da);
    }
    call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_a4) + (-0xc));
    count = offset + 1;
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_a4), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_2db);
    }
    call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_a8), gen_arru32_00570fd0))
    {
      FUN_0038142c(call_ptr, &frame.slot_2dc);
    }
    scan_ptr = (void *) (GT_LOAD_P(s8, frame.slot_ac) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(s8, frame.slot_ac), gen_arrs8_00570fd0))
    {
      FUN_0038142c(scan_ptr, &frame.slot_2dd);
    }
  }
  while (1);
}
