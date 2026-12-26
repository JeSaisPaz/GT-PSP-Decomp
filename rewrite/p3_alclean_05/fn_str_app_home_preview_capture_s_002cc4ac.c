/* GT PSP EBOOT 0x002cc4ac - leaf helper */
#include "p3_alclean_05.h"
void fn_str_app_home_preview_capture_s_002cc4ac(Arg0Object_18003d *object)
{
  Frame_002cc4ac frame;
  object->u32_0 = 0xfffffffe;
  object->u32_428 = 1;
  object->u32_420 = 1;
  object->u32_424 = 1;
  object->u8_10 = 1;
  object->f32_42c = GenBitsF32((u32) 0x40800000);
  object->u8_c = 1;
  object->u32_8 = 0x20;
  object->u8_4 = 0;
  object->u8_6 = 0;
  object->u8_d = 0;
  object->u8_e = 0;
  object->u8_f = 0;
  object->u32_414 = 0;
  object->u32_418 = 0;
  object->u32_41c = 0;
  object->u32_430 = 0;
  FUN_00329e38(frame.slot_30, 0x20);
  FUN_6377_00333640(((u8 *) object) + 0x11, gen_str_004b09e0, frame.slot_30);
  object->u32_211 = gen_data_004b0a00;
  object->u8_215 = gen_u8_004b0a04;
  return;
}
