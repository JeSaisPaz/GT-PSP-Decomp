/* GT PSP EBOOT 0x0034a24c - add scaled source lanes with stride 4 */
#include "r7_geom.h"

void geom_vec_arr_axpy_stride4_0034a24c(float scale, float *arr, s32 dst_idx, s32 src_idx)
{
  arr[dst_idx] = arr[dst_idx] + (arr[src_idx] * scale);
  arr[dst_idx + 4] = arr[dst_idx + 4] + (scale * arr[src_idx + 4]);
  arr[dst_idx + 8] = arr[dst_idx + 8] + (scale * arr[src_idx + 8]);
  arr[dst_idx + 12] = arr[dst_idx + 12] + (scale * arr[src_idx + 12]);
}
