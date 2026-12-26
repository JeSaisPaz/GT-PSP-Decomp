/* GT PSP EBOOT 0x001d3300 - leaf helper */
#include "b07_proj_r2_01.h"
void fn_str_end_duration_001d3300(s32 value, s32 value2)
{
  Frame_001d3300 frame;
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0031c95c(gen_arru32_004f1268, gen_arru8_00488fe8, 0x29);
    FUN_0031c95c(gen_arru32_004f1260, gen_arru8_00488fd8, 2);
    FUN_00179534(gen_arru32_004f11cc, gen_str_004a30d4, gt_u32_from_ptr((const void *)gen_func_001d3d98), gt_u32_from_ptr((const void *)gen_func_001d3d54));
    GT_STORE_P(frame.slot_18 , (u8 *) GT_LOAD_P(void, gen_ptr_0048916c));
    frame.slot_14 = gen_data_00489170;
    FUN_004004a0(gen_arru32_004f1250, gen_str_004a30ec, &frame.slot_18, gen_arru8_004f11cc);
    GT_STORE_P(frame.slot_20 , (u8 *) GT_LOAD_P(void, gen_ptr_00489164));
    frame.slot_1c = gen_data_00489168;
    FUN_004004a0(gen_arru32_004f1240, gen_str_004a30fc, &frame.slot_20, gen_arru8_004f11cc);
    GT_STORE_P(frame.slot_28 , (u8 *) GT_LOAD_P(void, gen_ptr_0048915c));
    frame.slot_24 = gen_data_00489160;
    FUN_004004a0(gen_arru32_004f1230, gen_str_004a3110, &frame.slot_28, gen_arru8_004f11cc);
    GT_STORE_P(frame.slot_30 , (u8 *) GT_LOAD_P(void, gen_ptr_00489154));
    frame.slot_2c = gen_data_00489158;
    FUN_004004a0(gen_arru32_004f1220, gen_str_004a3124, &frame.slot_30, gen_arru8_004f11cc);
    GT_STORE_P(frame.slot_38 , (u8 *) GT_LOAD_P(void, gen_ptr_0048914c));
    frame.slot_34 = gen_data_00489150;
    FUN_004004a0(gen_arru32_004f1210, gen_str_004a3134, &frame.slot_38, gen_arru8_004f11cc);
    GT_STORE_P(frame.slot_40 , (u8 *) GT_LOAD_P(void, gen_ptr_00489144));
    frame.slot_3c = gen_data_00489148;
    FUN_004004a0(gen_arru32_004f1200, gen_str_004a3144, &frame.slot_40, gen_arru8_004f11cc);
    GT_STORE_P(frame.slot_48 , (u8 *) GT_LOAD_P(void, gen_ptr_0048913c));
    frame.slot_44 = gen_data_00489140;
    FUN_004004a0(gen_arru32_004f11f0, gen_str_004a315c, &frame.slot_48, gen_arru8_004f11cc);
    GT_STORE_P(frame.slot_50 , (u8 *) GT_LOAD_P(void, gen_ptr_00489134));
    frame.slot_4c = gen_data_00489138;
    FUN_004004a0(gen_arru32_004f11e0, gen_str_004a3164, &frame.slot_50, gen_arru8_004f11cc);
  }
  return;
}
