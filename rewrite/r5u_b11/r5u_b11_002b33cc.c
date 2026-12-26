/* GT PSP EBOOT 0x002b33cc - format a declaration and its value list into a text builder. */
#include "r5u_b11.h"

void r5u_b11_002b33cc(R5uB11Decl_002b33cc *decl, R5uB11Builder_002b33cc *builder)
{
  R5uB11PtrVec_002b33cc vec;
  u8 *first GT_SLOT_INIT;
  u8 *second GT_SLOT_INIT;
  u8 alloc_tmp[4];
  R5uB11DumpObj_002b33cc *value;
  void *raw;
  u32 index;
  u32 count;

  if (decl->f_10 == 0)
  {
    GT_STORE_P(vec.f_0 , 0);
    GT_STORE_P(vec.f_4 , 0);
    GT_STORE_P(vec.f_8 , 0);
    r5u_callee_002b30a4(decl, &vec);
    count = (u32)(GT_LOAD_P(GT_PTR32(void), vec.f_4) - GT_LOAD_P(GT_PTR32(void), vec.f_0));
    for (index = 0; index < count; index++)
    {
      raw = GT_LOAD_P(void, GT_LOAD_P(GT_PTR32(void), vec.f_0)[index]);
      if (raw == 0)
      {
        r5u_callee_00257b7c(r5u_str_004b0250);
      }
      first = 0;
      r5u_callee_002aa2d4(&first, raw);
      raw = GT_LOAD_P(void, GT_LOAD_P(GT_PTR32(void), vec.f_0)[index]);
      if (raw == 0)
      {
        r5u_callee_00257b7c(r5u_str_004b0250);
      }
      second = 0;
      r5u_callee_002aa224(&second, raw);
      r5u_callee_002727ec(builder, r5u_str_004b02c4, first, second);
      r5u_b10_release_string(second, alloc_tmp);
      r5u_b10_release_string(first, alloc_tmp);
      r5u_callee_002728cc(builder);
    }
    index = 0;
    while ((u32)(GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_18) - GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_14)) > index)
    {
      value = GT_LOAD_P(R5uB11DumpObj_002b33cc, GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_14)[index]);
      if (value == 0)
      {
        r5u_callee_00257b7c(r5u_str_004b0274);
      }
      GT_LOAD_FN(GtFn_R5uB11DumpVt_002b33cc_f_18, GT_LOAD_P(R5uB11DumpVt_002b33cc, value->f_0)->f_18)(value, builder);
      index = index + 1;
    }
    for (index = 0; index < count; index++)
    {
      r5u_callee_002728e0(builder);
      r5u_callee_002727ec(builder, r5u_str_004b02c0);
    }
    r5u_callee_00437acc(GT_LOAD_P(GT_PTR32(void), vec.f_0), GT_LOAD_P(GT_PTR32(void), vec.f_4), alloc_tmp);
    if (GT_LOAD_P(GT_PTR32(void), vec.f_0) != 0)
    {
      r5u_callee_00331254(GT_LOAD_P(GT_PTR32(void), vec.f_0));
    }
  }
  else
  {
    first = 0;
    second = 0;
    r5u_callee_002b3054(&first, decl);
    r5u_callee_002b3004(&second, decl);
    r5u_callee_002727ec(builder, r5u_str_004b02b0, first, second);
    r5u_b10_release_string(second, alloc_tmp);
    r5u_b10_release_string(first, alloc_tmp);
    if (GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_14) != GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_18))
    {
      r5u_callee_002727ec(builder, r5u_str_004b02bc);
      r5u_callee_002728cc(builder);
      index = 0;
      while ((u32)(GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_18) - GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_14)) > index)
      {
        value = GT_LOAD_P(R5uB11DumpObj_002b33cc, GT_LOAD_P(GT_PTR32(R5uB11DumpObj_002b33cc), decl->f_14)[index]);
        if (value == 0)
        {
          r5u_callee_00257b7c(r5u_str_004b0274);
        }
        GT_LOAD_FN(GtFn_R5uB11DumpVt_002b33cc_f_18, GT_LOAD_P(R5uB11DumpVt_002b33cc, value->f_0)->f_18)(value, builder);
        index = index + 1;
      }
      r5u_callee_002728e0(builder);
    }
    r5u_callee_002727ec(builder, r5u_str_004b02c0);
  }
}
