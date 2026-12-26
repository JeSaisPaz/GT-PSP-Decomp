/* GT PSP EBOOT 0x00005b8c - store four floats into the quad referenced by the holder. */
#include "r1_core.h"

void fn_00005b8c(GtCoreQuadHolder *holder, float x, float y, float z, float w)
{
    GT_LOAD_P(GtCoreQuad, holder->quad)->field_08 = x;
    GT_LOAD_P(GtCoreQuad, holder->quad)->field_0c = y;
    GT_LOAD_P(GtCoreQuad, holder->quad)->field_10 = z;
    GT_LOAD_P(GtCoreQuad, holder->quad)->field_14 = w;
}
