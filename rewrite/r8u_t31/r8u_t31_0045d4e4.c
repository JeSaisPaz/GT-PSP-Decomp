/* GT PSP EBOOT 0x0045d4e4 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0045d4e4(GenObj_t31_arg0_e4c2ee *value, GenObj_t31_arg1_cdd371 *object2)
{
  GenFrame_0045d4e4 frame;
  u8 word;
  u8 *handle;
  u8 result;
  GenObj_t31_0045d4e4_ptr2 *entry;
  s32 offset;
  void *handle2;
  GenObj_t31_0045d4e4_ptr3 *entry2;
  u8 *handle3;
  value->f_43 = 1;
  entry = gen_callee2_003582b0(gen_arrs32_00573494);
  if (R8U_A(GT_LOAD_P(GenObj_t31_0045d4e4_ptr3, object2->f_0)->f_8) <= R8U_A(entry))
  {
    label_1:
    gen_callee2_003569fc(entry);

  }
  entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(entry)) * 4) + GT_LOAD_P(GenObj_t31_0045d4e4_ptr3, object2->f_0)->f_4)))));
  entry = (void *) (&frame.f_13c);
  if (entry2 == 0)
    goto label_1;
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_10)(entry, entry2);
  GT_STORE_P(value->f_c_ptr , R8U_P(*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0045d4e4_ptr2, frame.f_13c)) + (-0xc))))));
  if (R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0045d4e4_ptr2, frame.f_13c)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    handle2 = (void *) GT_LOAD_P(void, value->f_c_ptr);
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0045d4e4_ptr2, frame.f_13c)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(GenObj_t31_0045d4e4_ptr2, frame.f_13c)) + (-0xc)))));
      handle2 = (void *) GT_LOAD_P(void, value->f_c_ptr);
    }
    else
    {
      handle2 = (void *) GT_LOAD_P(void, value->f_c_ptr);
    }
  }
  handle2 = gen_callee_0036061c(handle2);
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_10)(&frame.f_140, entry2);
  gen_callee_004702d8(&frame.f_140, handle2, R8U_A(GT_LOAD_P(void, value->f_c_ptr)), 0);
  if (R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_140)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    offset = value->f_c;
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_140)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_140)) + (-0xc)))));
      offset = value->f_c;
    }
    else
    {
      offset = value->f_c;
    }
  }
  GT_STORE_P(value->f_8 , handle2);
  word = 0;
  if (offset == 0)
  {
    result = 0;
  }
  else
  {
    GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_10)(&frame.f_144, entry2);
    word = 1;
    if ((-1) < (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0045d4e4_2, frame.f_144)) + (-4))))))
    {
      gen_callee_00471524(&frame.f_144);
    }
    result = 1;
    if (GT_LOAD_P(GenObj_t31_GenObjNest_0045d4e4_2, frame.f_144)->f_0 < '\x01')
    {
      result = 0;
    }
  }
  value->f_10 = result;
  if (word)
  {
    if ((R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0045d4e4_2, frame.f_144)) + (-0xc)) != R8U_A((void *) gen_arrs8_00573498))
    {
      offset = gen_callee3_0035c804(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0045d4e4_2, frame.f_144)) + (-4)), 0xffffffff);
      if (offset < 1)
      {
        gen_callee_00470884(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_0045d4e4_2, frame.f_144)) + (-0xc)));
        offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
      }
      else
      {
        offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
      }
      goto label_2;
    }
  }
  offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
  label_2:
  result = GT_LOAD_FN(GenVfn_0045d4e4_2, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_8)(entry2);

  value->f_11 = result;
  result = GT_LOAD_FN(GenVfn_0045d4e4_2, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_c)(entry2);
  value->f_12 = result;
  handle2 = R8U_P(GT_LOAD_FN(GenVfn_0045d4e4_3, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_20)(entry2));
  offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
  GT_STORE_P(value->f_2c , handle2);
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_14)(&frame.f_148, entry2);
  GT_STORE_P(value->f_18 , R8U_P(*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_148)) + (-0xc))))));
  if (R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_148)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    handle2 = GT_LOAD_P(void, value->f_18);
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_148)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_148)) + (-0xc)))));
      handle2 = GT_LOAD_P(void, value->f_18);
    }
    else
    {
      handle2 = GT_LOAD_P(void, value->f_18);
    }
  }
  handle2 = gen_callee_0036061c(handle2);
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_14)(&frame.f_14c, entry2);
  gen_callee2_004702d8(&frame.f_14c, handle2, GT_LOAD_P(void, value->f_18), 0);
  if (R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_14c)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_14c)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_14c)) + (-0xc)))));
      offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
    }
    else
    {
      offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
    }
  }
  GT_STORE_P(value->f_14 , handle2);
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_18)(&frame.f_150, entry2);
  GT_STORE_P(value->f_20 , R8U_P(*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_150)) + (-0xc))))));
  if (R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_150)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    handle2 = GT_LOAD_P(void, value->f_20);
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_150)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_150)) + (-0xc)))));
      handle2 = GT_LOAD_P(void, value->f_20);
    }
    else
    {
      handle2 = GT_LOAD_P(void, value->f_20);
    }
  }
  handle2 = gen_callee_0036061c(handle2);
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_18)(&frame.f_154, entry2);
  gen_callee2_004702d8(&frame.f_154, handle2, GT_LOAD_P(void, value->f_20), 0);
  if (R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_154)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_154)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_154)) + (-0xc)))));
      offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
    }
    else
    {
      offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
    }
  }
  GT_STORE_P(value->f_1c , handle2);
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_1c)(&frame.f_158, entry2);
  GT_STORE_P(value->f_28 , R8U_P(*((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_158)) + (-0xc))))));
  if (R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_158)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    handle2 = GT_LOAD_P(void, value->f_28);
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_158)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_158)) + (-0xc)))));
      handle2 = GT_LOAD_P(void, value->f_28);
    }
    else
    {
      handle2 = GT_LOAD_P(void, value->f_28);
    }
  }
  handle2 = gen_callee_0036061c(handle2);
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_1c)(&frame.f_15c, entry2);
  gen_callee2_004702d8(&frame.f_15c, handle2, GT_LOAD_P(void, value->f_28), 0);
  if (R8U_A((void *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_15c)) + (-0xc)))) == R8U_A(gen_arru8_00573498))
  {
    offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
  }
  else
  {
    offset = gen_callee_0035c804(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_15c)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      gen_callee_00470884(R8U_A((u32 *) R8U_P(R8U_P(R8U_A(GT_LOAD_P(u8, frame.f_15c)) + (-0xc)))));
      offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
    }
    else
    {
      offset = GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0);
    }
  }
  GT_STORE_P(value->f_24 , handle2);
  frame.f_163 = GT_LOAD_FN(GenVfn_0045d4e4_3, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_24)(entry2);
  value->f_30 = frame.f_163;
  frame.f_134 = frame.f_163;
  frame.f_30[0] = frame.f_163;
  frame.f_167 = GT_LOAD_FN(GenVfn_0045d4e4_3, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_28)(entry2);
  value->f_34 = frame.f_167;
  frame.f_138 = frame.f_167;
  frame.f_30[0] = frame.f_167;
  entry = gen_callee2_00360c80(object2);
  handle = GT_LOAD_P(u32, gen_ptr_004dce18);
  handle3 = R8U_P(R8U_A((void *) GT_LOAD_P(u32, gen_ptr_004dce18)) + 0xb);
  if (((s8) entry->f_1c) == '\x01')
  {
    gen_callee2_00375a88(R8U_P(R8U_A((void *) value) + 0x38), GT_LOAD_P(u32, gen_ptr_004dce18), ((s32) R8U_A(handle3)) - ((s32) R8U_A(GT_LOAD_P(u32, gen_ptr_004dce18))));
    return;
  }
  if (((s8) entry->f_1c) == '\0')
  {
    offset = 0;
    do
    {
      frame.f_130[offset] = (s8) offset;
      offset = offset + 1;
    }
    while (offset != 0x100);
    GT_LOAD_FN(GenVfn_0045d4e4_4, GT_LOAD_P(GenVt_0045d4e4_ptr2, entry->f_0)->f_1c)(entry, frame.f_130, frame.f_30, ((s32) R8U_A(entry)) + 0x1d);
    entry->f_1c_u8 = 1;
    offset = gen_callee6_00332170(frame.f_130, ((s32) R8U_A(entry)) + 0x1d, 0x100);
    if (offset != 0)
    {
      entry->f_1c_u8 = 2;
    }
    offset = GT_LOAD_P(GenVt_0045d4e4_ptr2, entry->f_0);
  }
  else
  {
    offset = GT_LOAD_P(GenVt_0045d4e4_ptr2, entry->f_0);
  }
  GT_LOAD_FN(GenVfn_0045d4e4_1, GT_LOAD_P(GenVt_0045d4e4_ptr3, entry2->f_0)->f_1c)(entry, handle, handle3, R8U_A((void *) value) + 0x38);
  return;
}
