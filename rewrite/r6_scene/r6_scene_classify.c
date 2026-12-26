/* GT PSP EBOOT 0x00325070 - classify a value by kind against the threshold tables. */
#include "r6_scene.h"

u32 r6_scene_classify(u32 value, u32 kind)
{
    const R6SceneClassLimitsA *a = &r6_scene_limits_0048fa00;
    const R6SceneClassLimitsB *b = &r6_scene_limits_0048f940;

    if (kind == 0u) {
        if (value < a->field_14) {
            if (value < 100u)
                return (u8) ((u8)(value > 9u));
            if (9999u < value)
                return (u8) (4);
            if (value < 1000u)
                return (u8) (2);
            return (u8) (3);
        }
        if (value < a->field_1c) {
            if (value < a->field_18)
                return (u8) (5);
            return (u8) (6);
        }
        if (a->field_24 <= value)
            return (u8) (9);
        if (value < a->field_20)
            return (u8) (7);
        return (u8) (8);
    }
    if (b->field_74 <= kind && (b->field_74 != kind || b->field_70 <= value)) {
        if (b->field_94 <= kind) {
            if (b->field_94 != kind)
                return (u8) (0x12);
            if (b->field_90 <= value)
                return (u8) (0x12);
        }
        if (kind < b->field_84 || (b->field_84 == kind && value < b->field_80)) {
            if (kind < b->field_7c)
                return (u8) (0x0e);
            if (b->field_7c == kind)
                return (u8) (value < b->field_78 ? 0x0e : 0x0f);
            return (u8) (0x0f);
        }
        if (kind < b->field_8c)
            return (u8) (0x10);
        if (b->field_8c == kind)
            return (u8) (value < b->field_88 ? 0x10 : 0x11);
        return (u8) (0x11);
    }
    if (b->field_64 <= kind && (b->field_64 != kind || b->field_60 <= value)) {
        if (kind < b->field_6c)
            return (u8) (0x0c);
        if (b->field_6c != kind)
            return (u8) (0x0d);
        if (value < b->field_68)
            return (u8) (0x0c);
        return (u8) (0x0d);
    }
    if (b->field_5c <= kind) {
        if (b->field_5c != kind)
            return (u8) (0x0b);
        if (b->field_58 <= value)
            return (u8) (0x0b);
    }
    if (kind < b->field_54)
        return (u8) (9);
    if (b->field_54 != kind)
        return (u8) (10);
    if (value < b->field_50)
        return (u8) (9);
    return (u8) (10);
}
