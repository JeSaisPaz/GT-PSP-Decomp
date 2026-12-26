/* GT PSP EBOOT 0x00451fdc - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_00451fdc(u8 *object, GenObj_t31_arg1_762419 *object2, s8 value3)
{
  u32 state;
  u8 *handle;
  u32 state2;
  GenObj_t31_00451fdc_tmp3 *entry;
  GenObj_t31_00451fdc_ptr2 *entry2;
  GenObj_t31_00451fdc_tmp4 *entry3;
  entry = GT_LOAD_P(GenObj_t31_00451fdc_tmp3, object2->f_0);
  *object = 0;
  if ((*((s32 *) R8U_P(R8U_P((((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12)))))) + 0x14)))) == 0)
  {
    if ((*((s32 *) R8U_P(R8U_P((((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12)))))) + 0x70)))) != 0)
    {
      gen_callee_0046c238(R8U_P(*((s32 *) R8U_P(R8U_P((((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12)))))) + 0x70)))));
      entry = GT_LOAD_P(GenObj_t31_00451fdc_tmp3, object2->f_0);
    }
    if (value3 == '\0')
    {
      state2 = 0;
      if (((*((u32 *) R8U_P(R8U_P((((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12)))))) + 0xc)))) & 0x1000) == 0)
        goto label_1;
      entry2 = R8U_P(GT_LOAD_P(s32, *((GT_PTR32(s32) *) R8U_P(R8U_P((((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12)))))) + 0x78)))));
      if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_00451fdc_1, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
      {
        state = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_00451fdc_1, entry2->f_8)->f_0;
      }
      else
      {
        state = GT_LOAD_FN(GenVfn_00451fdc_1, GT_LOAD_P(GenVt_00451fdc_ptr2, entry2->f_0)->f_24)(entry2);
        entry = GT_LOAD_P(GenObj_t31_00451fdc_tmp3, object2->f_0);
      }
      entry3 = R8U_P(*((s32 *) R8U_P(R8U_P((((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12)))))) + 0x7c))));
      if (entry3 == 0)
      {
        gen_callee_003569fc();
      }
      state2 = 2;
      if ((state == 0xffffffff) || ((state2 = 0, ((*((u8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry3->f_18)) + (state & 0xff))))) & 8) == 0)))
        goto label_1;
      handle = (void *) GT_LOAD_P(GenObj_t31_GenObjNest_00451fdc_1, entry2->f_8);
      while (1)
      {
        if (R8U_A(handle) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
        {
          state2 = (u32) (*handle);
          GT_STORE_P(entry2->f_8 , R8U_P((s32) (R8U_A((void *) handle) + 1)));
        }
        else
        {
          state2 = GT_LOAD_FN(GenVfn_00451fdc_1, GT_LOAD_P(GenVt_00451fdc_ptr2, entry2->f_0)->f_28)(entry2);
        }
        state = 0xffffffff;
        if (state2 != 0xffffffff)
        {
          if (R8U_A((void *) GT_LOAD_P(GenObj_t31_GenObjNest_00451fdc_1, entry2->f_8)) < R8U_A((void *) GT_LOAD_P(void, entry2->f_c)))
          {
            state = (u32) GT_LOAD_P(GenObj_t31_GenObjNest_00451fdc_1, entry2->f_8)->f_0;
          }
          else
          {
            state = GT_LOAD_FN(GenVfn_00451fdc_1, GT_LOAD_P(GenVt_00451fdc_ptr2, entry2->f_0)->f_24)(entry2);
          }
        }
        if (state == 0xffffffff)
        {
          entry = GT_LOAD_P(GenObj_t31_00451fdc_tmp3, object2->f_0);
          state2 = 2;
          goto label_1;
        }
        if (((*((u8 *) R8U_P(R8U_P(R8U_A((void *) GT_LOAD_P(void, entry3->f_18)) + (state & 0xff))))) & 8) == 0)
          break;
        handle = (void *) GT_LOAD_P(GenObj_t31_GenObjNest_00451fdc_1, entry2->f_8);
      }

      entry = GT_LOAD_P(GenObj_t31_00451fdc_tmp3, object2->f_0);
    }
  }
  state2 = 0;
  label_1:
  entry = R8U_P(((s32) R8U_A(object2)) + (*((s32 *) R8U_P(R8U_P(R8U_A((void *) entry) + (-12))))));

  state = entry->f_14;
  if ((state == 0) && (state2 == 0))
  {
    *object = 1;
    return;
  }
  gen_callee_00450cfc(entry, (state | state2) | 4);
  return;
}
