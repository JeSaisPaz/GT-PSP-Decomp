/* GT PSP EBOOT 0x001a90e0 - track entry interpolation and weight update */
#include "c2r3_rest.h"

extern float r8u_call_00163530(void * p0);
extern u32 r8u_call_00161bd4(void * p0);
extern void r8u_call_001bfda8(float p0, float p1, void * p2);
extern void r8u_call_0034abe0(void * p0, void * p1);
extern void r8u_call_001a8ee8(void * p0, void * p1);
extern void r8u_call_001a4d0c(void * p0, void * p1);
extern u32 r8u_call_001670a8(void * p0);

typedef void (*R8uFn001a90e0Slot124)(void *);
static __inline__ __attribute__((unused)) void r8u_vcfn_001a90e0_slot124(void *fnptr, void * p0)
{
    R8uFn001a90e0Slot124 fn = fnptr;
    fn(p0);
}

void r8u_fn_001a90e0(R8uV001a90e0_Self * self, R8uV001a90e0_Car * car)
{
    R8uV001a90e0_Entry * entry;
    R8uV001a90e0_Entry * prev;
    u32 count;
    u32 kind;
    u32 shape;
    float a0;
    float a1;
    float a2;
    float a3;
    float p0;
    float p1;
    float p2;
    float p3;
    float v0;
    float v1;
    float v2;
    float v3;
    float weight;

    count = self->f_b4 + 1u;
    entry = GT_LOAD_P(R8uV001a90e0_Entry, self->f_b0) + count;
    self->f_b4 = count;
    prev = entry - 1;
    weight = prev->f_34 * r8u_call_00163530(car);
    entry->f_34 = weight;
    if (!(0.0f < weight)) {
        return;
    }
    kind = r8u_call_00161bd4(car);
    if (kind == 2u) {
        a0 = car->f_70;
        a1 = car->f_74;
        a2 = car->f_78;
        a3 = car->f_7c;
        p0 = prev->f_0;
        p1 = prev->f_4;
        entry->f_0 = a0 + p0;
        entry->f_4 = a1 + p1;
        entry->f_8 = a2;
        entry->f_c = a3;
        entry->f_10 = prev->f_10;
        entry->f_14 = prev->f_14;
        entry->f_18 = prev->f_18;
        entry->f_1c = prev->f_1c;
        entry->f_20 = prev->f_20;
        entry->f_24 = prev->f_24;
        entry->f_28 = prev->f_28;
        entry->f_2c = prev->f_2c;
        entry->f_30 = prev->f_30;
        r8u_call_001bfda8(a0, a1, &entry->f_10);
    } else if (kind == 3u) {
        a0 = car->f_70;
        a1 = car->f_74;
        a2 = car->f_78;
        a3 = car->f_7c;
        entry->f_0 = a0;
        entry->f_4 = a1;
        entry->f_8 = a2;
        entry->f_c = a3;
        entry->f_10 = 1.0f;
        entry->f_14 = 0.0f;
        entry->f_18 = 0.0f;
        entry->f_1c = 0.0f;
        entry->f_20 = 1.0f;
        entry->f_24 = 0.0f;
        entry->f_28 = 0.0f;
        entry->f_2c = 0.0f;
        entry->f_30 = 1.0f;
        r8u_call_001bfda8(a0, a1, &entry->f_10);
    } else if (kind == 1u) {
        a0 = car->f_70;
        a1 = car->f_74;
        a2 = car->f_78;
        a3 = car->f_7c;
        p0 = prev->f_0;
        p1 = prev->f_4;
        p2 = prev->f_8;
        p3 = prev->f_c;
        v0 = a0 * p2;
        v1 = a1 * p3;
        v2 = a2 * p2;
        v3 = a3 * p3;
        entry->f_0 = v0 + p0;
        entry->f_4 = v1 + p1;
        entry->f_8 = v2;
        entry->f_c = v3;
        entry->f_10 = prev->f_10;
        entry->f_14 = prev->f_14;
        entry->f_18 = prev->f_18;
        entry->f_1c = prev->f_1c;
        entry->f_20 = prev->f_20;
        entry->f_24 = prev->f_24;
        entry->f_28 = prev->f_28;
        entry->f_2c = prev->f_2c;
        entry->f_30 = prev->f_30;
        r8u_call_001bfda8(v0, v1, &entry->f_10);
    }
    shape = r8u_call_001670a8(car);
    if (shape != 0u) {
        r8u_call_0034abe0(&entry->f_10, (void *)((u8 *)r8u_word_ptr(shape + 0x14u)));
    }
    if ((self->f_fc != 0) && (self->f_f8 == 0) && (self->f_f9 == 0)) {
        r8u_call_001a8ee8(self, car);
    }
    if (((car->f_e0 & 0x2000u) != 0u) || ((car->f_e4 & 0x80u) != 0u)) {
        if (self->f_13c == 0u) {
            r8u_vcfn_001a90e0_slot124(GT_LOAD_P(void, GT_LOAD_P(R8uV001a90e0_Vt, self->f_0)->f_124), self);
        }
        self->f_13c = self->f_13c + 1u;
    }
    r8u_call_001a4d0c(self, car);
    return;
}
