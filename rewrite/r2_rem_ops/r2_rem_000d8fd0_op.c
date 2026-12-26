/* GT PSP EBOOT 0x000d8fd0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000d8fd0_op(GenObj_rem_arg0_590e05 *value)
{
  s32 state;
  s32 offset;
  u32 result;
  s32 result2;
  GenObj_rem_000d8fd0_tmp5 *entry;
  u64 result3;
  offset = (*(u32 *) (void *) ((u8 *) value + 0x28));
  result = (*(u32 *) (void *) ((u8 *) value + 0x20));
  entry = GT_LOAD_P(GenObj_rem_000d8fd0_tmp5, (*(u32 *) (void *) ((u8 *) value + 0x1c)));
  result2 = offset + 200;
  gen_callee_763173_003304e0(result2);
  state = gen_callee_009863_000d88c0(offset, result);
  if (state != 0)
  {
    gen_callee_811320_0033057c(result2);
    GT_LOAD_FN(GenVfn_000d8fd0_1, value->f_24)(result, value);
    gen_callee_763173_003304e0(result2);
    (*(u32 *) (void *) ((u8 *) value + 0x20)) = 0xffffffff;
    (*(u32 *) (void *) ((u8 *) value + 0x30)) = 0xffffffff;
    (*(u32 *) (void *) ((u8 *) value + 0x34)) = 0xffffffff;
    (*(u8 *) (void *) ((u8 *) value + 0x2c)) = 0;
    state = gen_callee_009863_000d88c0(offset, result);
    if (state != 0)
    {
      gen_callee_811320_0033057c(result2);
      gen_callee_282a49_000e3f1c(entry);
      gen_callee_323fc1_000e4688(entry);
      return;
    }
    entry->f_2c8 = 3;
    result3 = gen_callee_e4ff4d_000d5c24(offset, 0, *((u32 *) gt_ptr_from_u32(offset + 0x90)), *((u32 *) gt_ptr_from_u32(offset + 0x94)));
    entry->f_2d0 = result3;
    entry->f_2b4 = 0;
  }
  gen_callee_811320_0033057c(result2);
  return;
}
