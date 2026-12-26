/* GT PSP EBOOT 0x00137A0C - initialize the level block and its five scale values. */
#include "r3_rows.h"

void leaf_00137a0c_init_level_scales(void)
{
  R3LevelBlock *block = &r3_rows_block_004d9ef8;
  R3LevelScales *scales = &r3_rows_scales_004eea14;
  float tenth = r3b_bitsf(0x3DCCCCCDu);
  float scale = r3b_bitsf(0x4031C71Du);
  float f8;
  float f3;
  float f4;
  float f5;
  float f6;
  u32 row;
  r3_fn_001379c8(&block->pair_a_0B, &block->pair_b_0C);
  for (row = 0u; row != 2u; ++row)
  {
    r3_fn_001379c8(&block->rows[row].pair_a_02, &block->rows[row].pair_b_03);
    r3_fn_001379c8(&block->rows[row].edge_a_0A, &block->rows[row].edge_b_0B);
  }

  r3_fn_001379c8(&block->value_35, &block->value_37);
  if (block->flag_02 == 0u)
    block->flag_02 = 1u;
  r3_fn_00136a4c(block);
  f8 = gt_fpu_cvt_s_w((s32) block->value_38);
  f3 = gt_fpu_cvt_s_w((s32) block->value_34);
  f4 = gt_fpu_cvt_s_w((s32) block->value_35);
  f5 = gt_fpu_cvt_s_w((s32) block->value_37);
  f6 = gt_fpu_cvt_s_w((s32) block->value_36);
  scales->top_10 = gt_fpu_mul(f8, tenth);
  scales->begin_04 = gt_fpu_mul(f4, scale);
  scales->high_0C = gt_fpu_mul(f5, scale);
  scales->low_08 = gt_fpu_mul(f6, tenth);
  scales->base_00 = gt_fpu_mul(f3, tenth);
}


