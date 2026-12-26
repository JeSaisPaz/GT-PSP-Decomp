/* GT PSP EBOOT 0x000ab3c8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

u32 r2_rem_000ab3c8_op(GenObj_rem_arg0_d70617 *value, s32 value2)
{
  GenFrame_000ab3c8 frame;
  u8 state;
  s32 count;
  s32 idx;
  s32 idx2;
  s32 j;
  s32 offset;
  u32 i;
  u32 state2;
  s32 *cursor;
  s32 *pi;
  GenObj_rem_000ab3c8_ptr2 *slot;
  GenObj_rem_000ab3c8_tmp3 *pair1;
  GenObj_rem_000ab3c8_tmp3 *pair2;
  GenObj_rem_000ab3c8_tmp4 *cfg;
  GenObj_rem_000ab3c8_tmp6 *elem;
  GenObj_rem_000ab3c8_tmp *entryp;
  void *ok;
  void *cb;
  u32 result;
  float fvalue;
  float fvalue2;
  float fvalue3;
  char *addr;
  count = value->f_4;
  frame.f_80[0] = -1;
  GT_STORE_P(frame.f_54 , (GenObj_rem_000ab3c8_ptr2 *) __builtin_alloca((count * 4 + 0x1e) & 0xfffffff0));
  frame.f_58 = value2;
  if (0 < count)
  {
    idx = 0;
    frame.f_5c = 0;
    i = 0;
    slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
    while (1)
    {
      frame.f_80[1] = *((s32 *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + i + 0x3f8));
      cursor = &frame.f_80[1];
      if (frame.f_80[1] <= frame.f_80[0])
      {
        cursor = &frame.f_80[0];
      }
      frame.f_80[0] = *cursor;
      i = i + 0x440;
      if ((GT_LOAD_P(s32, value->f_8)[idx] != 0) && (frame.f_58 == frame.f_80[1]))
      {
        slot->f_0_s32 = idx;
        slot = slot + 1;
        frame.f_5c = frame.f_5c + 1;
        count = value->f_4;
      }
      idx = idx + 1;
      if (count <= idx)
        break;
    }

    if (frame.f_5c != 0)
    {
      i = 0;
      if (0 < frame.f_5c)
      {
        idx = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54)->f_0_s32;
        slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
        while (1)
        {
          gen_callee_43968f_000a7ca8((void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx * 0x440),
              (void *) ((char *) GT_LOAD_P(GenObj_rem_000ab3c8_tmp4, value->f_c) + idx * 0x40));
          i = i + 1;
          slot = slot + 1;
          if (i == (u32) frame.f_5c)
            break;
          idx = slot->f_0_s32;
        }
      }
      frame.f_60 = 0;
      state = value->f_20;
      do
      {
        if (state != '\0')
        {
          frame.f_70 = frame.f_5c - 1;
          i = 0;
          slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
          while ((s32) i < frame.f_70)
          {
            i = i + 1;
            idx = slot->f_0_s32;
            if ((s32) i < frame.f_5c)
            {
              j = 0;
              offset = frame.f_5c - (s32) i;
              addr = (char *) GT_LOAD_P(void, value->f_10_ptr);
              cursor = &slot[1].f_0_s32;
              while (1)
              {
                idx2 = *cursor;
                j = j + 1;
                pair1 = (GenObj_rem_000ab3c8_tmp3 *) (void *) (addr + idx * 0x440);
                cursor = cursor + 1;
                addr = addr + idx2 * 0x440;
                pair2 = (GenObj_rem_000ab3c8_tmp3 *) (void *) addr;
                if ((((u8) pair1->f_43e) != '\0') && (((u8) pair2->f_43e) != '\0'))
                {
                  gen_callee_27e929_000a86dc(pair1, pair2);
                  gen_callee_af7ba9_000a86dc(pair2,
                      (void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx * 0x440));
                }
                if (j == offset)
                  break;
                addr = (char *) GT_LOAD_P(void, value->f_10_ptr);
              }
            }
            slot = slot + 1;
          }
        }
        if (frame.f_5c < 1)
        {
          label_1:
          fvalue2 = 2.0f;

          frame.f_64 = -1;
          frame.f_6c = 0;
        }
        else
        {
          i = 0;
          idx = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54)->f_0_s32;
          slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
          while (1)
          {
            i = i + 1;
            offset = idx * 0x440;
            gen_callee_74f86b_000a8d24((void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + offset));
            slot = slot + 1;
            gen_callee_8182b2_000a99e0((void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + offset));
            gen_callee_0772ee_000a88f0((void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + offset));
            if (i == (u32) frame.f_5c)
              break;
            idx = slot->f_0_s32;
          }

          if (frame.f_5c < 1)
            goto label_1;
          i = 0;
          fvalue2 = 2.0f;
          frame.f_6c = 0;
          frame.f_64 = -1;
          idx = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54)->f_0_s32;
          slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
          while (1)
          {
            cfg = (GenObj_rem_000ab3c8_tmp4 *) (void *) ((char *) GT_LOAD_P(GenObj_rem_000ab3c8_tmp4, value->f_c) + idx * 0x40);
            elem = (GenObj_rem_000ab3c8_tmp6 *) (void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx * 0x440);
            ok = gen_callee_5baa66_000a7884(elem, value->f_14, cfg->f_30, cfg->f_34);
            i = i + 1;
            slot = slot + 1;
            if ((ok != 0) && ((fvalue = elem->f_3c8, fvalue < fvalue2)))
            {
              frame.f_6c = 1;
              fvalue2 = fvalue;
              frame.f_64 = idx;
            }
            if (i == (u32) frame.f_5c)
              break;
            idx = slot->f_0_s32;
          }

        }
        if ((value->f_20 == '\0') || (frame.f_5c < 1))
        {
          frame.f_68 = -1;
        }
        else
        {
          i = 0;
          frame.f_68 = -1;
          slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
          do
          {
            idx = slot->f_0_s32;
            elem = (GenObj_rem_000ab3c8_tmp6 *) (void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx * 0x440);
            if (((u8) elem->f_43e) != '\0')
            {
              j = 0;
              pi = &GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54)->f_0_s32;
              do
              {
                if ((s32) i != j)
                {
                  idx2 = *pi;
                  if (*((s8 *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx2 * 0x440 + 0x43e)) != '\0')
                  {
                    state2 = gen_callee_9bf9fe_000a9d60(elem, (char *) GT_LOAD_P(void, value->f_10_ptr) + idx2 * 0x440);
                    if ((state2 != 0) && (elem->f_3c8 < fvalue2))
                    {
                      frame.f_6c = 1;
                      fvalue2 = elem->f_3c8;
                      frame.f_68 = idx2;
                      frame.f_64 = idx;
                    }
                  }
                }
                j = j + 1;
                pi = pi + 1;
              }
              while (j != frame.f_5c);
            }
            i = i + 1;
            slot = slot + 1;
          }
          while ((s32) i != frame.f_5c);
        }
        if (frame.f_6c == 0)
        {
          label_2:
          if (0 < frame.f_5c)
          {
            i = 0;
            slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
            do
            {
              idx = slot->f_0_s32;
              offset = idx * 0x40;
              cfg = (GenObj_rem_000ab3c8_tmp4 *) (void *) ((char *) GT_LOAD_P(GenObj_rem_000ab3c8_tmp4, value->f_c) + offset);
              idx2 = idx * 0x440;
              gen_callee_3f378f_000a76c4((void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx2),
                  value->f_14, cfg->f_30, cfg->f_34);
              i = i + 1;
              gen_callee_37192a_000a810c((void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx2),
                  (void *) ((char *) GT_LOAD_P(GenObj_rem_000ab3c8_tmp4, value->f_c) + offset));
              slot = slot + 1;
            }
            while (i != (u32) frame.f_5c);
          }

          return (u8) (frame.f_58 < frame.f_80[0]);
        }
        if ((-1) < frame.f_64)
        {
          i = 0;
          if (0 < frame.f_5c)
          {
            idx = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54)->f_0_s32;
            slot = GT_LOAD_P(GenObj_rem_000ab3c8_ptr2, frame.f_54);
            while (1)
            {
              gen_callee_972187_000a85ac(fvalue2,
                  (void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + idx * 0x440));
              i = i + 1;
              slot = slot + 1;
              if (i == (u32) frame.f_5c)
                break;
              idx = slot->f_0_s32;
            }
          }
          entryp = (GenObj_rem_000ab3c8_tmp *) (void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + frame.f_64 * 0x440);
          if (frame.f_68 < 0)
          {
            if (entryp->f_43a == '\0')
            {
              if (entryp->f_43b == '\0')
              {
                fvalue3 = GenBitsF32((u32) 0);
                result = 0;
                frame.f_68 = -1;
              }
              else
              {
                fvalue3 = gen_callee_8a1a93_000aacc8(entryp);
                result = 0;
                frame.f_68 = -1;
              }
            }
            else
            {
              fvalue3 = gen_callee_0cc3aa_000aa77c(entryp);
              result = 0;
              frame.f_68 = -1;
            }
          }
          else
          {
            result = 1;
            fvalue3 = gen_callee_c21d61_000aa41c(entryp,
                (void *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + frame.f_68 * 0x440));
          }
          if (entryp->f_3fc != 0)
          {
            gen_callee_70c66e_00137824(fvalue3, GT_LOAD_P(void, entryp->f_3fc_ptr), result, 0);
          }
          if ((-1) < frame.f_68)
          {
            cb = GT_LOAD_P(void, *((GT_PTR32(void) *) ((char *) GT_LOAD_P(void, value->f_10_ptr) + frame.f_68 * 0x440 + 0x3fc)));
            if (cb != 0)
            {
              gen_callee_70c66e_00137824(fvalue3, cb, result, 0);
            }
          }
          if (GT_LOAD_FN(GenVfn_000ab3c8_1, value->f_18) != 0)
          {
            GT_LOAD_FN(GenVfn_000ab3c8_1, value->f_18)(fvalue3, frame.f_64, frame.f_68, value->f_1c);
          }
        }
        frame.f_60 = frame.f_60 + 1;
        if (frame.f_60 == 2)
          goto label_2;
        state = value->f_20;
      }
      while (1);
    }
  }
  return (u8) (frame.f_58 < frame.f_80[0]);
}
