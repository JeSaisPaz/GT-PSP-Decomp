/* GT PSP EBOOT 0x000ff37c - adapted operation */
#include "r2_leaf_ops.h"

float r2_leaf_000ff37c_get_ushort_0x38(R2FloatGrid *grid, s32 column, s32 row)
{
  if (row < (((s32)( (((u32)( grid->row_count_38)))))))
  {
    return GT_LOAD_P(float, GT_LOAD_P(R2GridRow, grid->rows_58)[row].values_4)[column];
  }
  return 0.0f;
}
