/* GT PSP EBOOT 0x0024cea8 - 0x0024ccf4 with the last colour fixed to (0, 0, 1, 1). */
#include "r4_call.h"

void r4_tgt_0024ccf4(float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19, void *object);

void r4_wrapper_0024cea8(float f12, float f13, float f14, float f15, void *object)
{
    r4_tgt_0024ccf4(f12, f13, f14, f15, 0.0f, 0.0f, 1.0f, 1.0f, object);
}
