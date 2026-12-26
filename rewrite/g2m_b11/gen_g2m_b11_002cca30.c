/* GT PSP EBOOT 0x002cca30 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002cca30(Arg0Object_cfe8dc *value)
{
  s32 state;
  LocalView_g2m_b11_002cca30_tmp2 *object_ptr;
  s32 status;
  FUN_003541f4(0.0f, 0.0f, 0.0f, 1.0f);
  FUN_00354218(2);
  if (((7 < value->u32_68) || ((object_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((u8 *) (((void *) value) + (value->u32_68 * 4))) + 0x74))), object_ptr == 0))) || ((state = FUN_002f2ce8(object_ptr), state == 0)))
  {
    return;
  }
  thunk_FUN_0034e578(GT_LOAD_P(void, object_ptr->voidptr_18), 0);
  FUN_00352a00(1);
  FUN_003529a0();
  FUN_00352510();
  FUN_00351ef4(-240.0f, 240.0f, -136.0f, 136.0f, -1.0f, 1.0f);
  FUN_00352a00(0);
  FUN_003529a0();
  FUN_00352510();
  FUN_00350fb8(0x6a);
  FUN_00350fb8(0x70);
  FUN_00350fb8(0x6f);
  FUN_00350fb8(0x6c);
  FUN_00354874(0x8002);
  FUN_00354874(2);
  FUN_00354444(0x302, 0x303);
  if ((gen_u8_0053c4a0 == '\0') && ((status = FUN_0036041c(gen_arrs8_0053c4a0), status != 0)))
  {
    gen_data_004dbb2c = 0xc3080000;
    gen_data_004dbb18 = 0xc3700000;
    gen_data_004dbb1c = 0xc3080000;
    gen_data_004dbb10 = 0xc3700000;
    FUN_00360494(gen_arru8_0053c4a0);
  }
  FUN_00355838();
  FUN_0034f978(value->f32_6c, 4, gen_arru8_0048c7b0, 4, gen_arru8_004dbb10, gen_arru8_0048c790, gen_arru8_0048c750);
  FUN_00352a00(1);
  FUN_00352940();
  FUN_00352a00(0);
  FUN_00352940();
  return;
}
