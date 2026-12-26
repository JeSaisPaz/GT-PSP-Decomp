/* GT PSP EBOOT 0x000782f8 - leaf helper */
#include "gen_sg2_b4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void gen_sg2_b4_000782f8(GenObj_sg2_b4_arg0_6d5a5e *value, GenObj_sg2_b4_arg1_1e43ab *object2, u32 *object3)
{
  s16 state;
  u32 result;
  state = value->f_366;
  if (state < 0x30)
  {
    result = GT_LOAD_FN(GenVfn_000782f8_1, GT_LOAD_P(GenVt_000782f8_object2, object2->f_0)->f_10)(object2, object2, object3);
    *((u32 *) ((u8 *) (((u8 *) (((void *) value) + (state * 0xc))) + 0x124))) = result;
    GT_STORE_P(*((GT_PTR32(s32) *) ((u8 *) (((u8 *) (((void *) value) + (value->f_366 * 0xc))) + 0x128))), (void *) object2);
    *((u32 *) ((u8 *) (((u8 *) (((void *) value) + (value->f_366 * 0xc))) + 300))) = *object3;
    value->f_366 = value->f_366 + 1;
  }
  return;
}
