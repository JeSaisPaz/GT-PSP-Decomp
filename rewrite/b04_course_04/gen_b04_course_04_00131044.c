/* GT PSP EBOOT 0x00131044 - leaf helper */
#include "b04_course_04.h"
void gen_b04_course_04_00131044(Arg0Object_dff5e3 *object)
{
  u8 *gen_ptr_004ee968_bytes = (u8 *) GT_LOAD_P(void, gen_ptr_004ee968);
  LocalView_b04_course_04_00131044_tmp *object_ptr;
  u32 word;
  u32 value;
  FUN_00130f78(((u64) (u32) (object->u32_4) << 32) | (u32) (object->u32_0));
  object_ptr = (LocalView_b04_course_04_00131044_tmp *) GT_LOAD_P(void, gen_ptr_004ee968);
  word = *((u32 *) (gen_ptr_004ee968_bytes + 0xc4));
  object->u32_58 = *((u32 *) (gen_ptr_004ee968_bytes + 0xc0));
  object->u32_5c = word;
  value = object_ptr->u32_cc;
  object->u32_60 = object_ptr->u32_c8;
  object->u32_64 = value;
  FUN_0012f88c();
  return;
}
