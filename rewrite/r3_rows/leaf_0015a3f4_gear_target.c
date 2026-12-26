/* GT PSP EBOOT 0x0015A3F4 - gear-target state machine with countdown and direction. */
#include "r3_rows.h"

s32 leaf_0015a3f4_gear_target(R3CarHolder *self)
{
    R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, self->car);
    R3CarSpec *spec = GT_LOAD_P(R3CarSpec, self->spec);
    u8 wait = car->half_50C == 3u ? 0x0Cu : 1u;
    u8 item;
    u8 timer;
    u8 next;
    s8 direction;
    s32 result;
    u32 limit;

    if (car->byte_0E != 0u)
        return r3_fn_00159ec8(self, 0u);
    switch (car->byte_04) {
    case 0u:
        return r3_fn_00159ec8(self, 0u);
    case 1u:
        item = car->gear_5F8;
        direction = car->sbyte_511;
        if (car->sbyte_510 != 0) {
            if (item == 0u)
                return -1;
            return 0;
        }
        if (item == 0u) {
            if (0.0f < car->value_530) {
                result = r3_fn_00159d80(car->value_6C4, self, 0);
                if (result != 0)
                    return result;
                return 1;
            }
        }
        timer = car->byte_512;
        if (timer == 0u) {
            limit = (u32)spec->gear_profile.byte_10;
            if (direction < 1 || limit <= (u32)item) {
                if (direction >= 0)
                    return -1;
                if (((s32) item) < 2)
                    return -1;
                car->byte_512 = wait;
                return (s32)item - 1;
            }
            car->byte_512 = wait;
            return (s32)item + 1;
        }
        next = (u8)(timer - 1u);
        car->byte_512 = next;
        if (next != 0u)
            return -1;
        if (direction != 0)
            car->byte_512 = 1u;
        return -1;
    case 2u:
        return r3_fn_00159ec8(self, 1u);
    case 3u:
    case 4u:
    case 6u:
        item = car->gear_5F8;
        timer = car->byte_512;
        if (timer == 0u) {
            if (car->sbyte_510 != 0) {
                if (item == 0u)
                    return -1;
                car->byte_512 = wait;
                return 0;
            }
            direction = car->sbyte_511;
            limit = (u32)spec->gear_profile.byte_10;
            if (direction > 0 && (u32)item < limit) {
                car->byte_512 = wait;
                return (s32)item + 1;
            }
            if (direction >= 0)
                return -1;
            if (((s32) item) < 2)
                return -1;
            car->byte_512 = wait;
            return (s32)item - 1;
        }
        next = (u8)(timer - 1u);
        car->byte_512 = next;
        if (next != 0u)
            return -1;
        if (car->half_510 == 0u)
            return -1;
        car->byte_512 = 1u;
        return -1;
    case 5u:
        item = car->gear_5F8;
        timer = car->byte_512;
        if (timer == 0u) {
            direction = car->sbyte_511;
            limit = (u32)spec->gear_profile.byte_10;
            if (direction > 0 && (u32)item < limit) {
                car->byte_512 = wait;
                return (s32)item + 1;
            }
            if (direction >= 0)
                return -1;
            if (item == 0u)
                return -1;
            car->byte_512 = wait;
            return (s32)item - 1;
        }
        next = (u8)(timer - 1u);
        car->byte_512 = next;
        if (next != 0u)
            return -1;
        if (car->sbyte_511 != 0)
            car->byte_512 = 1u;
        return -1;
    default:
        return -1;
    }
}
