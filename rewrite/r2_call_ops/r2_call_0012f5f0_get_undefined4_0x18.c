/* GT PSP EBOOT 0x0012f5f0 - call leaf operation */
#include "r2_call_ops.h"
u32 r2_call_0012f5f0_get_undefined4_0x18(R2CallObjM *self, u32 value)
{
  (void) value;
    u32 value_b;
    s32 value_c;
    u32 value_d;
    u32 value_e;
    value_d = self->u32_18;
    value_e = self->u32_1c;
    value_b = r2_ext_001323fc();
    value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
    value_b = 0;
    if (value_c != 0) {
        value_d = self->u32_20;
        value_e = self->u32_24;
        value_b = r2_ext_001323fc();
        value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
        value_b = 0;
        if (value_c != 0) {
            value_d = self->u32_28;
            value_e = self->u32_2c;
            value_b = r2_ext_001323fc();
            value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
            value_b = 0;
            if (value_c != 0) {
                value_d = self->u32_30;
                value_e = self->u32_34;
                value_b = r2_ext_001323fc();
                value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                value_b = 0;
                if (value_c != 0) {
                    value_d = self->u32_38;
                    value_e = self->u32_3c;
                    value_b = r2_ext_001323fc();
                    value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                    value_b = 0;
                    if (value_c != 0) {
                        value_d = self->u32_40;
                        value_e = self->u32_44;
                        value_b = r2_ext_001323fc();
                        value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                        value_b = 0;
                        if (value_c != 0) {
                            value_d = self->u32_48;
                            value_e = self->u32_4c;
                            value_b = r2_ext_001323fc();
                            value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                            value_b = 0;
                            if (value_c != 0) {
                                value_d = self->u32_50;
                                value_e = self->u32_54;
                                value_b = r2_ext_001323fc();
                                value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                value_b = 0;
                                if (value_c != 0) {
                                    value_d = self->u32_58;
                                    value_e = self->u32_5c;
                                    value_b = r2_ext_001323fc();
                                    value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                    value_b = 0;
                                    if (value_c != 0) {
                                        value_d = self->u32_60;
                                        value_e = self->u32_64;
                                        value_b = r2_ext_001323fc();
                                        value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                        value_b = 0;
                                        if (value_c != 0) {
                                            value_d = self->u32_68;
                                            value_e = self->u32_6c;
                                            value_b = r2_ext_001323fc();
                                            value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                            value_b = 0;
                                            if (value_c != 0) {
                                                value_d = self->u32_78;
                                                value_e = self->u32_7c;
                                                value_b = r2_ext_001323fc();
                                                value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                                value_b = 0;
                                                if (value_c != 0) {
                                                    value_d = self->u32_a8;
                                                    value_e = self->u32_ac;
                                                    value_b = r2_ext_001323fc();
                                                    value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                                    value_b = 0;
                                                    if (value_c != 0) {
                                                        value_d = self->u32_d8;
                                                        value_e = self->u32_dc;
                                                        value_b = r2_ext_001323fc();
                                                        value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                                        value_b = 0;
                                                        if (value_c != 0) {
                                                            value_d = self->u32_e0;
                                                            value_e = self->u32_e4;
                                                            value_b = r2_ext_001323fc();
                                                            value_c = r2_ext_001328dc(value_b, ((u64) (u32) (value_e) << 32) | (u32) (value_d));
                                                            value_b = 1;
                                                            if (value_c == 0) {
                                                                value_b = 0;
                                                            }
                                                        }
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return value_b;
}
