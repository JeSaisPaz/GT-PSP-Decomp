/* GT PSP EBOOT 0x002eb1d0 - a voice's left/right levels: pitch-dependent gains (0x2ece9c) times
 * the bank/curve gain pair, averaged to mono when 0x2d5860 says so, then scaled by the two volumes
 * into the voice's level records (mode 1: four s16 levels and the 0x6c-byte voice record's four
 * levels with their dirty bits; mode 2: two s16 levels and 0x2e9b60). */
#include "gen_bulk2_2c_e.h"

void gen_snd_voice_levels_002eb1d0(GenSndVoice *voice, GenSndParams *params)
{
    u32 pitch = (params->pitch_c >> 1) & 0xfff;
    s32 gain_a = FUN_002ece9c(pitch + 0x600);
    s32 left = (params->level_4 * gain_a) >> 12;
    s32 gain_b = FUN_002ece9c(pitch + 0x200);
    const GenSndGain *gain;
    s32 right;
    GenSndVoiceRec *rec;

    gain = &gen_snd_gain_004dc9d0[params->bank_24 * 2 + params->curve_1c];
    right = (((params->level_8 * gain_b) >> 12) * gain->right) >> 12;
    left = (left * gain->left) >> 12;
    if (FUN_002d5860() == 0)
    {
        right = (left + right) >> 1;
        left = right;
    }
    if (voice->mode_18 == 1)
    {
        gen_snd_levels_0053dc74[voice->channel_1c].left_14 = (s16) ((left * params->volume_14) >> 12);
        gen_snd_levels_0053dc74[voice->channel_1c].right_14 = (s16) ((right * params->volume_14) >> 12);
        gen_snd_levels_0053dc74[voice->channel_1c].left_18 = (s16) ((left * params->volume_18) >> 12);
        gen_snd_levels_0053dc74[voice->channel_1c].right_18 = (s16) ((right * params->volume_18) >> 12);
        rec = &GT_LOAD_P(GenSndVoiceRec, gen_snd_voices_0053df80)[voice->channel_1c];
        rec->dirty_4 |= 0x40;
        rec->level_1c = (left * params->volume_14) >> 12;
        rec = &GT_LOAD_P(GenSndVoiceRec, gen_snd_voices_0053df80)[voice->channel_1c];
        rec->dirty_4 |= 0x80;
        rec->level_20 = (right * params->volume_14) >> 12;
        rec = &GT_LOAD_P(GenSndVoiceRec, gen_snd_voices_0053df80)[voice->channel_1c];
        rec->dirty_4 |= 0x100;
        rec->level_24 = (left * params->volume_18) >> 12;
        rec = &GT_LOAD_P(GenSndVoiceRec, gen_snd_voices_0053df80)[voice->channel_1c];
        rec->level_28 = (right * params->volume_18) >> 12;
        rec->dirty_4 |= 0x200;
    }
    else if (voice->mode_18 == 2)
    {
        gen_snd_levels_0053dd74[voice->channel_1c].left_14 = (s16) ((left * params->volume_14) >> 12);
        gen_snd_levels_0053dd74[voice->channel_1c].right_14 = (s16) ((right * params->volume_14) >> 12);
        fn_str_setvolume_002e9b60((u32) voice->channel_1c, (left * params->volume_14) >> 12,
                                  (right * params->volume_14) >> 12);
    }
}
