/* GT PSP EBOOT 0x0046b818 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

GenObj_t31_arg0_52d4d1 *r8u_t31_0046b818(GenObj_t31_arg0_52d4d1 *object, GenObj_t31_arg1_9eba0d *object2)
{
  GenFrame_0046b818 frame;
  u8 result;
  u8 *handle;
  GenObj_t31_0046b818_ptr2 *entry;
  void *handle2;
  GenObj_t31_0046b818_tmp2 *entry2;
  GenObj_t31_0046b818_tmp3 *entry3;
  void *handle3;
  s8 *handle4;
  gen_callee_0046c314(frame.f_40, object);
  if (frame.f_40[0] != '\0')
  {
    handle2 = GT_LOAD_P(GenObj_t31_0046b818_tmp3, object->f_0);
    handle = GT_LOAD_P(void, object2->f_0);
    entry3 = R8U_P(*((s32 *) R8U_P(R8U_P(R8U_A((void *) handle) + (-0xc)))));
    entry2 = R8U_P(((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-0xc))))));
    handle3 = GT_LOAD_P(void, entry2->f_8);
    handle4 = (void *) handle;
    if (R8U_A(entry3) < R8U_A(handle3))
    {
      handle2 = R8U_P((R8U_A(__builtin_alloca((R8U_A((void *) handle3) + 0x1eU) & 0xfffffff0)) - R8U_A(frame.f_40)));
      handle4 = R8U_P(R8U_A(frame.f_40) + R8U_A(handle2));
      if (entry2->f_75 == '\0')
      {
        result = gen_callee2_0045077c(entry2, 0x20);
        entry2->f_74_u8 = result;
        entry2->f_75_u8 = 1;
      }
      gen_callee_0045b3e4(entry2, (s32) entry2->f_74, R8U_P(R8U_A(frame.f_40) + R8U_A(handle2)), handle, handle3, entry3, 0);
      handle2 = GT_LOAD_P(GenObj_t31_0046b818_tmp3, object->f_0);
      entry3 = handle3;
    }
    entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) handle2) + (-0xc)))))) + 0x78)))));
    handle2 = R8U_P(GT_LOAD_FN(GenVfn_0046b818_1, GT_LOAD_P(GenVt_0046b818_ptr2, entry->f_0)->f_30)(entry, handle4, entry3));
    if (R8U_A(entry3) == R8U_A(handle2))
    {
      entry3 = GT_LOAD_P(GenObj_t31_0046b818_tmp3, object->f_0);
    }
    else
    {
      entry3 = R8U_P((*((s32 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(GenObj_t31_0046b818_tmp3, object->f_0)) + (-0xc))))) + ((s32) R8U_A(object)));
      gen_callee_00450cfc(entry3, entry3->f_14 | 1);
      entry3 = GT_LOAD_P(GenObj_t31_0046b818_tmp3, object->f_0);
    }
    *((u32 *) R8U_P(R8U_P((((s32) R8U_A(object)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry3) + (-12)))))) + 8))) = 0;
  }
  if ((((((*((u32 *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046b818_tmp3, frame.f_3c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046b818_tmp3, frame.f_3c)->f_0) + (-0xc)))))) + 0xc)))) & 0x2000) != 0) && ((entry3 = gen_callee_0035e318(), entry3 == 0))) && ((entry = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046b818_tmp3, frame.f_3c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046b818_tmp3, frame.f_3c)->f_0) + (-0xc)))))) + 0x78))))), entry != 0))) && ((entry3 = R8U_P(GT_LOAD_FN(GenVfn_0046b818_2, GT_LOAD_P(GenVt_0046b818_ptr2, entry->f_0)->f_18)(entry)), R8U_A(entry3) == (-1))))
  {
    entry3 = R8U_P(((s32) R8U_A(GT_LOAD_P(GenObj_t31_0046b818_tmp3, frame.f_3c))) + (*((s32 *) R8U_P(R8U_P(GT_LOAD_P(struct R8U_Vt, GT_LOAD_P(GenObj_t31_0046b818_tmp3, frame.f_3c)->f_0) + (-0xc))))));
    gen_callee_00450cfc(entry3, entry3->f_14 | 1);
  }
  return object;
}
