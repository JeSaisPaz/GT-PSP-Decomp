/* GT PSP EBOOT 0x004733a4 - leaf helper */
#include "r8u_t40.h"
#pragma GCC optimize ("O1")
#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-value"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 fn_str_basic_filebuf_m_convert_to_e_004733a4(GenObj_rest19_arg0_4d3d4b *value, u8 *object2, s32 value3)
{
  GenFrame_004733a4 frame;
  s32 offset;
  s32 result;
  u32 state;
  u8 *handle;
  if (GT_LOAD_P(void, value->f_90) == 0)
  {
    gen_callee_0bbefe_003569fc();
  }
  offset = GT_LOAD_FN(GenVfn_004733a4_1, GT_LOAD_P(GenVt_004733a4_obj1, ((GenObj_rest19_004733a4_obj1 *) GT_LOAD_P(void, value->f_90))->f_0)->f_18)(((GenObj_rest19_004733a4_obj1 *) GT_LOAD_P(void, value->f_90)));
  if (offset == 0)
  {
    result = GT_LOAD_FN(GenVfn_004733a4_1, GT_LOAD_P(GenVt_004733a4_obj1, ((GenObj_rest19_004733a4_obj1 *) GT_LOAD_P(void, value->f_90))->f_0)->f_20)(((GenObj_rest19_004733a4_obj1 *) GT_LOAD_P(void, value->f_90)));
    offset = (s32) ((u8 *) __builtin_alloca(((result * value3) + 0x1eU) & 0xfffffff0) - (u8 *) frame.f_4c);
    handle = (u8 *) R8U_P(R8U_P((((s32) R8U_A(frame.f_4c)) + offset) + (-4)));
    state = GT_LOAD_FN(GenVfn_004733a4_2, GT_LOAD_P(GenVt_004733a4_obj1, ((GenObj_rest19_004733a4_obj1 *) GT_LOAD_P(void, value->f_90))->f_0)->f_8)(GT_LOAD_P(void, value->f_90), R8U_A((void *) value) + 0x48, object2, R8U_A((void *) object2) + value3, frame.f_4c, (((s32) R8U_A(frame.f_4c)) + offset) + (-4), ((((s32) R8U_A(frame.f_4c)) + (result * value3)) + offset) + (-4), &frame.f_50);
    if (state < 2)
    {
      value3 = frame.f_50 - ((((s32) R8U_A(frame.f_4c)) + offset) + (-4));
    }
    else
    {
      handle = object2;
      if (state != 3)
        goto label_1;
    }
    offset = gen_callee_cd1209_fix65ff5f_0035d7a8(R8U_P(R8U_A((void *) value) + 0x24), handle, value3);
    if ((state != 1) || (value3 != offset))
    {
      return (u8) (offset == value3);
    }
    offset = GT_LOAD_FN(GenVfn_004733a4_2, GT_LOAD_P(GenVt_004733a4_obj1, ((GenObj_rest19_004733a4_obj1 *) GT_LOAD_P(void, value->f_90))->f_0)->f_8)(GT_LOAD_P(void, value->f_90), R8U_A((void *) value) + 0x48, frame.f_4c[0], value->f_14, frame.f_4c, handle, R8U_A((void *) handle) + offset, &frame.f_50);
    if (offset == 2)
    {
      label_1:
      gen_callee_ac06dd_00356a30(gen_str_004b1c58);

    }
    value3 = frame.f_50 - ((s32) R8U_A(handle));
    offset = gen_callee_cd1209_fix65ff5f_0035d7a8(R8U_P(R8U_A((void *) value) + 0x24), handle, value3);
  }
  else
  {
    offset = gen_callee_cd1209_fix65ff5f_0035d7a8(R8U_P(R8U_A((void *) value) + 0x24), object2, value3);
  }
  return (u8) (offset == value3);
}
