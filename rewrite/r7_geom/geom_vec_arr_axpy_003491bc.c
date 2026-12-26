/* GT PSP EBOOT 0x003491bc - add scaled source lanes to destination lanes */
#include "r7_geom.h"

void geom_vec_arr_axpy_003491bc(float scale, float *arr, s32 dst_idx, s32 src_idx)
{
  arr[dst_idx] = arr[dst_idx] + (arr[src_idx] * scale);
  arr[dst_idx + 2] = arr[dst_idx + 2] + (scale * arr[src_idx + 2]);
}
