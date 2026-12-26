/* GT PSP EBOOT 0x0046ca50 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_587575 *r8u_t31_0046ca50(GenObj_t31_arg0_587575 *object, u32 value2)
{
  GenFrame_0046ca50 frame;
  u8 word;
  s8 word2;
  u8 result;
  u32 word3;
  GenObj_t31_0046ca50_ptr *entry;
  GenObj_t31_0046ca50_tmp2 *entry2;
  GenObj_t31_0046ca50_tmp3 *entry3;
  u64 result2;
  gen_callee_0046c314(frame.f_30, object);
  if (frame.f_30[0] != '\0')
  {
    entry3 = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046ca50_tmp2, object->f_0)) + (-0xc))))));
    entry2 = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046ca50_tmp2, object->f_0)) + (-0xc))))));
    if (entry3->f_75 == '\0')
    {
      result = gen_callee2_0045077c(entry3, 0x20);
      entry3->f_74_u8 = result;
      entry2 = GT_LOAD_P(GenObj_t31_0046ca50_tmp2, object->f_0);
      entry3->f_75_u8 = 1;
      word2 = entry3->f_74;
      entry2 = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry2) + (-12))))));
      word3 = entry2->f_c;
      entry = GT_LOAD_P(GenObj_t31_0046ca50_ptr, entry2->f_80);
    }
    else
    {
      word2 = entry3->f_74;
      word3 = entry2->f_c;
      entry = GT_LOAD_P(GenObj_t31_0046ca50_ptr, entry2->f_80);
    }
    if (entry == 0)
    {
      gen_callee_003569fc();
    }
    if (((word3 & 0x4a) == 0x40) || ((word3 & 0x4a) == 8))
    {
      frame.f_38 = entry2->f_78;
      frame.f_34 = frame.f_38 == 0;
      result2 = GT_LOAD_FN(GenVfn_0046ca50_1, GT_LOAD_P(GenVt_0046ca50_ptr, entry->f_0)->f_10)(entry, &frame.f_38, entry2, (s32) word2, value2);
      frame.f_40 = (u32) result2;
      frame.f_20 = (((u32) frame.f_20) & 0xffffffffU) | (((u64) (((u32) ((s8) (((u64) result2) >> 0x20))) & 255)) << 32);
      frame.f_3c = ((u32) (frame.f_20 >> 32)) & 255;
    }
    else
    {
      frame.f_48 = entry2->f_78;
      frame.f_44 = frame.f_48 == 0;
      result2 = GT_LOAD_FN(GenVfn_0046ca50_1, GT_LOAD_P(GenVt_0046ca50_ptr, entry->f_0)->f_c)(entry, &frame.f_48, entry2, (s32) word2, value2);
      frame.f_20 = (((u32) frame.f_20) & 0xffffffffU) | (((u64) (((u32) ((s8) (((u64) result2) >> 0x20))) & 255)) << 32);
    }
    word = (((u32) (frame.f_20 >> 32)) & 255) != '\0';
    frame.f_20 = result2;
    if (word)
    {
      entry2 = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046ca50_tmp2, object->f_0)) + (-0xc))))));
      gen_callee_00450cfc(entry2, entry2->f_14 | 1);
    }
  }
  if (((*((u32 *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046ca50_tmp2, frame.f_2c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_0046ca50_tmp2, frame.f_2c)->f_0 + (-0xc)))))) + 0xc)))) & 0x2000) != 0)
  {
    entry2 = gen_callee_0035e318();
    if ((entry2 == 0) && ((entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046ca50_tmp2, frame.f_2c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_0046ca50_tmp2, frame.f_2c)->f_0 + (-0xc)))))) + 0x78))))), entry != 0)))
    {
      entry2 = R8U_P(GT_LOAD_FN(GenVfn_0046ca50_2, GT_LOAD_P(GenVt_0046ca50_ptr, entry->f_0)->f_18)(entry));
      if (R8U_A(entry2) == (-1))
      {
        entry2 = R8U_P(((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046ca50_tmp2, frame.f_2c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(GenObj_t31_0046ca50_tmp2, frame.f_2c)->f_0 + (-0xc))))));
        gen_callee_00450cfc(entry2, entry2->f_14 | 1);
      }
    }
  }
  return object;
}
