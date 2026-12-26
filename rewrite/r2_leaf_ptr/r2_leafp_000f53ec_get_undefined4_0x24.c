/* GT PSP EBOOT 0x000f53ec - copy two 32-bit record fields */
#include "r2_leaf_ptr.h"

R2LeafpOut_000f53ec *r2_leafp_000f53ec_get_undefined4_0x24(R2LeafpSource_000f53ec *src, R2LeafpOut_000f53ec *out)
{
  out->f_0 = src->f_24;
  out->f_4 = src->f_28;
  return out + 1;
}
