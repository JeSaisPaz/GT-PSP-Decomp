/* GT PSP EBOOT 0x00349650 - add scaled source lanes with stride 3 */
#include "r7_geom.h"

void geom_vec_arr_axpy_stride3_00349650(float scale, float *arr, s32 dst_idx, s32 src_idx)
{
  arr[dst_idx] = arr[dst_idx] + (arr[src_idx] * scale);
  arr[dst_idx + 3] = arr[dst_idx + 3] + (scale * arr[src_idx + 3]);
  arr[dst_idx + 6] = arr[dst_idx + 6] + (scale * arr[src_idx + 6]);
}
