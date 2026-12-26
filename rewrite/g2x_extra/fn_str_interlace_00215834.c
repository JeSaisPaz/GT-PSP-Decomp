/* GT PSP EBOOT 0x00215834 - leaf helper */
#include "g2x_extra.h"
void fn_str_interlace_00215834(s32 value, s32 value2)
{
  Frame_00215834 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_00179534(gen_arru32_004f2298, gen_str_004a5d1c, gt_u32_from_ptr((const void *) gen_func_0021608c), gt_u32_from_ptr((const void *) gen_func_00215f24));
    GT_STORE_P(frame.slot_18 , (void *) GT_LOAD_P(void, gen_ptr_0048a418));
    frame.slot_14 = gen_data_0048a41c;
    FUN_00414eb0(gen_arru32_004f233c, gen_str_004a5d2c, &frame.slot_18, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_20 , (void *) GT_LOAD_P(void, gen_ptr_0048a410));
    frame.slot_1c = gen_data_0048a414;
    FUN_00414eb0(gen_arru32_004f232c, gen_str_004a5d38, &frame.slot_20, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_28 , (void *) GT_LOAD_P(void, gen_ptr_0048a408));
    frame.slot_24 = gen_data_0048a40c;
    FUN_00414eb0(gen_arru32_004f231c, gen_str_004a5d44, &frame.slot_28, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_30 , (void *) GT_LOAD_P(void, gen_ptr_0048a400));
    frame.slot_2c = gen_data_0048a404;
    FUN_00414eb0(gen_arru32_004f230c, gen_str_004a5d54, &frame.slot_30, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_38 , (void *) GT_LOAD_P(void, gen_ptr_0048a3f8));
    frame.slot_34 = gen_data_0048a3fc;
    FUN_00414eb0(gen_arru32_004f22fc, gen_str_004a5d60, &frame.slot_38, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_40 , (void *) GT_LOAD_P(void, gen_ptr_0048a3f0));
    frame.slot_3c = gen_data_0048a3f4;
    FUN_00414eb0(gen_arru32_004f22ec, gen_str_004a5d68, &frame.slot_40, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_48 , (void *) GT_LOAD_P(void, gen_ptr_0048a3e8));
    frame.slot_44 = gen_data_0048a3ec;
    FUN_00414eb0(gen_arru32_004f22dc, gen_str_004a5d70, &frame.slot_48, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, gen_ptr_0048a3e0));
    frame.slot_4c = gen_data_0048a3e4;
    FUN_00414eb0(gen_arru32_004f22cc, gen_arru8_004a5d78, &frame.slot_50, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_58 , (void *) GT_LOAD_P(void, gen_ptr_0048a3d8));
    frame.slot_54 = gen_data_0048a3dc;
    FUN_00414eb0(gen_arru32_004f22bc, gen_str_004a5d7c, &frame.slot_58, gen_arru8_004f2298);
    GT_STORE_P(frame.slot_60 , (void *) GT_LOAD_P(void, gen_ptr_0048a3d0));
    frame.slot_5c = gen_data_0048a3d4;
    FUN_00414eb0(gen_arru32_004f22ac, gen_str_004a5d88, &frame.slot_60, gen_arru8_004f2298);
  }
  return;
}
