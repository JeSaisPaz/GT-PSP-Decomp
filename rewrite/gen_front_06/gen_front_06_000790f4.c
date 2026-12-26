/* GT PSP EBOOT 0x000790f4 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_000790f4(GenObj_front_06_arg0_da8a2d *object)
{
  u32 *handle;
  u32 word;
  word = 0x447a0000;
  gen_callee_e9c0bd_0039c210();
  gen_callee_cb06cc_0039c140(object);
  gen_callee_b2522d_0039dc34(object);
  gen_callee_b23e67_0039e360(&object->f_4);
  object->f_4 = GenBitsF32((u32) 0x3f800000);
  gen_callee_debf76_0039e2d4(&object->f_8);
  object->f_8 = GenBitsF32((u32) 0x3f666666);
  gen_callee_8370bd_0039e1e4(&object->f_c);
  object->f_c = GenBitsF32((u32) word);
  gen_callee_69c4bc_0039e0f4(&object->f_10);
  object->f_10 = GenBitsF32((u32) 0x3f800000);
  gen_callee_64cb45_0039e004(&object->f_14);
  object->f_14 = 0;
  gen_callee_f0fcb9_0039df14(&object->f_18);
  object->f_18 = GenBitsF32((u32) 0x43480000);
  gen_callee_f91f91_0039de24(((void *) object) + 28);
  object->f_1c = 0;
  gen_callee_a19027_0039dba8(((void *) object) + 4);
  gen_callee_bb928b_0039d704(((void *) object) + 32);
  gen_callee_7541f4_0039d678(((void *) object) + 48);
  object->f_30 = GenBitsF32((u32) 0x42c80000);
  gen_callee_1fe8a7_0039d588(((void *) object) + 52);
  object->f_34 = GenBitsF32((u32) word);
  gen_callee_c4e756_0039d498(((void *) object) + 56);
  object->f_38 = 0;
  gen_callee_b51d5e_0039dab8(((void *) object) + 32);
  gen_callee_a8fedc_0039f718(((void *) object) + 60);
  handle = ((void *) object) + 1004;
  gen_callee_8a0956_0039be44(((void *) object) + 988);
  gen_callee_e5a829_0039d964(((void *) object) + 988);
  gen_callee_b31c13_0039bc30(handle);
  object->f_3f4 = GenBitsF32((u32) 0);
  object->f_3f0 = GenBitsF32((u32) 0);
  object->f_3ec = GenBitsF32((u32) 0);
  gen_callee_881c6b_0039bb40(handle);
  gen_callee_0d5be7_0039b960(((void *) object) + 1016);
  object->f_3ec = GenBitsF32((u32) 0);
  object->f_3f0 = GenBitsF32((u32) 0);
  object->f_3f4 = GenBitsF32((u32) 0);
  object->f_3f8 = 1;
  gen_callee_b25d5e_0039ba50(handle);
  object->f_0 = 1;
  object->f_40 = GenBitsF32((u32) 0x3f800000);
  object->f_5c = GenBitsF32((u32) 0x3f333333);
  object->f_64 = GenBitsF32((u32) 0x3f333333);
  object->f_60 = GenBitsF32((u32) 0x3f333333);
  object->f_68 = GenBitsF32((u32) 0x3f800000);
  object->f_6c = GenBitsF32((u32) 0x3f800000);
  object->f_78 = GenBitsF32((u32) 0x3f800000);
  object->f_70 = GenBitsF32((u32) 0x3f800000);
  object->f_74 = GenBitsF32((u32) 0x3f800000);
  object->f_4c = 0;
  object->f_58 = GenBitsF32((u32) 0x3f800000);
  object->f_50 = 0;
  object->f_54 = 0;
  object->f_3dc = GenBitsF32((u32) 0x3e99999a);
  object->f_3e4 = GenBitsF32((u32) 0x3e99999a);
  object->f_3e8 = GenBitsF32((u32) 0x3f800000);
  object->f_3e0 = GenBitsF32((u32) 0x3e99999a);
  object->f_4 = GenBitsF32((u32) 0x3f800000);
  object->f_c = GenBitsF32((u32) 0x43c80000);
  object->f_3ec = GenBitsF32((u32) 0x3e4ccccd);
  object->f_3f4 = GenBitsF32((u32) 0x3e4ccccd);
  object->f_3f0 = GenBitsF32((u32) 0x3e4ccccd);
  return;
}
