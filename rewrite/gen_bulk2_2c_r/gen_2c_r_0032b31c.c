/* GT PSP EBOOT 0x0032b31c - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032b31c(GenObj_2c_r_arg0_7a8f16 *object)
{
  u32 result;
  GT_STORE_P(object->f_0 , gen_tbl_004d6720);
  object->f_a0 = 0;
  object->f_a8 = 0;
  object->f_a4 = 0;
  object->f_ac = 0;
  object->f_6 = 1;
  object->f_c = 0xffffffff;
  object->f_4 = 0;
  object->f_5 = 0;
  object->f_7 = 0;
  object->f_8 = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  object->f_8f8 = 0;
  gen_callee_00324dcc(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object))))))))))))) + 0x8fc);
  object->f_12b0 = 0;
  object->f_12b4 = 0;
  object->f_9640 = 0;
  object->f_9644 = 0;
  object->f_963c = 0xffffffff;
  object->f_12a8 = 0xffffffff;
  object->f_9638 = 0xffffffff;
  object->f_9648 = 0;
  result = gen_callee_0032b17c(0x4c00, 0);
  object->f_964c = result;
  gen_callee2_00332018(((void *) object) + 0x1c, 0, 0x80);
  gen_callee2_00332018(((void *) object) + 0xb0, 0, 0x848);
  gen_callee2_00332018(((void *) object) + 0x928, 0, 0x980);
  gen_callee2_00332018(((void *) object) + 0x12b8, 0, 0x8300);
  gen_callee2_00332018(((void *) object) + 0x95b8, 0, 0x80);
  GT_STORE_P(gen_ptr_00565160 , object);
  return;
}
