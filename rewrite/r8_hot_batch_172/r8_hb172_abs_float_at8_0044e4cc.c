/* GT PSP EBOOT 0x0044e4cc - float at +8, negated when <= 0 */
#include "r8_hot_batch_172.h"

float r8_hb172_abs_float_at8_0044e4cc(const R8FloatAt8 *obj)
{
    float v = obj->value;
    if (v <= 0.0f)
        v = -v;
    return v;
}
