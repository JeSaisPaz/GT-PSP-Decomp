/* GT PSP EBOOT 0x000b42dc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000b42dc_op(void)
{
  GenFrame_000b42dc frame;
  u8 *cursor;
  s32 state;
  GenObj_rem_000b42dc_ptr *entry;
  void *handle;
  GenObj_rem_000b42dc_ptr2 *entry2;
  u8 *cursor2;
  gen_callee_cae48b_003adb20(GT_LOAD_P(void, gen_ptr_00571fc0), gen_data_00571fc4, frame.f_2f);
  cursor = GT_LOAD_P(void, gen_ptr_00571fc0);
  if (GT_LOAD_P(void, gen_ptr_00571fc0) != 0)
  {
    if ((gen_u8_00571f50 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571f50), state != 0)))
    {
      GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(0x1001));
      GT_STORE_P(gen_ptr_00571f68 , gen_arru8_00571f68);
      gen_data_00571f6c = 0;
      gen_data_00571f60 = 0;
      gen_data_00571f64 = 0;
      GT_STORE_P(gen_ptr_00571f70 , (GenObj_rem_000b42dc_ptr *) gen_arru8_00571f68);
      gen_data_00571f78 = 0;
      gen_data_00571f7c = 0;
      gen_data_00571f80 = 0;
      gen_data_00571f5c = 0;
      gen_callee_a3228d_00360494(gen_arru8_00571f50);
      gen_callee_f4ab13_00373b1c(gen_code_000b4234);
    }
    entry2 = (void *) (cursor + (-8));
    while (1)
    {
      entry = (GenObj_rem_000b42dc_ptr *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
      if ((((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) entry2) && ((void *) entry2 < (void *) entry)) ||
          (((void *) entry <= (void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)) && (((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) entry2) || ((void *) entry2 < (void *) entry))))
        break;
      GT_STORE_P(gen_ptr_00571f70 , entry);
    }

    gen_data_00571f7c = gen_data_00571f7c - (*((s32 *) (cursor + (-4))));
    entry = (GenObj_rem_000b42dc_ptr *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
    if (((void *) (((void *) entry2) + (((*((s32 *) (cursor + (-4)))) * 2) * 4))) == (void *) entry)
    {
      handle = (void *) GT_LOAD_P(void, entry->f_0);
      *((s32 *) (cursor + (-4))) = (*((s32 *) (cursor + (-4)))) + entry->f_4;
      GT_STORE_P(entry2->f_0_ptr2 , handle);
    }
    else
    {
      GT_STORE_P(entry2->f_0_ptr1 , entry);
    }
    if ((void *) entry2 == (((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)) + (GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 * 2)))
    {
      handle = GT_LOAD_P(GenObj_rem_000b42dc_ptr, entry2->f_0);
      GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 = GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 + *((s32 *) (cursor + (-4)));
      GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , handle);
    }
    else
    {
      GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , (void *) entry2);
    }
  }
  gen_data_00571fb0 = 0;
  gen_callee_0a4bf1_003adb30(GT_LOAD_P(void, gen_ptr_00571f9c), gen_data_00571fa0, &frame.f_30);
  cursor2 = GT_LOAD_P(void, gen_ptr_00571f9c);
  if (GT_LOAD_P(void, gen_ptr_00571f9c) != 0)
  {
    if ((gen_u8_00571f50 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571f50), state != 0)))
    {
      GT_STORE_P(gen_ptr_00571f74 , gt_ptr_from_u32(0x1001));
      GT_STORE_P(gen_ptr_00571f68 , gen_arru8_00571f68);
      gen_data_00571f6c = 0;
      gen_data_00571f60 = 0;
      gen_data_00571f64 = 0;
      GT_STORE_P(gen_ptr_00571f70 , (GenObj_rem_000b42dc_ptr *) gen_arru8_00571f68);
      gen_data_00571f78 = 0;
      gen_data_00571f7c = 0;
      gen_data_00571f80 = 0;
      gen_data_00571f5c = 0;
      gen_callee_a3228d_00360494(gen_arru8_00571f50);
      gen_callee_f4ab13_00373b1c(gen_code_000b4234);
    }
    entry2 = (void *) (cursor2 + (-8));
    while (1)
    {
      entry = (GenObj_rem_000b42dc_ptr *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
      if ((((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) entry2) && ((void *) entry2 < (void *) entry)) ||
          (((void *) entry <= (void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)) && (((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70) < (void *) entry2) || ((void *) entry2 < (void *) entry))))
        break;
      GT_STORE_P(gen_ptr_00571f70 , entry);
    }

    gen_data_00571f7c = gen_data_00571f7c - (*((s32 *) (cursor2 + (-4))));
    entry = (GenObj_rem_000b42dc_ptr *) GT_LOAD_P(void, GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0);
    if (((void *) (((void *) entry2) + (((*((s32 *) (cursor2 + (-4)))) * 2) * 4))) == (void *) entry)
    {
      handle = (void *) GT_LOAD_P(void, entry->f_0);
      *((s32 *) (cursor2 + (-4))) = (*((s32 *) (cursor2 + (-4)))) + entry->f_4;
      GT_STORE_P(entry2->f_0_ptr2 , handle);
    }
    else
    {
      GT_STORE_P(entry2->f_0_ptr1 , entry);
    }
    if ((void *) entry2 == (((void *) GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)) + (GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 * 2)))
    {
      handle = GT_LOAD_P(GenObj_rem_000b42dc_ptr, entry2->f_0);
      GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 = GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_4 + *((s32 *) (cursor2 + (-4)));
      GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , handle);
    }
    else
    {
      GT_STORE_P(GT_LOAD_P(GenObj_rem_000b42dc_ptr, gen_ptr_00571f70)->f_0 , (void *) entry2);
    }
  }
  return;
}
