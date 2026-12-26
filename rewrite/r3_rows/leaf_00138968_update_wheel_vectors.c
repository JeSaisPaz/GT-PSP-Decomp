/* GT PSP EBOOT 0x00138968 - rebuild each wheel's three-vector from the blended components. */
#include "r3_rows.h"

void leaf_00138968_update_wheel_vectors(R3CarHolder *self)
{
    u32 wheel_index;

    for (wheel_index = 0u; wheel_index < 4u; ++wheel_index) {
        R3WheelConfig *wheel = r3_fn_00138780(self, wheel_index);
        float base = r3_fn_0013891c(self, wheel_index);
        float values[3];
        u32 component;

        for (component = 0u; component < 3u; ++component)
            values[component] = r3_fn_0013880c(base, self, wheel_index, component);
        wheel->value_00 = values[0];
        wheel->value_04 = values[2];
        wheel->value_08 = r3b_neg(values[1]);
    }
}
