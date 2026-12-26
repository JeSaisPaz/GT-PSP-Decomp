/* GT PSP EBOOT 0x00149D9C - per-frame race update across the car array. */
#include "r3_rows.h"

void leaf_00149d9c_update_race(R3LeafArray4 *world)
{
    const float kOne = gt_fpu_from_bits(0x3F800000u);
    const float kEpsilon = gt_fpu_from_bits(0x38D1B718u);
    const float kFullTurn = gt_fpu_from_bits(0x41490FDBu);
    const float kNegFullTurn = gt_fpu_from_bits(0xC1490FDBu);
    R3DriverInput input;
    R3ControlFrame control;
    s32 count;
    s32 index;
    s32 k;
    u32 mode;
    u32 gear_word;
    R3RaceCarRecord *record;
    R3CarHolder *car;
    R3CarPhysics *constants;
    R3CarPhysics *fresh;
    R3WheelVectorArray *drive;
    R3WorldController *controller;
    const R3WorldControllerVtable *vt;
    R3WorldRecorder *recorder;
    R3RecorderFrame *frame;
    R3WorldStateFn state_fn;
    u8 *state;
    float dt;
    float limit;

    count = world->count;
    if (0 < count) {
        index = 0;
        do {
            record = r3_fn_00148f40(world, (u32)index);
            if (record->word_08 != 0u) {
                car = r3_fn_00148ff8(world, (u32)index);
                constants = GT_LOAD_P(R3CarPhysics, car->car);
                leaf_00144184_clear_active_flag(car);
                constants->byte_0D = 0u;
                controller = GT_LOAD_P(R3WorldController, world->controller_10);
                if (controller != 0) {
                    vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                    if (GT_LOAD_FN(R3WorldFlagFn, vt->flag_1C)(controller, (u32)index) != 0u)
                        constants->byte_0D = 1u;
                }
                r3_fn_00154ad8(car, constants->value_6C4);
                leaf_00144ae4_record_clear_flags(&input);
                control.value_00 = 0.0f;
                control.value_04 = 0.0f;
                control.value_08 = 0.0f;
                control.value_0C = 0.0f;
                control.state_10 = 0u;
                control.grip_14 = kOne;
                control.field_18 = 0u;
                drive = GT_LOAD_P(R3WheelVectorArray, car->wheel_vectors);
                drive->value_08 = kOne;
                constants->byte_0E = 0u;
                controller = GT_LOAD_P(R3WorldController, world->controller_10);
                if (controller == 0) {
                    r3_fn_0014eb68(car, &input);
                } else {
                    vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                    mode = GT_LOAD_FN(R3WorldModeFn, vt->mode_08)(controller, (u32)index);
                    if (mode == 0u) {
                        if (constants->mode_03 != 4) {
                            controller = GT_LOAD_P(R3WorldController, world->controller_10);
                            vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                            GT_LOAD_FN(R3WorldFillInputFn, vt->fill_input_0C)(controller, (u32)index, &input);
                            leaf_00144b78_pedals_clamp(&input);
                            controller = GT_LOAD_P(R3WorldController, world->controller_10);
                            vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                            GT_LOAD_FN(R3WorldFillControlFn, vt->fill_control_10)(controller, (u32)index, &control);
                            controller = GT_LOAD_P(R3WorldController, world->controller_10);
                            vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                            GT_LOAD_FN(R3WorldGearFn, vt->gear_24)(controller, (u32)index, constants->gear_764);
                            controller = GT_LOAD_P(R3WorldController, world->controller_10);
                            vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                            gear_word = 0u;
                            limit = GT_LOAD_FN(R3WorldLimitFn, vt->limit_28)(controller, (u32)index, &gear_word);
                            if (limit < constants->value_6C4)
                                constants->byte_732 = (u8)r3_fn_00159d80(limit, car, 1);
                            else
                                constants->byte_732 = 0xFFu;
                            constants->byte_733 = (u8)gear_word;
                            r3_fn_0014eb68(car, &input);
                        } else {
                            batch_0014e5a0_reset_500_fields(car);
                        }
                    } else if (mode == 1u) {
                        controller = GT_LOAD_P(R3WorldController, world->controller_10);
                        vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                        GT_LOAD_FN(R3WorldFillControlFn, vt->fill_control_10)(controller, (u32)index, &control);
                        if (constants->mode_03 == 0) {
                            constants->byte_0E = 1u;
                        } else {
                            drive->value_08 = control.grip_14;
                            if (control.grip_14 == 0.0f)
                                drive->value_08 = kOne;
                        }
                        controller = GT_LOAD_P(R3WorldController, world->controller_10);
                        vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                        GT_LOAD_FN(R3WorldGearFn, vt->gear_24)(controller, (u32)index, constants->gear_764);
                        controller = GT_LOAD_P(R3WorldController, world->controller_10);
                        vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                        gear_word = 0u;
                        limit = GT_LOAD_FN(R3WorldLimitFn, vt->limit_28)(controller, (u32)index, &gear_word);
                        if (limit < constants->value_6C4)
                            constants->byte_732 = (u8)r3_fn_00159d80(limit, car, 1);
                        else
                            constants->byte_732 = 0xFFu;
                        constants->byte_733 = (u8)gear_word;
                        r3_fn_0014ea5c(car, &control);
                    } else if (mode == 2u) {
                        batch_0014e5a0_reset_500_fields(car);
                    }
                }
                fresh = GT_LOAD_P(R3CarPhysics, car->car);
                if (fresh->mode_03 != 4) {
                    r3_fn_0014a9c0(car);
                    r3_fn_00142ec0(car);
                    r3_fn_0014615c(car);
                    leaf_0014a738_update_wheel_vectors(car);
                    r3_fn_0014b6c8(car);
                    r3_fn_00147310(car);
                }
                r3_fn_00150ff8(car);
                leaf_00136e44_state_clear_740(car);
                count = world->count;
            }
            index++;
        } while (index < count);
    }

    count = world->count;
    if (world->field_20 != 0u) {
        r3_fn_001550a4(world);
        count = world->count;
        if (world->field_20 != 0u) {
            r3_fn_00154f20(world);
            count = world->count;
        }
    }
    if (0 < count) {
        index = 0;
        do {
            record = r3_fn_00148f40(world, (u32)index);
            if (record->word_08 != 0u) {
                leaf_001556d4_subrecord_byte78_decrement(world, (u32)index);
                count = world->count;
            }
            index++;
        } while (index < count);
    }

    recorder = GT_LOAD_P(R3WorldRecorder, world->recorder_18);
    if (recorder == 0) {
        if (0 < count) {
            index = 0;
            do {
                record = r3_fn_00148f40(world, (u32)index);
                if (record->word_08 != 0u) {
                    car = r3_fn_00148ff8(world, (u32)index);
                    constants = GT_LOAD_P(R3CarPhysics, car->car);
                    dt = r3_fn_0015149c(car);
                    for (k = 0; k < 3; ++k)
                        constants->values_10[k] = gt_fpu_add(
                            constants->values_10[k],
                            gt_fpu_mul(dt, constants->values_6CC[k]));
                    constants->value_704 = gt_fpu_add(
                        constants->value_704,
                        gt_fpu_mul(dt, constants->value_6F8));
                    count = world->count;
                }
                index++;
            } while (index < count);
        }
    } else {
        if (0 < count) {
            index = 0;
            do {
                record = r3_fn_00148f40(world, (u32)index);
                if (record->word_08 != 0u) {
                    car = r3_fn_00148ff8(world, (u32)index);
                    constants = GT_LOAD_P(R3CarPhysics, car->car);
                    frame = GT_LOAD_FN(R3WorldRecordFn, GT_LOAD_P(const R3WorldRecorderVtable, recorder->vtbl_00)->get_18)(
                        recorder, (u32)index);
                    for (k = 0; k < 3; ++k) {
                        frame->values_00[k] = constants->values_10[k];
                        frame->values_0C[k] = constants->values_6CC[k];
                    }
                    frame->value_20 = constants->value_704;
                    frame->value_1C = constants->value_700;
                    frame->value_18 = constants->value_6FC;
                    frame->value_2C = constants->value_6F8;
                    frame->value_28 = constants->value_6F4;
                    frame->value_24 = constants->value_6F0;
                    frame->word_30 = constants->field_690;
                    frame->word_34 = constants->field_694;
                    frame->value_38 = r3_fn_0015149c(car);
                    count = world->count;
                    recorder = GT_LOAD_P(R3WorldRecorder, world->recorder_18);
                }
                index++;
            } while (index < count);
        }
        GT_LOAD_FN(R3WorldRecordFlushFn, GT_LOAD_P(const R3WorldRecorderVtable, recorder->vtbl_00)->flush_1C)(recorder);
        count = world->count;
        if (0 < count) {
            index = 0;
            do {
                record = r3_fn_00148f40(world, (u32)index);
                if (record->word_08 != 0u) {
                    car = r3_fn_00148ff8(world, (u32)index);
                    constants = GT_LOAD_P(R3CarPhysics, car->car);
                    recorder = GT_LOAD_P(R3WorldRecorder, world->recorder_18);
                    frame = GT_LOAD_FN(R3WorldRecordFn, GT_LOAD_P(const R3WorldRecorderVtable, recorder->vtbl_00)->get_18)(
                        recorder, (u32)index);
                    for (k = 0; k < 3; ++k) {
                        constants->values_10[k] = frame->values_00[k];
                        constants->values_6CC[k] = frame->values_0C[k];
                    }
                    constants->value_704 = frame->value_20;
                    constants->value_6F8 = frame->value_2C;
                    if (r3_fn_00148cb8() != 0u && r3_fn_001517ac(car) != 0u &&
                        constants->value_18 < constants->value_48) {
                        constants->value_6D4 = gt_fpu_from_bits(0u);
                        constants->value_18 = gt_fpu_add(constants->value_48, kEpsilon);
                    }
                    if (kFullTurn < constants->value_6F8)
                        constants->value_6F8 = kFullTurn;
                    else if (constants->value_6F8 < kNegFullTurn)
                        constants->value_6F8 = kNegFullTurn;
                    if (kFullTurn < constants->value_6F4)
                        constants->value_6F4 = kFullTurn;
                    else if (constants->value_6F4 < kNegFullTurn)
                        constants->value_6F4 = kNegFullTurn;
                    if (kFullTurn < constants->value_6F0)
                        constants->value_6F0 = kFullTurn;
                    else if (constants->value_6F0 < kNegFullTurn)
                        constants->value_6F0 = kNegFullTurn;
                    count = world->count;
                }
                index++;
            } while (index < count);
        }
    }

    if (0 < count) {
        index = 0;
        do {
            record = r3_fn_00148f40(world, (u32)index);
            if (record->word_08 != 0u) {
                car = r3_fn_00148ff8(world, (u32)index);
                if (GT_LOAD_P(R3CarSpec, car->spec)->kind_52 == 8u)
                    r3_fn_00150b78(car);
                r3_fn_00153c3c(car);
                r3_fn_00152930(car);
                count = world->count;
            }
            index++;
        } while (index < count);
        if (0 < count) {
            index = 0;
            do {
                record = r3_fn_00148f40(world, (u32)index);
                if (record->word_08 != 0u) {
                    car = r3_fn_00148ff8(world, (u32)index);
                    r3_fn_00152ef4(car);
                    count = world->count;
                }
                index++;
            } while (index < count);
            if (0 < count) {
                index = 0;
                do {
                    record = r3_fn_00148f40(world, (u32)index);
                    if (record->word_08 != 0u) {
                        car = r3_fn_00148ff8(world, (u32)index);
                        r3_fn_00139188(car);
                        leaf_00152dc8_update_all(car);
                        leaf_0015b3bc_advance_history(car);
                        count = world->count;
                    }
                    index++;
                } while (index < count);
            }
        }
    }

    r3_fn_0015b7c0(world);
    count = world->count;
    if (0 < count) {
        index = 0;
        do {
            record = r3_fn_00148f40(world, (u32)index);
            if (record->word_08 != 0u) {
                car = r3_fn_00148ff8(world, (u32)index);
                r3_fn_0015ac4c(car);
                r3_fn_0015cd4c(car);
                controller = GT_LOAD_P(R3WorldController, world->controller_10);
                if (controller != 0) {
                    vt = GT_LOAD_P(const R3WorldControllerVtable, controller->vtbl_00);
                    state_fn = GT_LOAD_FN(R3WorldStateFn, vt->state_30);
                    state = leaf_00145af4_entry_plus_2000((const R3CallArgs *)car);
                    state_fn(controller, (u32)index, state);
                }
                leaf_00153154_update_shift_light_flag(car);
                count = world->count;
            }
            index++;
        } while (index < count);
    }
}
