/* GT PSP EBOOT 0x000d41c4 - leaf helper */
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

void r2_rem_000d41c4_op(GenObj_rem_arg0_d70a27 *value)
{
  GenFrame_000d41c4 frame;
  u8 state;
  u32 s4;
  u32 k;
  s32 v;
  GenObj_rem_000d41c4_tmp *entry;
  GenObj_rem_000d41c4_tmp2 *entry2;
  GenObj_rem_000d41c4_tmp2 *entry2b;
  void *handle;
  void *cursor;
  GenObj_rem_000d41c4_ptr4 *old;
  GenObj_rem_000d41c4_ptr2 *pair;
  GenObj_rem_000d41c4_ptr3 *ref;
  GenObj_rem_000d41c4_obj2 *heap;
  GenVt_000d41c4_ptr4 *vt1;
  GT_STORE_P(frame.f_3c , (void *) ((char *) value + 4));
  do
  {
    gen_callee_159816_00324c44((void *) ((char *) value + 0x6cc));
    state = value->f_6f8;
    if ((GT_LOAD_P(void, value->f_14_ptr) != 0) && (state == '\0'))
    {
      frame.f_108 = 99;
      frame.f_107 = 0x72;
      frame.f_105 = 0x2f;
      frame.f_106 = 0x73;
      gen_callee_e8f521_000d1fdc((s32 *) (void *) GT_LOAD_P(void, frame.f_3c), frame.f_104, 0x3c);
      gen_callee_3578d3_0030ac60(frame.f_80, &frame.f_108);
      for (k = 0; k < 15; k = k + 1)
      {
        frame.f_c8[k] = frame.f_80[k];
      }
      s4 = 0;
      if (frame.f_c8[0] == 0)
      {
        s4 = (u32) frame.f_c8[4];
      }
      old = (GenObj_rem_000d41c4_ptr4 *) (void *) GT_LOAD_P(void, value->f_6b8_ptr);
      value->f_6b4 = 0;
      GT_STORE_P(value->f_6b8_ptr , 0);
      if (old != 0)
      {
        v = old->f_4_s32;
        old->f_4_s32 = v - 1;
        if (v == 1)
        {
          GT_LOAD_FN(GenVfn_000d41c4_1, GT_LOAD_P(GenVt_000d41c4_ptr4, old->f_0)->f_8)(old);
          v = old->f_8_s32;
          old->f_8_s32 = v - 1;
          if (v == 1)
          {
            GT_LOAD_FN(GenVfn_000d41c4_1, GT_LOAD_P(GenVt_000d41c4_ptr4, old->f_0)->f_c)(old);
          }
        }
      }
      if (s4 != 0)
      {
        pair = (GenObj_rem_000d41c4_ptr2 *) (void *) gen_callee_92e5cf_0015e4ec((void *) ((char *) value + 0x6a4));
        entry2 = GT_LOAD_P(GenObj_rem_000d41c4_tmp2, pair->f_0);
        if (entry2 == 0)
        {
          frame.f_110 = 0;
          heap = 0;
        }
        else
        {
          gen_callee_209f0e_00330888((void *) ((char *) entry2 + 0x6c));
          frame.f_110 = gen_callee_61023a_00328b18((void *) ((char *) entry2 + 8), s4, 0x80);
          gen_callee_a00204_00330b24((u32 *) (void *) ((char *) entry2 + 0x6c));
          ref = GT_LOAD_P(GenObj_rem_000d41c4_ptr3, pair->f_4);
          entry2 = GT_LOAD_P(GenObj_rem_000d41c4_tmp2, pair->f_0);
          if (ref != 0)
          {
            ref->f_4_s32 = ref->f_4_s32 + 1;
            ref->f_4_s32 = ref->f_4_s32 + 1;
            ref->f_4_s32 = ref->f_4_s32 + 1;
          }
          heap = (GenObj_rem_000d41c4_obj2 *) (void *) gen_callee_0c0786_0035e344(0x18);
          heap->f_4 = 1;
          GT_STORE_P(heap->f_0 , (GenVt_000d41c4_obj1 *) (void *) gen_tbl_004bef90);
          heap->f_c = frame.f_110;
          heap->f_8 = 1;
          GT_STORE_P(heap->f_10 , (void *) entry2);
          GT_STORE_P(heap->f_14 , (void *) ref);
          if (ref != 0)
          {
            ref->f_4_s32 = ref->f_4_s32 + 1;
            v = ref->f_4_s32;
            ref->f_4_s32 = v - 1;
            if (v == 1)
            {
              vt1 = (GenVt_000d41c4_ptr4 *) (void *) GT_LOAD_P(GenVt_000d41c4_ptr3, ref->f_0_vt);
              GT_LOAD_FN(GenVfn_000d41c4_1, vt1->f_8)(ref);
              v = ref->f_8_s32;
              ref->f_8_s32 = v - 1;
              if (v == 1)
              {
                GT_LOAD_FN(GenVfn_000d41c4_1, vt1->f_c)(ref);
              }
            }
          }
          if (heap == 0)
          {
            GT_STORE_P(frame.f_40 , (void *) ((char *) entry2 + 0x6c));
            gen_callee_bf0745_00330888(GT_LOAD_P(void, frame.f_40));
            gen_callee_79367d_00328e7c((void *) ((char *) entry2 + 8), frame.f_110);
            cursor = gen_callee_757c31_003291a8((void *) ((char *) entry2 + 8));
            if (cursor == (void *) GT_LOAD_P(void, entry2->f_68_ptr))
            {
              gen_callee_dba584_00330ca0(GT_LOAD_P(void, frame.f_40));
            }
            gen_callee_a00204_00330b24((u32 *) (void *) GT_LOAD_P(void, frame.f_40));
          }
          if (ref != 0)
          {
            v = ref->f_4_s32;
            ref->f_4_s32 = v - 1;
            if (v == 1)
            {
              GT_LOAD_FN(GenVfn_000d41c4_2, GT_LOAD_P(GenVt_000d41c4_ptr3, ref->f_0_vt)->f_8)(ref, frame.f_110);
              v = ref->f_8_s32;
              ref->f_8_s32 = v - 1;
              if (v == 1)
              {
                GT_LOAD_FN(GenVfn_000d41c4_2, GT_LOAD_P(GenVt_000d41c4_ptr3, ref->f_0_vt)->f_c)(ref, frame.f_110);
              }
            }
          }
          gen_callee_a8d408_0038a380((void *) &frame.f_10c, frame.f_110, frame.f_110);
          if (ref != 0)
          {
            v = ref->f_4_s32;
            ref->f_4_s32 = v - 1;
            if (v == 1)
            {
              vt1 = (GenVt_000d41c4_ptr4 *) (void *) GT_LOAD_P(GenVt_000d41c4_ptr3, ref->f_0_vt);
              GT_LOAD_FN(GenVfn_000d41c4_1, vt1->f_8)(ref);
              v = ref->f_8_s32;
              ref->f_8_s32 = v - 1;
              if (v == 1)
              {
                GT_LOAD_FN(GenVfn_000d41c4_1, vt1->f_c)(ref);
              }
            }
          }
        }
        GT_STORE_P(frame.f_10c , heap);
        value->f_6b4 = frame.f_110;
        if (heap != (GenObj_rem_000d41c4_obj2 *) (void *) GT_LOAD_P(void, value->f_6b8_ptr))
        {
          old = (GenObj_rem_000d41c4_ptr4 *) (void *) GT_LOAD_P(void, value->f_6b8_ptr);
          if (heap != 0)
          {
            heap->f_4 = heap->f_4 + 1;
          }
          if (old == 0)
          {
            GT_STORE_P(value->f_6b8_ptr , (void *) heap);
          }
          else
          {
            v = old->f_4_s32;
            old->f_4_s32 = v - 1;
            if (v == 1)
            {
              GT_LOAD_FN(GenVfn_000d41c4_1, GT_LOAD_P(GenVt_000d41c4_ptr4, old->f_0)->f_8)(old);
              v = old->f_8_s32;
              old->f_8_s32 = v - 1;
              if (v == 1)
              {
                GT_LOAD_FN(GenVfn_000d41c4_1, GT_LOAD_P(GenVt_000d41c4_ptr4, old->f_0)->f_c)(old);
              }
            }
            GT_STORE_P(value->f_6b8_ptr , (void *) heap);
          }
        }
        if (heap != 0)
        {
          v = heap->f_4;
          heap->f_4 = v - 1;
          if (v == 1)
          {
            GT_LOAD_FN(GenVfn_000d41c4_1, GT_LOAD_P(GenVt_000d41c4_obj1, heap->f_0)->f_8)(heap);
            v = heap->f_8;
            heap->f_8 = v - 1;
            if (v == 1)
            {
              GT_LOAD_FN(GenVfn_000d41c4_1, GT_LOAD_P(GenVt_000d41c4_obj1, heap->f_0)->f_c)(heap);
            }
          }
        }
        handle = GT_LOAD_P(void, value->f_18);
        gen_callee_ed3e70_000fa08c((s32 *) (void *) handle, &frame.f_108, value->f_6b4, s4);
      }
      gen_callee_44a1c3_000d2048((s32 *) (void *) GT_LOAD_P(void, frame.f_3c), &frame.f_108, 0x40);
      if (value->f_640 == 0)
      {
        entry = GT_LOAD_P(GenObj_rem_000d41c4_tmp, value->f_130);
      }
      else
      {
        gen_callee_5fc3a6_000e2a9c(GT_LOAD_P(void, value->f_640_ptr), 0, value->f_6c0, GT_LOAD_P(void, value->f_6c4));
        entry = GT_LOAD_P(GenObj_rem_000d41c4_tmp, value->f_130);
      }
      handle = GT_LOAD_P(void, value->f_6c4);
      entry->f_20 = value->f_6c0;
      GT_STORE_P(entry->f_24_ptr1 , handle);
      gen_callee_7cb217_000fb228(GT_LOAD_P(void, value->f_14_ptr), &frame.f_108);
      state = value->f_6f8;
    }
    if (state != '\0')
    {
      return;
    }
  }
  while (1);
}
