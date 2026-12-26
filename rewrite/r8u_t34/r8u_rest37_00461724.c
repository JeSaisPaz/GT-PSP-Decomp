/* GT PSP EBOOT 0x00461724 - leaf helper */
#include "r8u_t34.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u64 r8u_rest37_00461724(u32 value, GenObj_rest37_arg1_e245f9 *object2, u8 *value3, s8 value4, GenObj_rest37_arg4_9eba0d *object5)
{
  GenFrame_00461724 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 *handle;
  s8 word;
  s32 offset;
  s32 offset2;
  void *handle2;
  GenObj_rest37_00461724_ptr2 *entry;
  u32 offset3;
  u8 *handle3;
  u8 *handle4;
  u8 *handle5;
  u8 *handle6;
  GenObj_rest37_00461724_tmp5 *entry2;
  u32 *handle7;
  u32 offset4;
  u32 state;
  GenObj_rest37_00461724_ptr8 *entry3;
  s32 offset5;
  u8 word2;
  (void) value;
  frame.f_50 = (s32) value4;
  handle7 = (void *) R8U_P(R8U_P(R8U_A(value3) + 0x6c));
  GT_STORE_P(frame.f_80 , GT_LOAD_P(void, object2->f_0));
  frame.f_7c = object2->f_4;
  GT_STORE_P(frame.f_54 , (void *) value3);
  GT_STORE_P(frame.f_58 , R8U_P(gen_callee_b68ce4_00360c80(handle7)));
  offset = gen_callee_acb036_003582b0(gen_arrs32_00573494);
  entry3 = (GenObj_rest37_00461724_ptr8 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_2, GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_1, frame.f_54)->f_6c)->f_c + (offset * 4)));
  entry2 = GT_LOAD_P(GenObj_rest37_00461724_tmp5, entry3->f_0);
  if (entry2 == 0)
  {
    entry = gen_callee_0c0786_0035e344(0x44);
    GT_STORE_P(entry->f_0 , gen_tbl_004d7ab8);
    entry->f_4 = 0;
    entry->f_8 = 0;
    entry->f_c = 0;
    entry->f_10 = 0;
    entry->f_11 = 0;
    entry->f_12 = 0;
    entry->f_14 = 0;
    entry->f_18 = 0;
    entry->f_1c = 0;
    entry->f_20 = 0;
    entry->f_24 = 0;
    entry->f_28 = 0;
    entry->f_2c = 0;
    entry->f_30 = 0;
    entry->f_34 = 0;
    entry->f_43 = 0;
    gen_callee_844b6d_0045d4e4(entry, handle7);
    gen_callee_ab6e8e_003582f8(*handle7, entry, offset);
    entry2 = GT_LOAD_P(GenObj_rest37_00461724_tmp5, entry3->f_0);
  }
  handle4 = GT_LOAD_P(void, object5->f_0);
  GT_STORE_P(frame.f_5c , (void *) (&entry2->f_38));
  if ((*handle4) == ((s8) entry2->f_38))
  {
    offset3 = entry2->f_34;
    handle6 = R8U_P(R8U_A((void *) frame.f_9e) + 3);
    offset4 = ((u32) R8U_A(handle6)) & 3;
    *((u32 *) R8U_P(R8U_P(R8U_A((void *) handle6) + (-offset4)))) = ((*((u32 *) R8U_P(R8U_P(R8U_A((void *) handle6) + (-offset4))))) & (((u32) (0xffffffffull << ((offset4 + 1) * 8))))) | (offset3 >> ((3 - offset4) * 8));
    offset4 = ((u32) R8U_A(frame.f_9e)) & 3;
    handle = (u32 *) R8U_P(R8U_P(R8U_A((void *) frame.f_9e) + (-offset4)));
    *handle = ((*handle) & (((u32) (0xffffffffull >> ((4 - offset4) * 8))))) | (offset3 << (offset4 * 8));
    GT_STORE_P(frame.f_60 , GT_LOAD_P(void, entry2->f_24));
    frame.f_64 = entry2->f_28;
    handle5 = R8U_P(R8U_A((void *) handle4) + ((*((s32 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-0xc))))) != 0));
  }
  else
  {
    offset3 = entry2->f_30;
    handle6 = R8U_P(R8U_A((void *) frame.f_9e) + 3);
    offset4 = ((u32) R8U_A(handle6)) & 3;
    *((u32 *) R8U_P(R8U_P(R8U_A((void *) handle6) + (-offset4)))) = ((*((u32 *) R8U_P(R8U_P(R8U_A((void *) handle6) + (-offset4))))) & (((u32) (0xffffffffull << ((offset4 + 1) * 8))))) | (offset3 >> ((3 - offset4) * 8));
    offset4 = ((u32) R8U_A(frame.f_9e)) & 3;
    handle = (u32 *) R8U_P(R8U_P(R8U_A((void *) frame.f_9e) + (-offset4)));
    *handle = ((*handle) & (((u32) (0xffffffffull >> ((4 - offset4) * 8))))) | (offset3 << (offset4 * 8));
    GT_STORE_P(frame.f_60 , GT_LOAD_P(void, entry2->f_1c));
    frame.f_64 = entry2->f_20;
    handle5 = handle4;
  }
  handle6 = frame.f_9e;
  if (R8U_A(handle5) < (R8U_A((void *) handle5) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) handle4) + (-0xc)))))))
  {
    handle3 = handle5;
    if (((*((u8 *) R8U_P(R8U_P(((u32) (*handle5)) + GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_3, frame.f_58)->f_18)))) & 4) != 0)
    {
      do
      {
        handle3 = R8U_P(R8U_A(handle3) + 1);
        if ((R8U_A(handle5) + (*((s32 *) R8U_P(R8U_P(R8U_A(handle4) + (-0xc)))))) == R8U_A(handle3))
          break;
      }
      while (((*((u8 *) R8U_P(R8U_P(((u32) (*handle3)) + GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_3, frame.f_58)->f_18)))) & 4) != 0);
      offset = ((s32) R8U_A(handle3)) - ((s32) R8U_A(handle5));
      if (offset != 0)
      {
        GT_STORE_P(frame.f_98 , gen_arru8_005734a4);
        gen_callee_46638c_00471840(&frame.f_98, offset * 2);
        offset2 = entry2->f_2c;
        offset5 = offset - offset2;
        if (0 < offset5)
        {
          if (offset2 < 0)
          {
            offset5 = offset;
          }
          if (entry2->f_c == 0)
          {
            gen_callee_e48650_00470dd8(&frame.f_98, handle5, offset5);
            offset2 = entry2->f_2c;
          }
          else
          {
            offset2 = (s32) ((u8 *) __builtin_alloca(((offset * 2) + 0x1eU) & 0xfffffff0) - (u8 *) frame.f_a0);
            handle2 = gen_callee_afb82d_fixbf1086_0045542c(R8U_P(R8U_A(frame.f_a0) + offset2), (s32) entry2->f_12, GT_LOAD_P(s8, entry2->f_8), entry2->f_c, handle5, R8U_P(R8U_A(handle5) + offset5));
            gen_callee_88c126_fix7c711e_00470dd8(&frame.f_98, R8U_P(R8U_A(frame.f_a0) + offset2), R8U_P(R8U_A(handle2) - ((s32) (R8U_A(frame.f_a0) + offset2))));
            offset2 = entry2->f_2c;
          }
        }
        if (0 < offset2)
        {
          frame.f_6c = (s32) entry2->f_11;
          offset4 = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-0xc))))) + 1;
          if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-8))))) < offset4) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-4)))))))
          {
            gen_callee_46638c_00471840(&frame.f_98, offset4);
            offset2 = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-0xc))));
          }
          else
          {
            offset2 = *((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-0xc))));
          }
          GT_LOAD_P(u8, frame.f_98)[offset2] = R8U_P((s8) frame.f_6c);
          *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-4)))) = 0;
          *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-0xc)))) = offset4;
          GT_LOAD_P(u8, frame.f_98)[offset4] = gen_u8_004d7e28;
          if (offset5 < 0)
          {
            gen_callee_baf696_0047198c(&frame.f_98, -offset5, (s32) GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_4, frame.f_5c)->f_1);
            gen_callee_f97fe8_00471af8(&frame.f_98, handle5, offset);
          }
          else
          {
            gen_callee_f97fe8_fix746825_00471af8(&frame.f_98, R8U_P(R8U_A(handle5) + offset5), entry2->f_2c_u32);
          }
        }
        offset = 0;
        frame.f_70 = GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_1, frame.f_54)->f_c & 0xb0;
        if ((GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_1, frame.f_54)->f_c & 0x200) != 0)
        {
          offset = entry2->f_18;
        }
        offset3 = (offset + frame.f_64) + (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-0xc)))));
        GT_STORE_P(frame.f_94[0] , gen_arru8_005734a4);
        gen_callee_46638c_00471840(frame.f_94, offset3 * 2);
        offset4 = GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_1, frame.f_54)->f_8;
        frame.f_68 = (u32) ((frame.f_70 == 0x10) && (offset3 < offset4));
        do
        {
          switch (frame.f_9e[0])
          {
            case 0:
              if (frame.f_68 != 0)
            {
              label_1:
              gen_callee_baf696_0047198c(frame.f_94, offset4 - offset3, frame.f_50);

            }
              break;

            case 1:
              if (frame.f_68 != 0)
              goto label_1;
              word2 = (u8) frame.f_50;
              label_2:
            state = (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-0xc))))) + 1;

              if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-8))))) < state) || (0 < (*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-4)))))))
            {
              gen_callee_46638c_00471840(frame.f_94, state);
            }
              GT_LOAD_P(u8, frame.f_94[0])[*((s32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-0xc))))] = word2;
              *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-4)))) = 0;
              *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-0xc)))) = state;
              GT_LOAD_P(u8, frame.f_94[0])[state] = gen_u8_004d7e28;
              break;

            case 2:
              if (((*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_1, frame.f_54)) + 0xc)))) & 0x200) != 0)
            {
              gen_callee_677639_00471af8(frame.f_94, entry2->f_14, entry2->f_18_u32);
            }
              break;

            case 3:
              if (frame.f_64 != 0)
            {
              word2 = *GT_LOAD_P(u8, frame.f_60);
              goto label_2;
            }
              break;

            case 4:
              gen_callee_e7bc3d_00471d90(frame.f_94, &frame.f_98);

          }

          handle6 = R8U_P(R8U_A(handle6) + 1);
          if (R8U_A(frame.f_9a) == R8U_A(handle6))
            goto label_3;
          frame.f_9e[0] = *handle6;
        }
        while (1);
      }
    }
  }
  label_4:
  frame.f_8c = (((u32) (((u32) ((((u32) frame.f_8c) >> 8) & 16777215)) & 16777215)) << 8) | (((u32) frame.f_7c) & 255);

  *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_rest37_GenObjNest_00461724_1, frame.f_54)) + 8))) = 0;
  return (((u64) frame.f_8c) << 32) | ((u32) R8U_A(GT_LOAD_P(GenObj_rest37_00461724_obj1, frame.f_80)));
  label_3:
  if (1 < frame.f_64)
  {
    gen_callee_f97fe8_fix746825_00471af8(frame.f_94, R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_60)) + 1), frame.f_64 - 1);
  }

  offset3 = *((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-0xc))));
  if (offset3 < offset4)
  {
    if (frame.f_70 == 0x20)
    {
      gen_callee_baf696_0047198c(frame.f_94, offset4 - offset3, frame.f_50);
    }
    else
    {
      gen_callee_de71b8_00470fac(frame.f_94, 0, 0, offset4 - offset3, frame.f_50);
    }
    offset3 = offset4;
  }
  word = frame.f_7c;
  entry3 = (void *) GT_LOAD_P(GenObj_rest37_00461724_obj1, frame.f_80);
  if ((frame.f_7c == '\0') && ((offset4 = GT_LOAD_FN(GenVfn_00461724_1, GT_LOAD_P(GenVt_00461724_obj1, GT_LOAD_P(GenObj_rest37_00461724_obj1, frame.f_80)->f_0)->f_30)(GT_LOAD_P(GenObj_rest37_00461724_obj1, frame.f_80), GT_LOAD_P(u8, frame.f_94[0]), offset3), offset3 != offset4)))
  {
    word = '\x01';
  }
  handle7 = (u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-0xc)));
  GT_STORE_P(frame.f_88 , entry3);
  frame.f_84 = word;
  GT_STORE_P(frame.f_80 , (void *) entry3);
  frame.f_7c = word;
  if (R8U_A(handle7) != R8U_A(gen_arru32_00573498))
  {
    offset = gen_callee_fd4175_fix065969_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_94[0])) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_7dd099_fix0c9f9e_00470884(handle7, R8U_P(R8U_A(frame.f_a0) + 1));
    }
  }
  handle7 = (u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-0xc)));
  if ((R8U_A(handle7) != R8U_A(gen_arru32_00573498)) && ((offset = gen_callee_fd4175_fix065969_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_98)) + (-4)), 0xffffffff), offset < 1)))
  {
    gen_callee_7dd099_00470884(handle7, frame.f_a0);
  }
  goto label_4;
}
