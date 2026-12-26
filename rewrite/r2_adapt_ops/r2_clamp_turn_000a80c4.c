/* GT PSP EBOOT 0x000a80c4 - clamp a turn angle to +/- 62.831856 */
#include "r2_adapt_ops.h"

float r2_clamp_turn_000a80c4(float angle)
{
    const float limit = 62.8318558f;
    const float neg_limit = -62.8318558f;

    if (angle >= neg_limit && angle <= limit)
        return angle;
    return angle < 0.0f ? neg_limit : limit;
}
