/* GT PSP EBOOT 0x000ef400 - pull 'to' back to 'from' when farther than radius */
#include "r2_adapt_ops.h"

void r2_clamp_point_000ef400(float radius, u32 unused, R2Vec3 *from, R2Vec3 *to)
{
    const float dx = to->x_0 - from->x_0;
    const float dy = to->y_4 - from->y_4;
    const float dz = to->z_8 - from->z_8;
    const float distance_squared = dx * dx + dy * dy + dz * dz;
    float scale;

    (void)unused;
    if (!(radius * radius < distance_squared))
        return;
    scale = radius / __builtin_sqrtf(distance_squared);
    to->x_0 = from->x_0 + dx * scale;
    to->y_4 = from->y_4 + dy * scale;
    to->z_8 = from->z_8 + dz * scale;
}
