/* GT PSP EBOOT 0x000c5f48 - adapted operation */
#include "r2_tail_ops.h"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"

void r2_tail_000c5f48_op(GenObj_tailfin_arg0_feefd5 *arg, u32 arg_b)
{
  GenObj_tailfin_000c5f48_tmp *item;
  s32 index_a;
  s32 status;
  s32 index;
  u8 *cursor;
  u8 *cursor2;
  u8 *cursor3;
  u8 *cursor4;
  if ((((arg->f_c == 0) || (arg->f_10 == 0)) || (arg->f_14 == 0)) || (((GT_LOAD_P(GenObj_tailfin_GenObjNest_000c5f48_1, arg->f_18) == 0) || (arg->f_1c < 0)) || ((arg->f_20 < 0) || ((status = r2_fn_002f2d14(GT_LOAD_P(GenObj_tailfin_GenObjNest_000c5f48_1, arg->f_18)), status == 0)))))
  {
    return;
  }
  r2_fn_0035311c(0x481);
  r2_fn_00354874(0x6f);
  r2_fn_0035477c(GenBitsF32(((u32)( 0x3d4ccccd))), 6);
  r2_fn_00350fb8(0x6a);
  r2_fn_00350fb8(100);
  r2_fn_00350fb8(0x78);
  r2_fn_00354874(0x8002);
  r2_fn_00354874(0x70);
  r2_fn_00350fb8(0x6c);
  r2_fn_00354a74(0);
  r2_fn_00354ad0(1, 1, 1, 1);
  r2_fn_00351aac(0, 1);
  r2_fn_00351aac(2, 0x8000);
  r2_fn_00351aac(1, 0);
  r2_fn_00351aac(5, 1);
  r2_fn_00351aac(6, 1);
  r2_fn_00351aac(4, 1);
  r2_fn_00351aac(3, 1);
  r2_fn_00351b90();
  r2_fn_003544d0(0x400, 0x302, 0x303);
  r2_fn_00354874(2);
  if (arg->f_28 < 1)
  {
    index = ((s32)( arg->f_24));
  }
  else
  {
    index_a = 0;
    cursor = (((void *)( arg))) + 0x120;
    cursor2 = (((void *)( arg))) + 0xe0;
    cursor3 = (((void *)( arg))) + 0xa0;
    cursor4 = (((void *)( arg))) + 0x60;
    item = ((void *)( arg));
    do
    {
      r2_fn_002f2ce0(GT_LOAD_P(GenObj_tailfin_GenObjNest_000c5f48_1, arg->f_18)->f_18 + (arg->f_1c * 0x98), 0);
      r2_fn_000c5918(arg, cursor4, 0);
      r2_fn_000c5918(arg, cursor3, 1);
      r2_fn_002f2ce0(GT_LOAD_P(GenObj_tailfin_GenObjNest_000c5f48_1, arg->f_18)->f_18 + (arg->f_20 * 0x98), 0);
      r2_fn_000c5918(arg, cursor2, 0);
      r2_fn_000c5918(arg, cursor, 1);
      index_a = index_a + 1;
      cursor4 = cursor4 + 0x108;
      cursor3 = cursor3 + 0x108;
      cursor2 = cursor2 + 0x108;
      cursor = cursor + 0x108;
      item = (((void *)( item))) + 0x108;
    }
    while (index_a < arg->f_28);
    index = ((s32)( arg->f_24));
  }
  if (index < 0)
  {
    r2_fn_002f7ef4();
    return;
  }
  r2_fn_002f2ce0(GT_LOAD_P(GenObj_tailfin_GenObjNest_000c5f48_1, arg->f_18)->f_18 + (index * 0x98), 0);
  r2_fn_003544d0(0x400, 0x302, 1);
  r2_fn_000c5c08(arg, arg_b);
  r2_fn_00350fb8(0x8002);
  r2_fn_00354a74(1);
  r2_fn_00354874(0x6d);
  r2_fn_00354874(0x6a);
  return;
}
