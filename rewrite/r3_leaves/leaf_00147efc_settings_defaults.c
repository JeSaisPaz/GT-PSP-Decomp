/* GT PSP EBOOT 0x00147efc - write the 16-byte default settings record. */
#include "r3_leaves.h"

void leaf_00147efc_settings_defaults(R3GearConfig16 *self)
{
    self->mode_00 = 0x7Fu;
    self->flag_01 = 0u;
    self->auto_shift_02 = 1u;
    self->flag_03 = 0u;
    self->option_04 = 1u;
    self->option_05 = 2u;
    self->flag_06 = 0u;
    self->flag_07 = 0u;
    self->flag_08 = 0u;
    self->flag_09 = 0u;
    self->mask_0A = 0xFFu;
    self->flag_0B = 1u;
    self->flag_0C = 0u;
    self->flag_0D = 0u;
    self->flag_0E = 0u;
    self->flag_0F = 0u;
}
