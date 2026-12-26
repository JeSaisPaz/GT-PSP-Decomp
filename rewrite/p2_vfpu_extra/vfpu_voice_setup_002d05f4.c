/* GT PSP EBOOT 0x002d05f4 - Initialize voice state and dispatch selected mode callback (VFPU) */
#include "p2_vfpu_extra.h"

static void gt_vfpu_extra_zero_floats(volatile float *dst, u32 count)
{
    u32 i;
    for (i = 0u; ((s32) i) < ((s32) count); ++i) {
        dst[i] = 0.0f;
    }
}

void vfpu_voice_setup_002d05f4(GtVfpuExtraVoiceState *state, void *context_a, void *context_b)
{
    u8 mode_byte = state->tail[4];
    u8 record_index = state->tail[5];
    GtVfpuExtraVoiceRecord *record = &state->records[record_index];
    u32 mode;
    float rate_f;
    float value_f;
    float x;
    float x2;
    float neg_half_x;
    float half_x;
    float half_x2;
    float root;
    float term;
    float y;
    float gain;
    float local[6];
    u32 callback_bits;
    GtVfpuExtraCallback callback GT_SLOT_INIT;

    mode = 2u;
    if (record->kind != 1u) {
        mode = 0u;
    }
    mode |= (u32)mode_byte;
    if (((s32) mode) >= 4) {
        mode = 0u;
    }

    gt_vfpu_extra_zero_floats(state->zero_00, 12u);
    state->field_30 = 0u;

    rate_f = gt_fpu_cvt_s_w(record->rate);
    value_f = record->value;
    x = gt_fpu_mul(rate_f, gt_fpu_from_bits(0x40c90fdbu));
    x = gt_fpu_mul(x, gt_fpu_from_bits(0x37be37c6u));
    x2 = gt_fpu_mul(x, x);
    neg_half_x = gt_fpu_mul(x, -0.5f);
    half_x = gt_fpu_mul(x, 0.5f);
    x2 = gt_fpu_add(x2, 4.0f);
    half_x2 = gt_fpu_mul(x, half_x);
    root = gt_fpu_sqrt(x2);
    term = gt_fpu_mul(neg_half_x, root);
    y = gt_fpu_add(half_x2, term);
    y = gt_fpu_add(y, 1.0f);
    state->field_34 = y;
    gain = gt_fpu_sub(1.0f, y);
    gain = gt_fpu_mul(gain, value_f);
    state->field_38 = gain;

    local[0] = 0.0f;
    local[1] = 0.0f;
    local[2] = 0.0f;
    local[3] = 0.0f;
    local[4] = 0.0f;
    local[5] = gt_fpu_from_bits(0x39156593u);
    FUN_002d3314(local);
    FUN_002d391c(value_f, gt_fpu_cvt_s_w(record->rate), 250.0f, local);

    gt_vfpu_extra_zero_floats(state->zero_40, 8u);
#if defined(__mips__)
    __asm__ volatile(
        "mtv $0, S012.s\n\t"
        "lv.s S010.s, 12(%1)\n\t"
        "lv.s S011.s, 16(%1)\n\t"
        "vmov.s S013.s, S012.s\n\t"
        "lv.s S000.s, 0(%1)\n\t"
        "lv.s S001.s, 4(%1)\n\t"
        "lv.s S002.s, 8(%1)\n\t"
        "vmov.s S003.s, S012.s\n\t"
        "vneg.q C010.q, C010.q\n\t"
        "sv.q C000.q, 112(%0)\n\t"
        "sv.q C010.q, 96(%0)\n\t"
        : : "r"(state), "r"(local) : "memory");
#else
    state->pos_70[0] = local[0];
    state->pos_70[1] = local[1];
    state->pos_70[2] = local[2];
    state->pos_70[3] = 0.0f;
    state->neg_60[0] = gt_fpu_neg(local[3]);
    state->neg_60[1] = gt_fpu_neg(local[4]);
    state->neg_60[2] = gt_fpu_neg(0.0f);
    state->neg_60[3] = gt_fpu_neg(0.0f);
#endif

    callback = GT_LOAD_FN(GtVfpuExtraCallback, gen_tbl_0048c7f8[mode]);
    callback_bits = 0u;
    __builtin_memcpy(&callback_bits, &callback, sizeof(callback_bits));
    gt_vfpu_extra_put_word_at(state, 0x80u, callback_bits);
    callback(state, context_a, context_b);
}
