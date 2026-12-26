/* GT PSP EBOOT 0x0045bbac - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
extern u8 gen_data_004b17f9[];
extern u8 gen_data_004b1802[];
extern u8 gen_data_004b180d[];

u64 fn_str_h_m_s_0045bbac(u32 value, GenObj_rest19_arg1_29a010 *object2, GenObj_rest19_arg1_29a010 *object3, GenObj_rest19_arg3_d4766d *value4, u32 *object5, void *value6, s32 value7)
{
  GenFrame_0045bbac frame GT_FRAME_INIT; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  void *owner;
  u8 offset;
  u64 result;
  s8 state;
  u32 offset2;
  GenObj_rest19_0045bbac_ptr *entry;
  GenObj_rest19_0045bbac_ptr2 *entry2;
  u32 state2;
  u32 offset3;
  u8 state3;
  GenObj_rest19_0045bbac_tmp5 *entry3;
  u32 result2;
  u8 *handle;
  u8 *handle2;
  GenObj_rest19_0045bbac_tmp7 *entry4;
  u64 result3;
  u64 result4;
  frame.f_218 = ((((u64) R8U_A((void *) GT_LOAD_P(void, object2->f_0))) & ((u64) 4294967295u)) << 0) | ((((u64) object2->f_4) & ((u64) 4294967295u)) << 32);
  GT_STORE_P(frame.f_220 , GT_LOAD_P(void, object3->f_0));
  frame.f_21c = object3->f_4;
  frame.f_48 = value;
  GT_STORE_P(frame.f_44 , value6);
  frame.f_40 = value7;
  offset2 = gen_callee_acb036_003582b0(gen_arrs32_00573478);
  if ((R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_1, value4->f_6c)->f_8) <= offset2) || ((entry4 = GT_LOAD_P(void, *((GT_PTR32(void) *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_1, value4->f_6c)->f_4_ptr)) + (offset2 * 4))))), entry4 == 0)))
  {
    gen_callee_0bbefe_003569fc();
  }
  entry = gen_callee_5f7f43_00360c80(&value4->f_6c);
  offset2 = 0;
  frame.f_3c = gen_callee_b6f245_fix73783f_00331f60(R8U_P(frame.f_40));
  result4 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) ((u32) frame.f_60));
  result = (((u64) ((((u64) frame.f_218) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
  label_1:
  frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result >> 0x20))) & ((u64) 4294967295u)) << 32);

  frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);
  offset3 = 0xffffffff;
  if ((((s32 *) R8U_P(R8U_P(frame.f_218))) != 0) && ((offset3 = (((u64) frame.f_218) >> 32) & 4294967295u, ((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffff)))
  {
    if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
    {
      offset3 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
      frame.f_218 = result;
    }
    else
    {
      frame.f_60 = result4;
      offset3 = GT_LOAD_FN(GenVfn_0045bbac_1, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_24)((s32 *) R8U_P(R8U_P(frame.f_218)));
      frame.f_218 = result;
      result4 = frame.f_60;
    }
    result = (((u64) offset3) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
    if (offset3 == 0xffffffff)
    {
      result = frame.f_218 & 0xffffffff00000000;
    }
  }
  state2 = 0xffffffff;
  if (GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220) != 0)
  {
    state2 = frame.f_21c;
    if (frame.f_21c == 0xffffffff)
    {
      if (R8U_A(GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220)->f_8)) < R8U_A(GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220)->f_c)))
      {
        state2 = *((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220)->f_8));
      }
      else
      {
        frame.f_218 = result;
        frame.f_60 = result4;
        state2 = GT_LOAD_FN(GenVfn_0045bbac_3, GT_LOAD_P(GenVt_0045bbac_obj2, ((GenObj_rest19_0045bbac_obj2 *) GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220))->f_0)->f_24)(GT_LOAD_P(void, frame.f_220));
        result = frame.f_218;
        result4 = frame.f_60;
      }
      if (state2 == 0xffffffff)
      {
        GT_STORE_P(frame.f_220 , 0);
      }
      else
      {
        frame.f_21c = state2;
      }
    }
  }
  if (offset3 == 0xffffffff)
  {
    if (state2 == 0xffffffff)
    {
      return result;
    }
  }
  else
    if (state2 != 0xffffffff)
  {
    return result;
  }
  if (frame.f_3c <= offset2)
  {
    return result;
  }
  if ((*object5) != 0)
  {
    return result;
  }
  handle2 = (u8 *) R8U_P(R8U_P(frame.f_40 + offset2));
  offset = *handle2;
  entry3 = R8U_P((s32) (*((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + offset) + 0x11d)))));
  frame.f_218 = result;
  frame.f_60 = result4;
  if (entry3 == 0)
  {
    entry3 = (void *) GT_LOAD_FN(GenVfn_0045bbac_4, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_20)(entry, (s32) ((s8) offset), 0);
    if (entry3 != 0)
    {
      *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + offset) + 0x11d))) = (s8) R8U_A(entry3);
      goto label_2;
    }
    state = '\0';
    result = frame.f_218;
  }
  else
  {
    label_2:
    state = (s8) R8U_A(entry3);

    result = frame.f_218;
  }
  frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result >> 0x20))) & ((u64) 4294967295u)) << 32);
  frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);
  frame.f_218 = result;
  if (state != '%')
  {
    offset = *handle2;
    state3 = 0xff;
    result4 = frame.f_60;
    if ((((s32 *) R8U_P(R8U_P(frame.f_218))) != 0) && ((state3 = (u8) (result >> 0x20), ((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffffu)))
    {
      if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
      {
        offset3 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
      }
      else
      {
        offset3 = GT_LOAD_FN(GenVfn_0045bbac_1, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_24)((s32 *) R8U_P(R8U_P(frame.f_218)));
        frame.f_218 = result;
        result4 = frame.f_60;
      }
      result = (((u64) offset3) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
      if (offset3 == 0xffffffff)
      {
        state3 = 0xff;
        result = frame.f_218 & 0xffffffff00000000;
      }
      else
      {
        state3 = (u8) offset3;
      }
    }
    frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result4 >> 0x20))) & ((u64) 4294967295u)) << 32);
    frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 0))) | ((((u64) ((u32) result4)) & ((u64) 4294967295u)) << 0);
    frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result >> 0x20))) & ((u64) 4294967295u)) << 32);
    frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);
    offset3 = offset2;
    if (offset != state3)
    {
      *object5 = (*object5) | 4;
      result4 = (((u64) ((((u64) frame.f_218) >> 32) & 4294967295u)) << 32) | ((u32) ((u32) frame.f_60));
      result = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
      goto label_3;
    }
    if (((s32 *) R8U_P(R8U_P(frame.f_218))) == 0)
    {
      offset2 = offset2 + 1;
    }
    else
    {
      offset2 = *((u32 *) R8U_P(R8U_P(((s32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218)))) + 8)));
      label_4:
      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);

      if (offset2 < ((u32) ((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))
      {
        ((s32 *) R8U_P(R8U_P(frame.f_218)))[2] = offset2 + 1;
      }
      else
      {
        frame.f_60 = result4;
        GT_LOAD_FN(GenVfn_0045bbac_2, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_28)((s32 *) R8U_P(R8U_P(frame.f_218)));
        frame.f_218 = result;
        result4 = frame.f_60;
      }
      offset2 = offset3 + 1;
      result = (((u64) 0xffffffff) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
    }
    goto label_1;
  }
  offset3 = offset2 + 1;
  offset = *((u8 *) R8U_P(R8U_P(frame.f_40 + offset3)));
  state = *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + offset) + 0x11d)));
  if (state == '\0')
  {
    entry3 = (void *) GT_LOAD_FN(GenVfn_0045bbac_4, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_20)(entry, (s32) ((s8) offset), 0);
    state = (s8) R8U_A(entry3);
    if (entry3 != 0)
    {
      *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + offset) + 0x11d))) = state;
    }
  }
  entry3 = R8U_P((s32) state);
  frame.f_230 = 0;
  if ((R8U_A(entry3) == 0x45) || (R8U_A(entry3) == 0x4f))
  {
    offset3 = offset2 + 2;
    offset = *((u8 *) R8U_P(R8U_P(frame.f_40 + offset3)));
    state = *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + offset) + 0x11d)));
    if (state == '\0')
    {
      entry3 = (void *) GT_LOAD_FN(GenVfn_0045bbac_4, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_20)(entry, (s32) ((s8) offset), 0);
      state = (s8) R8U_A(entry3);
      if (entry3 != 0)
      {
        entry3 = R8U_P((s32) state);
        *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + offset) + 0x11d))) = state;
        result = frame.f_218;
        goto label_5;
      }
    }
    entry3 = R8U_P((s32) state);
    result = frame.f_218;
  }
  else
  {
    result = frame.f_218;
  }
  label_5:
  frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result >> 0x20))) & ((u64) 4294967295u)) << 32);

  frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);
  state = (s8) (result >> 0x20);
  result4 = frame.f_60;
  frame.f_218 = result;
  switch (R8U_A(entry3))
  {
    case 0x41:
      entry3 = (void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_3, entry4->f_8);
      frame.f_1e8 = entry3->f_2c;
      frame.f_1e4 = entry3->f_30;
      frame.f_1e0 = entry3->f_34;
      frame.f_1dc = entry3->f_38;
      frame.f_1d8 = entry3->f_3c;
      frame.f_1d4 = entry3->f_40;
      frame.f_1d0 = entry3->f_44;
      result4 = gen_callee_14ef4d_fix4dbf9e_004584b4(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0x18), &frame.f_1e8, 7, value4, object5);
      break;

    case 0x42:
      entry3 = (void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_3, entry4->f_8);
      frame.f_19c = entry3->f_64;
      frame.f_198 = entry3->f_68;
      frame.f_194 = entry3->f_6c;
      frame.f_190 = entry3->f_70;
      frame.f_18c = entry3->f_74;
      frame.f_188 = entry3->f_78;
      frame.f_184 = entry3->f_7c;
      frame.f_180 = entry3->f_80;
      frame.f_17c = entry3->f_84;
      frame.f_178 = entry3->f_88;
      frame.f_174 = entry3->f_8c;
      frame.f_170 = entry3->f_90;
      result4 = gen_callee_14ef4d_fix4dbf9e_004584b4(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0x10), &frame.f_19c, 0xc, value4, object5);
      break;

    case 0x43:

    case 0x79:
      result4 = gen_callee_e51a68_fix813302_00458160(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0x14), 0, 99, 2, value4, object5);
      break;

    case 0x44:
      handle = frame.f_210;
      if (((s8) entry->f_1c) == '\x01')
    {
      gen_callee_50e2f2_00375a88(handle, gen_str_004b17f0, 9);
    }
    else
    {
      if (((s8) entry->f_1c) == '\0')
      {
        entry3 = 0;
        do
        {
          frame.f_16c[R8U_A(entry3)] = (s8) R8U_A(entry3);
          entry3 = R8U_P(R8U_A((void *) entry3) + 1);
        }
        while (R8U_A(entry3) != 0x100);
        GT_LOAD_FN(GenVfn_0045bbac_5, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_1c)(entry, frame.f_16c, R8U_A((void *) frame.f_16c) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
        entry->f_1c_u8 = 1;
        entry3 = gen_callee_0e0034_00332170(frame.f_16c, ((s32) R8U_A(entry)) + 0x1d, 0x100);
        if (entry3 == 0)
        {
          entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
        }
        else
        {
          entry->f_1c_u8 = 2;
          entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
        }
      }
      else
      {
        entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
      }
      handle = frame.f_210;
      GT_LOAD_FN(GenVfn_0045bbac_6, ((GenVt_0045bbac_tmp5 *) entry3)->f_1c)(entry, gen_str_004b17f0, gt_u32_from_ptr(gen_data_004b17f9), handle);
    }
      goto label_6;

    case 0x45:

    case 0x46:

    case 0x47:

    case 0x4a:

    case 0x4b:

    case 0x4c:

    case 0x4e:

    case 0x4f:

    case 0x50:

    case 0x51:

    case 0x55:

    case 0x56:

    case 0x57:

    case 0x5b:

    case 0x5c:

    case 0x5d:

    case 0x5e:

    case 0x5f:

    case 0x60:

    case 0x66:

    case 0x67:

    case 0x69:

    case 0x6a:

    case 0x6b:

    case 0x6c:

    case 0x6f:

    case 0x70:

    case 0x71:

    case 0x72:

    case 0x73:

    case 0x75:

    case 0x76:

    case 0x77:
      goto label_7;

    case 0x48:
      result4 = gen_callee_e51a68_fix813302_00458160(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 8), 0, 0x17, 2, value4, object5);
      break;

    case 0x49:
      result4 = gen_callee_e51a68_fix813302_00458160(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 8), 1, 0xc, 2, value4, object5);
      break;

    case 0x4d:
      result4 = gen_callee_e51a68_fix813302_00458160(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 4), 0, 0x3b, 2, value4, object5);
      break;

    case 0x52:
      handle = frame.f_210;
      if (((s8) entry->f_1c) == '\x01')
    {
      gen_callee_50e2f2_00375a88(handle, gen_str_004b17fc, 6);
    }
    else
    {
      if (((s8) entry->f_1c) == '\0')
      {
        entry3 = 0;
        do
        {
          frame.f_16c[R8U_A(entry3)] = (s8) R8U_A(entry3);
          entry3 = R8U_P(R8U_A((void *) entry3) + 1);
        }
        while (R8U_A(entry3) != 0x100);
        GT_LOAD_FN(GenVfn_0045bbac_5, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_1c)(entry, frame.f_16c, R8U_A((void *) frame.f_16c) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
        entry->f_1c_u8 = 1;
        entry3 = gen_callee_0e0034_00332170(frame.f_16c, ((s32) R8U_A(entry)) + 0x1d, 0x100);
        if (entry3 == 0)
        {
          entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
        }
        else
        {
          entry->f_1c_u8 = 2;
          entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
        }
      }
      else
      {
        entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
      }
      handle = frame.f_210;
      GT_LOAD_FN(GenVfn_0045bbac_6, ((GenVt_0045bbac_tmp5 *) entry3)->f_1c)(entry, gen_str_004b17fc, gt_u32_from_ptr(gen_data_004b1802), handle);
    }
      goto label_6;

    case 0x53:
      result4 = gen_callee_774351_00458160(frame.f_48, &frame.f_218, &frame.f_220, GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44), 0, 0x3d, 2, value4, object5);
      break;

    case 0x54:
      handle = frame.f_210;
      if (((s8) entry->f_1c) == '\x01')
    {
      gen_callee_50e2f2_00375a88(handle, gen_str_004b1804, 9);
    }
    else
    {
      if (((s8) entry->f_1c) == '\0')
      {
        entry3 = 0;
        do
        {
          frame.f_16c[R8U_A(entry3)] = (s8) R8U_A(entry3);
          entry3 = R8U_P(R8U_A((void *) entry3) + 1);
        }
        while (R8U_A(entry3) != 0x100);
        GT_LOAD_FN(GenVfn_0045bbac_5, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_1c)(entry, frame.f_16c, R8U_A((void *) frame.f_16c) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
        entry->f_1c_u8 = 1;
        entry3 = gen_callee_0e0034_00332170(frame.f_16c, ((s32) R8U_A(entry)) + 0x1d, 0x100);
        if (entry3 == 0)
        {
          entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
        }
        else
        {
          entry->f_1c_u8 = 2;
          entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
        }
      }
      else
      {
        entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
      }
      handle = frame.f_210;
      GT_LOAD_FN(GenVfn_0045bbac_6, ((GenVt_0045bbac_tmp5 *) entry3)->f_1c)(entry, gen_str_004b1804, gt_u32_from_ptr(gen_data_004b180d), handle);
    }
      goto label_6;

    case 0x58:
      handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_3, entry4->f_8)->f_10);
      goto label_6;

    case 0x59:
      result4 = gen_callee_e51a68_00458160(frame.f_48, &frame.f_218, &frame.f_220, &frame.f_230, 0, 9999, 4, value4, object5);
      result = result4;
      if ((*object5) != 0)
      goto label_3;
      offset2 = offset3 + 1;
      GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)->f_14 = R8U_P(frame.f_230 + (-0x76c));
      goto label_1;

    case 0x5a:
      offset2 = 0xffffffff;
      if ((((s32 *) R8U_P(R8U_P(frame.f_218))) != 0) && ((offset2 = (u32) state, ((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffffu)))
    {
      if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
      {
        offset2 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
      }
      else
      {
        offset2 = GT_LOAD_FN(GenVfn_0045bbac_1, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_24)((s32 *) R8U_P(R8U_P(frame.f_218)));
        frame.f_218 = result;
        result4 = frame.f_60;
      }
      result = (((u64) offset2) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
      if (offset2 == 0xffffffff)
      {
        offset2 = 0xffffffff;
        result = frame.f_218 & 0xffffffff00000000;
      }
      else
      {
        offset2 = (u32) ((s8) offset2);
      }
    }
      if (((*((u8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry->f_18)) + (offset2 & 0xff))))) & 1) == 0)
    {
      state2 = *object5;
      goto label_8;
    }
      frame.f_218 = result;
      frame.f_60 = result4;
      result3 = gen_callee_9a5494_004584b4(frame.f_48, &frame.f_218, &frame.f_220, frame.f_22c, gen_tbl_004dce1c, 0xe, value4, object5);
      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
      entry2 = (GenObj_rest19_0045bbac_ptr2 *) R8U_P(R8U_P(result3));
      result = (((u64) 0xffffffff) << 32) | ((u32) R8U_A(entry2));
      if (entry2 != 0)
    {
      result = result3;
      if (((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffff)
      {
        if (R8U_A((void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_2, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
        {
          offset2 = (u32) R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_2, entry2->f_8)->f_0);
          result4 = result3;
        }
        else
        {
          frame.f_60 = result3;
          frame.f_218 = result3;
          offset2 = GT_LOAD_FN(GenVfn_0045bbac_3, GT_LOAD_P(GenVt_0045bbac_ptr2, entry2->f_0)->f_24)(entry2);
          result3 = frame.f_60;
          result4 = frame.f_218;
        }
        frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result4 >> 0x20))) & ((u64) 4294967295u)) << 32);
        frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result4)))) & ((u64) 4294967295u)) << 0);
        frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
        frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 0))) | ((((u64) ((u32) result3)) & ((u64) 4294967295u)) << 0);
        result3 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
        result = (((u64) offset2) << 32) | ((u32) ((u32) frame.f_60));
        if (offset2 == 0xffffffff)
        {
          result3 = ((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 0x20;
          result = (((u64) offset2) << 32) | ((u32) ((u32) frame.f_60));
        }
        else
        {
          frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) offset2) & ((u64) 4294967295u)) << 32);
        }
      }
    }
      frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result3)))) & ((u64) 4294967295u)) << 0);
      frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 0))) | ((((u64) ((u32) result)) & ((u64) 4294967295u)) << 0);
      offset2 = 0xffffffff;
      if (GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220) != 0)
    {
      offset2 = frame.f_21c;
      if (frame.f_21c == 0xffffffff)
      {
        if (R8U_A(GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220)->f_8)) < R8U_A(GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220)->f_c)))
        {
          offset2 = *((u8 *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220)->f_8));
        }
        else
        {
          offset2 = GT_LOAD_FN(GenVfn_0045bbac_3, GT_LOAD_P(GenVt_0045bbac_obj2, ((GenObj_rest19_0045bbac_obj2 *) GT_LOAD_P(GenObj_rest19_0045bbac_obj2, frame.f_220))->f_0)->f_24)(GT_LOAD_P(void, frame.f_220));
          result3 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
        }
        if (offset2 == 0xffffffff)
        {
          GT_STORE_P(frame.f_220 , 0);
        }
        else
        {
          frame.f_21c = offset2;
        }
      }
    }
      frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result3)))) & ((u64) 4294967295u)) << 0);
      result4 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) ((u32) frame.f_60));
      if (((s32) (result >> 0x20)) == (-1))
    {
      if (offset2 != 0xffffffff)
      {
        offset2 = *object5;
        goto label_9;
      }
    }
    else
      if (offset2 == 0xffffffff)
    {
      offset2 = *object5;
      label_9:
      if (offset2 == 0)
      {
        if (frame.f_22c[0] == 0)
        {
          entry3 = R8U_P(-1);
          if (((s32 *) R8U_P(R8U_P(frame.f_218))) != 0)
          {
            entry3 = R8U_P((s32) ((s8) ((((u64) frame.f_218) >> 32) & 4294967295u)));
            if (((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffff)
            {
              if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
              {
                offset2 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
              }
              else
              {
                offset2 = GT_LOAD_FN(GenVfn_0045bbac_1, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_24)((void *) R8U_P(R8U_P(frame.f_218)));
                result3 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
              }
              if (offset2 == 0xffffffff)
              {
                entry3 = R8U_P(-1);
                result3 = result3 & 0xffffffff00000000;
              }
              else
              {
                entry3 = R8U_P((s32) ((s8) offset2));
                frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) offset2) & ((u64) 4294967295u)) << 32);
              }
            }
          }
          frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
          frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result3)))) & ((u64) 4294967295u)) << 0);
          GT_STORE_P(frame.f_4c , entry3);
          if (((s8) entry->f_1c) == '\0')
          {
            entry3 = 0;
            handle = frame.f_16c;
            do
            {
              *handle = (s8) R8U_A(entry3);
              entry3 = R8U_P(R8U_A((void *) entry3) + 1);
              handle = R8U_P(R8U_A(frame.f_16c) + R8U_A(entry3));
            }
            while (R8U_A(entry3) != 0x100);
            GT_LOAD_FN(GenVfn_0045bbac_5, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_1c)(entry, frame.f_16c, R8U_A((void *) frame.f_16c) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
            entry->f_1c_u8 = 1;
            entry3 = gen_callee_0e0034_00332170(frame.f_16c, ((s32) R8U_A(entry)) + 0x1d, 0x100);
            if (entry3 == 0)
            {
              entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
            }
            else
            {
              entry->f_1c_u8 = 2;
              entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
            }
            state = GT_LOAD_FN(GenVfn_0045bbac_7, ((GenVt_0045bbac_tmp5 *) entry3)->f_18)(entry, 0x2d);
            result3 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
          }
          else
          {
            state = entry->f_4a;
          }
          frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
          frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result3)))) & ((u64) 4294967295u)) << 0);
          if (R8U_A(GT_LOAD_P(GenObj_rest19_0045bbac_tmp5, frame.f_4c)) != state)
          {
            entry3 = R8U_P(-1);
            if (((s32 *) R8U_P(R8U_P(frame.f_218))) != 0)
            {
              entry3 = R8U_P((s32) ((s8) ((((u64) frame.f_218) >> 32) & 4294967295u)));
              if (((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffff)
              {
                if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
                {
                  offset2 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
                }
                else
                {
                  offset2 = GT_LOAD_FN(GenVfn_0045bbac_1, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_24)((s32 *) R8U_P(R8U_P(frame.f_218)));
                  result3 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
                }
                if (offset2 == 0xffffffff)
                {
                  entry3 = R8U_P(-1);
                  result3 = result3 & 0xffffffff00000000;
                }
                else
                {
                  entry3 = R8U_P((s32) ((s8) offset2));
                  frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) offset2) & ((u64) 4294967295u)) << 32);
                }
              }
            }
            frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
            frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result3)))) & ((u64) 4294967295u)) << 0);
            GT_STORE_P(frame.f_50 , entry3);
            if (((s8) entry->f_1c) == '\0')
            {
              entry3 = 0;
              handle = frame.f_16c;
              do
              {
                *handle = (s8) R8U_A(entry3);
                entry3 = R8U_P(R8U_A((void *) entry3) + 1);
                handle = R8U_P(R8U_A(frame.f_16c) + R8U_A(entry3));
              }
              while (R8U_A(entry3) != 0x100);
              GT_LOAD_FN(GenVfn_0045bbac_5, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_1c)(entry, frame.f_16c, R8U_A(frame.f_16c) + 0x100, ((s32) R8U_A(entry)) + 0x1d);
              entry->f_1c_u8 = 1;
              entry3 = gen_callee_0e0034_00332170(frame.f_16c, ((s32) R8U_A(entry)) + 0x1d, 0x100);
              if (entry3 == 0)
              {
                entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
              }
              else
              {
                entry->f_1c_u8 = 2;
                entry3 = (void *) GT_LOAD_P(void, entry->f_0_ptr1);
              }
              state = GT_LOAD_FN(GenVfn_0045bbac_7, ((GenVt_0045bbac_tmp5 *) entry3)->f_18)(entry, 0x2b);
              result3 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
            }
            else
            {
              state = (s8) entry->f_48;
            }
            if (R8U_A(GT_LOAD_P(GenObj_rest19_0045bbac_tmp5, frame.f_50)) != state)
              goto label_10;
          }
          frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);
          frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result3)))) & ((u64) 4294967295u)) << 0);
          frame.f_218 = gen_callee_e51a68_00458160(frame.f_48, &frame.f_218, &frame.f_220, frame.f_22c, 0, 0x17, 2, value4, object5);
          frame.f_60 = frame.f_218;
          result4 = gen_callee_e51a68_00458160(frame.f_48, &frame.f_218, &frame.f_220, frame.f_22c, 0, 0x3b, 2, value4, object5);
          break;
        }
        offset2 = offset3 + 1;
        result = (((u64) ((((u64) frame.f_218) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
        goto label_1;
      }

    }
      label_10:
    frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result3 >> 0x20))) & ((u64) 4294967295u)) << 32);

      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result3)))) & ((u64) 4294967295u)) << 0);
      result4 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) ((u32) frame.f_60));
      offset2 = offset3 + 1;
      result = (((u64) ((((u64) frame.f_218) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
      goto label_1;

    case 0x61:
      entry3 = (void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_3, entry4->f_8);
      frame.f_204 = entry3->f_48;
      frame.f_200 = entry3->f_4c;
      frame.f_1fc = entry3->f_50;
      frame.f_1f8 = entry3->f_54;
      frame.f_1f4 = entry3->f_58;
      frame.f_1f0 = entry3->f_5c;
      frame.f_1ec = entry3->f_60;
      result4 = gen_callee_cd99ef_fix9ef09f_004584b4(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0x18), &frame.f_204, 7, value4, object5);
      break;

    case 0x62:

    case 0x68:
      entry3 = (void *) GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_3, entry4->f_8);
      frame.f_1cc = entry3->f_94;
      frame.f_1c8 = entry3->f_98;
      frame.f_1c4 = entry3->f_9c;
      frame.f_1c0 = entry3->f_a0;
      frame.f_1bc = entry3->f_a4;
      frame.f_1b8 = entry3->f_a8;
      frame.f_1b4 = entry3->f_ac;
      frame.f_1b0 = entry3->f_b0;
      frame.f_1ac = entry3->f_b4;
      frame.f_1a8 = entry3->f_b8;
      frame.f_1a4 = entry3->f_bc;
      frame.f_1a0 = entry3->f_c0;
      result4 = gen_callee_cd99ef_fix9ef09f_004584b4(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0x10), &frame.f_1cc, 0xc, value4, object5);
      break;

    case 99:
      handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_3, entry4->f_8)->f_18);
      goto label_6;

    case 100:
      result2 = 1;
      label_11:
    frame.f_218 = result;

      result4 = gen_callee_774351_fix7bc20d_00458160(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0xc), result2, 0x1f, 2, value4, object5);
      break;

    case 0x65:
      offset2 = 0xffffffff;
      if ((((s32 *) R8U_P(R8U_P(frame.f_218))) != 0) && ((offset2 = (u32) state, ((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffffu)))
    {
      if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
      {
        offset2 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
      }
      else
      {
        entry3 = GT_LOAD_P(void, *((GT_PTR32(void) *) R8U_P(R8U_P(frame.f_218))));
        offset2 = GT_LOAD_FN(GenVfn_0045bbac_3, ((GenVt_0045bbac_tmp5 *) entry3)->f_24)(R8U_P(R8U_P(frame.f_218)));
      }
      result = (((u64) offset2) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
      if (offset2 == 0xffffffff)
      {
        offset2 = 0xffffffff;
        result = frame.f_218 & 0xffffffff00000000;
      }
      else
      {
        offset2 = (u32) ((s8) offset2);
      }
    }
      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);
      if (((*((u8 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(void, entry->f_18)) + (offset2 & 0xff))))) & 8) == 0)
    {
      result2 = 10;
      goto label_11;
    }
      if (((s32 *) R8U_P(R8U_P(frame.f_218))) != 0)
    {
      if (((u32) ((s32 *) R8U_P(R8U_P(frame.f_218)))[2]) < ((u32) ((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))
      {
        ((s32 *) R8U_P(R8U_P(frame.f_218)))[2] = ((s32 *) R8U_P(R8U_P(frame.f_218)))[2] + 1;
      }
      else
      {
        entry3 = GT_LOAD_P(void, *((GT_PTR32(void) *) R8U_P(R8U_P(frame.f_218))));
        owner = R8U_P(R8U_P(frame.f_218));
        frame.f_218 = result;
        GT_LOAD_FN(GenVfn_0045bbac_8, ((GenVt_0045bbac_tmp5 *) entry3)->f_28)(owner);
      }
      result = (((u64) 0xffffffff) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
    }
      frame.f_218 = result;
      result4 = gen_callee_774351_fix7bc20d_00458160(frame.f_48, &frame.f_218, &frame.f_220, R8U_P(R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0xc), 1, 9, 1, value4, object5);
      break;

    case 0x6d:
      result4 = gen_callee_e51a68_00458160(frame.f_48, &frame.f_218, &frame.f_220, &frame.f_230, 1, 0xc, 2, value4, object5);
      result = result4;
      if ((*object5) == 0)
    {
      offset2 = offset3 + 1;
      *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44)) + 0x10))) = frame.f_230 + (-1);
    }
    else
    {
      label_3:
      frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result >> 0x20))) & ((u64) 4294967295u)) << 32);

      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);
      frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 32))) | ((((u64) ((u32) (result4 >> 0x20))) & ((u64) 4294967295u)) << 32);
      frame.f_60 = (((u64) frame.f_60) & (~(((u64) 4294967295u) << 0))) | ((((u64) ((u32) result4)) & ((u64) 4294967295u)) << 0);
      result4 = (((u64) ((((u64) frame.f_60) >> 32) & 4294967295u)) << 32) | ((u32) ((u32) frame.f_60));
      offset2 = offset3 + 1;
      result = (((u64) ((((u64) frame.f_218) >> 32) & 4294967295u)) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
    }
      goto label_1;

    case 0x6e:
      offset2 = 0xffffffff;
      if ((((s32 *) R8U_P(R8U_P(frame.f_218))) != 0) && ((offset2 = (u32) state, ((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffffu)))
    {
      if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
      {
        offset2 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
      }
      else
      {
        offset2 = GT_LOAD_FN(GenVfn_0045bbac_1, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_24)((s32 *) R8U_P(R8U_P(frame.f_218)));
        frame.f_218 = result;
      }
      result = (((u64) offset2) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
      if (offset2 == 0xffffffff)
      {
        offset2 = 0xffffffff;
        result = frame.f_218 & 0xffffffff00000000;
      }
      else
      {
        offset2 = (u32) ((s8) offset2);
      }
    }
      entry3 = R8U_P((s32) (*((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + (offset2 & 0xff)) + 0x11d)))));
      frame.f_218 = result;
      if (entry3 == 0)
    {
      entry3 = (void *) GT_LOAD_FN(GenVfn_0045bbac_4, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_20)(entry, offset2, 0);
      if (entry3 != 0)
      {
        *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + (offset2 & 0xff)) + 0x11d))) = (s8) R8U_A(entry3);
        goto label_12;
      }
      state = '\0';
      result = frame.f_218;
      result4 = frame.f_60;
    }
    else
    {
      label_12:
      state = (s8) R8U_A(entry3);

      result = frame.f_218;
      result4 = frame.f_60;
    }
      if (state != '\n')
    {
      state2 = *object5;
      goto label_8;
    }
      label_13:
    frame.f_218 = (((u64) frame.f_218) & (~(((u64) 4294967295u) << 0))) | ((((u64) R8U_A((s32 *) R8U_P(R8U_P(result)))) & ((u64) 4294967295u)) << 0);

      if (((s32 *) R8U_P(R8U_P(frame.f_218))) != 0)
    {
      offset2 = *((u32 *) R8U_P(R8U_P(((s32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218)))) + 8)));
      goto label_4;
    }
      offset2 = offset3 + 1;
      goto label_1;

    case 0x74:
      offset2 = 0xffffffff;
      if ((((s32 *) R8U_P(R8U_P(frame.f_218))) != 0) && ((offset2 = (u32) state, ((((u64) frame.f_218) >> 32) & 4294967295u) == 0xffffffffu)))
    {
      if (R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))) < R8U_A((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[3]))))
      {
        offset2 = (u32) (*((u8 *) R8U_P(R8U_P(((s32 *) R8U_P(R8U_P(frame.f_218)))[2]))));
      }
      else
      {
        offset2 = GT_LOAD_FN(GenVfn_0045bbac_1, GT_LOAD_P(GenVt_0045bbac_expr1, ((GenObj_rest19_0045bbac_expr1 *) ((GenObj_rest19_0045bbac_expr1 *) ((s32 *) R8U_P(R8U_P(frame.f_218)))))->f_0)->f_24)((s32 *) R8U_P(R8U_P(frame.f_218)));
        frame.f_218 = result;
      }
      result = (((u64) offset2) << 32) | ((u32) R8U_A((s32 *) R8U_P(R8U_P(frame.f_218))));
      if (offset2 == 0xffffffff)
      {
        offset2 = 0xffffffff;
        result = frame.f_218 & 0xffffffff00000000;
      }
      else
      {
        offset2 = (u32) ((s8) offset2);
      }
    }
      entry3 = R8U_P((s32) (*((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + (offset2 & 0xff)) + 0x11d)))));
      frame.f_218 = result;
      if (entry3 == 0)
    {
      entry3 = (void *) GT_LOAD_FN(GenVfn_0045bbac_4, GT_LOAD_P(GenVt_0045bbac_ptr, entry->f_0)->f_20)(entry, offset2, 0);
      if (entry3 != 0)
      {
        *((s8 *) R8U_P(R8U_P((((s32) R8U_A(entry)) + (offset2 & 0xff)) + 0x11d))) = (s8) R8U_A(entry3);
        goto label_14;
      }
      state = '\0';
      result = frame.f_218;
    }
    else
    {
      label_14:
      state = (s8) R8U_A(entry3);

      result = frame.f_218;
    }
      result4 = frame.f_60;
      if (state == '\t')
      goto label_13;
      label_7:
    state2 = *object5;

      result4 = frame.f_60;
      goto label_8;

    case 0x78:
      handle = GT_LOAD_P(u8, *((GT_PTR32(u8) *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_3, entry4->f_8)) + 8))));
      label_6:
    result4 = fn_str_h_m_s_0045bbac(frame.f_48, &frame.f_218, &frame.f_220, value4, object5, GT_LOAD_P(GenObj_rest19_GenObjNest_0045bbac_4, frame.f_44), handle);

      break;

    default:
      state2 = *object5;
      label_8:
    offset2 = offset3 + 1;

      *object5 = state2 | 4;
      goto label_1;

  }

  offset2 = offset3 + 1;
  result = result4;
  goto label_1;
}
