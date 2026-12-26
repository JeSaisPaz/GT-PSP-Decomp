/* GT PSP EBOOT 0x000d014c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_rem_arg0_4ff9b6 *r2_rem_000d014c_op(GenObj_rem_arg0_4ff9b6 *value, GenObj_rem_arg1_9eba0d *object2, u32 value3, s32 value4)
{
  GenFrame_000d014c frame;
  u8 state;
  u32 result;
  u8 *handle;
  gen_callee_e1b399_000cef9c(value);
  gen_callee_e1b399_000cef9c(frame.f_44);
  result = gen_callee_11a2c1_000d0fa8(((void *) GT_LOAD_P(void, object2->f_0)) + 4);
  gen_callee_14b9ed_000cfe98(frame.f_68, object2, value3, result);
  gen_callee_206291_000cefc8(frame.f_44, frame.f_68);
  if (value4 == 7)
  {
    value3 = 0;
  }
  switch (*((u32 *) (((void *) gen_arru32_004d9244) + (value4 * 0x18))))
  {
    case 0:
      gen_callee_706222_000cf424(frame.f_8c, object2, 0, value3);
      gen_callee_06a6c7_000cefc8(value, frame.f_8c);
      state = value->f_20;
      break;

    case 1:
      gen_callee_706222_000cf424(frame.f_b0, object2, 1, value3);
      gen_callee_06a6c7_000cefc8(value, frame.f_b0);
      state = value->f_20;
      break;

    case 2:
      handle = frame.f_d4;
      goto label_1;

    case 3:
      handle = frame.f_f8;
      label_1:
    gen_callee_96bb14_000cfda0(handle, object2, value3, value4);

      gen_callee_06a6c7_000cefc8(value, handle);
      state = value->f_20;
      break;

    case 4:
      gen_callee_167e70_000cfd10(frame.f_11c, object2);
      gen_callee_06a6c7_000cefc8(value, frame.f_11c);
      state = value->f_20;
      break;

    case 5:
      gen_callee_ada92c_000d0014(frame.f_140, object2, value3);
      gen_callee_06a6c7_000cefc8(value, frame.f_140);

    default:
      state = value->f_20;

  }

  if (state == '\0')
  {
    gen_callee_206291_000cefc8(value, frame.f_44);
  }
  return value;
}
