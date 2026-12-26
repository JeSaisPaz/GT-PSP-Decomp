/* GT PSP EBOOT 0x003aa2fc - componentwise Vec3 add: out = a + b. */
#include "r7_light.h"

void light_vec3_add_003aa2fc(float *out, float *a, float *b)
{
    out[0] = a[0] + b[0];
    out[1] = a[1] + b[1];
    out[2] = a[2] + b[2];
}
