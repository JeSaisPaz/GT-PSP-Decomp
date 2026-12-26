/* GT PSP EBOOT 0x00147310 - per-car tyre, clutch and traction dynamics update. */
#include "r3_rows.h"

void leaf_00147310_update_car_dynamics(R3CarHolder *car)
{
    const float kZero = gt_fpu_from_bits(0u);
    const float kOne = gt_fpu_from_bits(0x3F800000u);
    const float kNegOne = gt_fpu_from_bits(0xBF800000u);
    const float kQuarter = gt_fpu_from_bits(0x3E800000u);
    const float kTenKmh = gt_fpu_from_bits(0x4031C71Du);
    const float kNegTenKmh = gt_fpu_from_bits(0xC031C71Du);
    const float kSlow = gt_fpu_from_bits(0x3F555556u);
    const float kNegSlow = gt_fpu_from_bits(0xBF555556u);
    const float kStill = gt_fpu_from_bits(0x3E8E38E4u);
    const float kNegStill = gt_fpu_from_bits(0xBE8E38E4u);
    float slip[4];
    float direction[4];
    float sign;
    float average;
    float grip_load;
    float speed;
    float curve;
    float rear_share;
    float boost_front;
    float boost_rear;
    float limit;
    float total;
    float driven;
    float share;
    float push;
    float launch;
    float support;
    float crawl;
    float side_boost;
    float curve_value;
    float factor;
    float scale;
    float load;
    float lateral;
    float longitudinal;
    float cx;
    float cz;
    float along;
    float across;
    float drive_force;
    float forward;
    float backward;
    float side;
    float sum;
    float rate;
    float grip;
    float boost;
    s32 loaded;
    s32 count;
    s32 i;
    u8 balanced[4];
    u8 mode;
    u8 clutch;
    u8 transmission;
    u8 airborne;
    int cut;
    int grass;
    int boosted;
    R3CarSpec *spec;
    R3CarSpec *spec_cached;
    R3CarSpec *spec_now;
    R3GearProfile *profile;
    R3CarPhysics *old_constants;
    R3CarPhysics *constants;
    R3CourseGroupView *group;
    R3WheelState *wheel;
    R3WheelState *wheel_second;
    R3WheelVectorData *contact;
    R3WheelConfig *config;
    R3TyreSlot *tyre;
    R3TyreSlotBytes *tyre_bytes;
    const R3CurveHeader *curve_header;
    const R3CurveRecord *curve_record;

    sign = kZero;
    average = kZero;
    loaded = 0;
    for (i = 0; i < 4; ++i) {
        slip[i] = kZero;
        direction[i] = kZero;
    }
    spec_cached = GT_LOAD_P(R3CarSpec, car->spec);
    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        contact = r3_fn_001514a8(car, (u32)i);
        if (wheel->value_70 != kZero) {
            tyre = r3_fn_0013e68c(spec_cached, i, (s32)wheel->kind_E9);
            tyre_bytes = (R3TyreSlotBytes *)(void *)tyre;
            if (tyre_bytes->byte_251 == 0u) {
                speed = r3_fn_00145b9c(wheel->value_24, &sign);
                if (wheel->value_30 < kZero)
                    sign = gt_fpu_neg(sign);
            } else {
                float term_a = gt_fpu_mul(contact->value_0C, wheel->value_30);
                float term_b = gt_fpu_mul(contact->value_10, wheel->value_2C);
                float total_speed = gt_fpu_add(term_b, term_a);
                speed = gt_fpu_mul(total_speed, spec_cached->value_134C);
                sign = kOne;
                if (speed < kZero) {
                    speed = gt_fpu_neg(speed);
                    sign = kNegOne;
                }
            }
            slip[i] = speed;
            direction[i] = sign;
            if (i < 2) {
                average = gt_fpu_add(average, speed);
                ++loaded;
            }
        }
    }
    if (loaded >= 2)
        average = gt_fpu_div(average, gt_fpu_cvt_s_w(loaded));
    constants = GT_LOAD_P(R3CarPhysics, car->car);
    constants->value_6B0 = average;

    spec_cached = GT_LOAD_P(R3CarSpec, car->spec);
    old_constants = GT_LOAD_P(R3CarPhysics, car->car);
    old_constants->value_5E8 = kZero;
    old_constants->value_5E4 = kZero;
    if (r3_fn_0013ab40(&spec_cached->gear_profile) != 0u) {
        old_constants->coasting_5F9 = (old_constants->value_5EC == kZero) ? 0u : 1u;
    } else {
        constants = GT_LOAD_P(R3CarPhysics, car->car);
        profile = &GT_LOAD_P(R3CarSpec, car->spec)->gear_profile;
        clutch = constants->coasting_5F9;
        if (clutch == 0u) {
            if (constants->value_5EC != kZero) {
                speed = constants->value_6C4;
                if (!(speed <= kTenKmh) && constants->gear_5F8 != 0u) {
                    cut = 1;
                } else if (kNegTenKmh <= speed) {
                    cut = 0;
                } else {
                    cut = (constants->gear_5F8 == 0u);
                }
                if (cut) {
                    if (leaf_00157bc4_is_byte11_one_or_two(profile) == 0u) {
                        if (kQuarter < constants->throttle_534) {
                            constants->coasting_5F9 = 2u;
                            clutch = 2u;
                        }
                    } else if (r3_fn_00157ba4(profile) != 0u) {
                        constants->coasting_5F9 = 2u;
                        clutch = 2u;
                    } else if (leaf_00157bb4_is_byte11_two(profile) == 0u) {
                        clutch = constants->coasting_5F9;
                    } else {
                        clutch = constants->gear_5F8 < 2u ? 2u : 1u;
                        constants->coasting_5F9 = clutch;
                    }
                } else if ((s32)profile->half_34 < (s32)constants->half_58E) {
                    constants->coasting_5F9 = 2u;
                    clutch = 2u;
                } else {
                    constants->value_5EC = kZero;
                }
            }
        } else if (clutch == 1u) {
            if (constants->value_5EC == kZero) {
                constants->coasting_5F9 = 0u;
                clutch = 0u;
            } else if (leaf_00157bc4_is_byte11_one_or_two(profile) == 0u) {
                clutch = constants->coasting_5F9;
            } else {
                launch = batch_001460dc_gear_scale(car);
                constants->value_5E8 = launch;
                clutch = constants->coasting_5F9;
            }
        }
        if ((((u32)clutch - 2u) & 0xFFu) < 2u) {
            cut = 1;
            if (constants->byte_0E == 0u) {
                transmission = constants->byte_04;
                if (transmission == 3u || transmission == 6u)
                    cut = 0;
            }
            constants->value_5E4 = constants->value_590;
            launch = batch_001460dc_gear_scale(car);
            constants->value_5E8 = launch;
            if (cut && constants->coasting_5F9 == 3u) {
                if (launch < constants->value_5E4)
                    constants->throttle_534 = kZero;
                else
                    constants->throttle_534 = kOne;
            }
        }
    }
    spec_now = GT_LOAD_P(R3CarSpec, car->spec);
    if (spec_now->gear_profile.mode_11 == 4u)
        old_constants->coasting_5F9 = 1u;

    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        wheel_second = r3_fn_00151300(car, (u32)i);
        wheel->value_90 = gt_fpu_mul(
            wheel_second->value_84,
            spec_cached->values_13A0[i >> 1]);
    }
    rear_share = gt_fpu_mul(old_constants->value_53C, spec_cached->values_13A0[2]);
    for (i = 0; i < 4; ++i) {
        if (i >= 2) {
            wheel = r3_fn_00151300(car, (u32)i);
            wheel->value_90 = gt_fpu_add(rear_share, wheel->value_90);
        }
    }
    for (i = 0; i < 4; ++i) {
        u32 wheel_flags;
        wheel = r3_fn_00151300(car, (u32)i);
        wheel_flags = (wheel->value_90 == kZero) ? 0u : 2u;
        if (wheel->value_54 == kZero)
            wheel_flags |= 1u;
        wheel->byte_53 = (u8)wheel_flags;
    }

    group = (R3CourseGroupView *)(void *)GT_LOAD_P(struct R3RaceGroup, car->group_00);
    constants = GT_LOAD_P(R3CarPhysics, car->car);
    constants->value_6A4 = kZero;
    constants->value_6B4 = kZero;
    constants->value_6A0 = kZero;
    grip_load = kZero;
    grass = 0;
    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        grip_load = gt_fpu_add(
            grip_load,
            gt_fpu_mul(wheel->value_54, group->values_134[62u + wheel->kind_E9]));
        config = r3_fn_00138780(car, (u32)i);
        if ((config->flags_2F & 0x40u) != 0u)
            grass = 1;
    }
    speed = constants->value_6C4;
    curve_header = (const R3CurveHeader *)(const void *)&group->course_0E4[0];
    if (kZero < speed) {
        curve = leaf_001427ac_curve_interp(curve_header, speed);
        constants->value_6A0 = gt_fpu_mul(grip_load, gt_fpu_neg(curve));
    } else {
        curve = leaf_001427ac_curve_interp(curve_header, gt_fpu_neg(speed));
        constants->value_6A0 = gt_fpu_mul(grip_load, curve);
    }
    if (grass)
        constants->value_6A0 = gt_fpu_mul(constants->value_6A0, group->grass_130);

    constants = GT_LOAD_P(R3CarPhysics, car->car);
    group = (R3CourseGroupView *)(void *)GT_LOAD_P(struct R3RaceGroup, car->group_00);
    spec = GT_LOAD_P(R3CarSpec, car->spec);
    if (constants->mode_03 == 2 || constants->byte_0E != 0u) {
        boost_rear = group->values_134[8];
        boost_front = group->values_134[7];
    } else {
        mode = (u8)constants->mode_08;
        boost_rear = group->values_134[4 + (s32)(s8)mode];
        boost_front = group->values_134[2 + (s32)(s8)mode];
    }
    boosted = (kZero < boost_front) || (kZero < boost_rear);
    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        contact = r3_fn_001514a8(car, (u32)i);
        tyre = r3_fn_0013e68c(spec, i, (s32)wheel->kind_E9);
        load = wheel->value_40;
        if (kZero < load) {
            curve_record = (const R3CurveRecord *)(const void *)((const u8 *)tyre + 0xbc);
            curve_value = r3_fn_001428c0(contact->value_1C, curve_record);
            scale = gt_fpu_div(gt_fpu_mul(curve_value, wheel->value_58), load);
            lateral = gt_fpu_mul(scale, wheel->value_48);
            longitudinal = gt_fpu_mul(scale, wheel->value_44);
            wheel->value_48 = lateral;
            wheel->value_44 = longitudinal;
            if (boosted) {
                mode = contact->byte_20;
                if (mode == 0u || mode == 1u) {
                    boost = (mode == 1u) ? boost_rear : boost_front;
                    if (kZero < boost) {
                        factor = gt_fpu_add(boost, kOne);
                        cx = contact->value_10;
                        cz = contact->value_0C;
                        along = gt_fpu_mul(
                            gt_fpu_add(gt_fpu_mul(cx, longitudinal), gt_fpu_mul(lateral, cz)),
                            factor);
                        across = gt_fpu_sub(gt_fpu_mul(lateral, cx), gt_fpu_mul(cz, longitudinal));
                        wheel->value_44 = gt_fpu_sub(gt_fpu_mul(cx, along), gt_fpu_mul(across, cz));
                        wheel->value_48 = gt_fpu_add(gt_fpu_mul(cx, across), gt_fpu_mul(cz, along));
                    }
                }
            }
        }
        curve_record = (const R3CurveRecord *)(const void *)((const u8 *)tyre + 0xf8);
        wheel->value_64 = r3_fn_001428c0(wheel->value_3C, curve_record);
        curve_record = (const R3CurveRecord *)(const void *)((const u8 *)tyre + 0x1ac);
        wheel->value_68 = r3_fn_001428c0(contact->value_1C, curve_record);
    }

    constants = GT_LOAD_P(R3CarPhysics, car->car);
    group = (R3CourseGroupView *)(void *)GT_LOAD_P(struct R3RaceGroup, car->group_00);
    if (constants->mode_03 == 2 || constants->byte_0E != 0u) {
        side_boost = group->values_134[6];
    } else {
        mode = (u8)constants->mode_08;
        side_boost = group->values_134[(s32)(s8)mode];
    }
    if (kZero < side_boost) {
        factor = gt_fpu_add(side_boost, kOne);
        for (i = 0; i < 4; ++i) {
            wheel = r3_fn_00151300(car, (u32)i);
            contact = r3_fn_001514a8(car, (u32)i);
            if (contact->byte_20 != 1u)
                wheel->value_68 = gt_fpu_mul(factor, wheel->value_68);
        }
    }
    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        drive_force = gt_fpu_mul(wheel->value_64, wheel->value_58);
        if (wheel->byte_52 < 0)
            drive_force = gt_fpu_neg(drive_force);
        if (wheel->byte_51 > 0) {
            forward = drive_force;
            backward = kZero;
        } else {
            forward = kZero;
            backward = drive_force;
        }
        wheel->value_88 = forward;
        wheel->value_8C = backward;
        wheel->value_94 = forward;
        wheel->value_98 = backward;
    }

    spec = GT_LOAD_P(R3CarSpec, car->spec);
    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        tyre = r3_fn_0013e68c(spec, i, (s32)wheel->kind_E9);
        if (wheel->value_70 == kZero) {
            wheel->value_78 = kZero;
            wheel->value_74 = kZero;
        } else {
            curve_header = (const R3CurveHeader *)(const void *)((const u8 *)tyre + 0x6c);
            curve = leaf_001427ac_curve_interp(curve_header, slip[i]);
            wheel->value_78 = kZero;
            wheel->value_6C = curve;
            wheel->value_7C = gt_fpu_mul(
                gt_fpu_mul(wheel->value_70, kZero), wheel->value_58);
            wheel->value_74 = gt_fpu_mul(
                gt_fpu_mul(gt_fpu_mul(direction[i], curve), wheel->value_70),
                wheel->value_58);
        }
    }
    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        grip = wheel->value_58;
        if (kZero < grip) {
            limit = gt_fpu_mul(grip, wheel->value_68);
            sum = gt_fpu_add(wheel->value_88, wheel->value_8C);
            side = wheel->value_74;
            total = r3_fn_00345d7c(gt_fpu_add(gt_fpu_mul(sum, sum), gt_fpu_mul(side, side)));
            if (limit < total) {
                scale = gt_fpu_div(limit, total);
                wheel->value_74 = gt_fpu_mul(scale, wheel->value_74);
                wheel->value_88 = gt_fpu_mul(scale, wheel->value_88);
                wheel->value_8C = gt_fpu_mul(scale, wheel->value_8C);
                wheel->value_98 = gt_fpu_mul(scale, wheel->value_98);
                wheel->value_94 = gt_fpu_mul(scale, wheel->value_94);
            }
        }
    }

    crawl = GT_LOAD_P(R3CarPhysics, car->car)->value_6C4;
    if (!(crawl <= kNegSlow) && !(kSlow <= crawl)) {
        total = kZero;
        driven = kZero;
        count = 0;
        for (i = 0; i < 4; ++i) {
            wheel = r3_fn_00151300(car, (u32)i);
            grip = wheel->value_58;
            balanced[i] = 0u;
            rate = wheel->value_34;
            total = gt_fpu_add(total, grip);
            if (kStill < rate || rate < kNegStill ||
                wheel->value_90 == kZero || grip == kZero)
                continue;
            driven = gt_fpu_add(driven, grip);
            ++count;
            balanced[i] = 1u;
        }
        if (count != 0) {
            share = gt_fpu_div(total, driven);
            for (i = 0; i < 4; ++i) {
                if (!balanced[i])
                    continue;
                wheel = r3_fn_00151300(car, (u32)i);
                push = gt_fpu_mul(gt_fpu_mul(share, wheel->value_A0), wheel->value_58);
                wheel->value_8C = gt_fpu_sub(wheel->value_8C, push);
                wheel->value_98 = gt_fpu_sub(wheel->value_98, push);
            }
        }
    }

    r3_fn_00146c4c(car);
    r3_fn_00157fc4(car);
    r3_fn_00158140(car);
    r3_fn_00158394(car);
    r3_fn_001597cc(car);

    spec_now = GT_LOAD_P(R3CarSpec, car->spec);
    if (r3_fn_0013ab40(&spec_now->gear_profile) != 0u) {
        batch_0013c120_turns_from_590(car);
        r3_fn_0014601c(car);
    } else {
        spec_now = GT_LOAD_P(R3CarSpec, car->spec);
        if (r3_fn_00157ba4(&spec_now->gear_profile) != 0u) {
            r3_fn_00146600(car);
            r3_fn_0014601c(car);
        } else {
            spec_now = GT_LOAD_P(R3CarSpec, car->spec);
            if (leaf_00157bb4_is_byte11_two(&spec_now->gear_profile) != 0u) {
                r3_fn_00146600(car);
                r3_fn_00145f44(car);
            } else {
                spec_now = GT_LOAD_P(R3CarSpec, car->spec);
                if (spec_now->kind_52 == 2u) {
                    r3_fn_00146600(car);
                    r3_fn_0014601c(car);
                } else {
                    r3_fn_00146600(car);
                    r3_fn_00145f44(car);
                }
            }
        }
    }
    r3_fn_00145de0(car, 0u);
    support = kZero;
    for (i = 0; i < 4; ++i) {
        wheel = r3_fn_00151300(car, (u32)i);
        support = gt_fpu_add(support, wheel->value_54);
    }
    airborne = (support == kZero) ? 1u : 0u;
    r3_fn_00146e54(car, (u32)airborne);
    r3_fn_00146a7c(car, (u32)airborne);
}
