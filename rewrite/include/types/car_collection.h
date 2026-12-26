/*
 * Shared CarCollection class types (guest 32-bit layout, 0x16768-0x1b9e4).
 * Owner: Garage3. All rewrites that touch MCarCollection include this header.
 */
#ifndef GT_TYPES_CAR_COLLECTION_H
#define GT_TYPES_CAR_COLLECTION_H

#include "../gt_types.h"
#include "car_parameter.h"

/* One owned car record (0x22 bytes): u16 car id + one byte per colour slot. */
typedef struct CarCollectionRecord {
    u16 car_id;     /* +0x00: low 16 bits of the car code */
    u8 colours[32]; /* +0x02: low nibble = owned count, high nibble = flags */
} CarCollectionRecord;
typedef CarCollectionRecord GtCarCollectionRecord;

/* A recently-rode / newly-gained list entry (4 bytes). */
typedef struct CarListEntry {
    u16 car_id; /* +0x00 */
    s8 flag;    /* +0x02 */
    u8 pad_03;  /* +0x03 */
} CarListEntry;
typedef CarListEntry GtCarListEntry;

/* Garage state at MCarCollection script object +0x14 (0x448 bytes). */
typedef struct CarCollectionData {
    s32 record_count;                   /* +0x00 */
    s32 my_car_type_count;              /* +0x04 */
    s32 my_all_car_count;               /* +0x08 */
    u32 riding_colour;                  /* +0x0c */
    u32 riding_code_low;                /* +0x10 */
    u32 riding_code_high;               /* +0x14 */
    u32 unk_18;                         /* +0x18 low word of money */
    u32 unk_1c;                         /* +0x1c high word of money */
    s32 attr2;                          /* +0x20 */
    s32 give_car_num;                   /* +0x24 */
    s32 recv_car_num;                   /* +0x28 */
    s32 trade_car_num;                  /* +0x2c */
    GT_PTR32(CarCollectionRecord) records;       /* +0x30 */
    CarListEntry recent[100];           /* +0x34..+0x1c3 */
    CarListEntry newly_gained[100];     /* +0x1c4..+0x353 */
    CarParameterHandle favorites[30];   /* +0x354..+0x443 */
    u32 pad_444;                        /* +0x444..+0x447 */
} CarCollectionData;
typedef CarCollectionData GtCarCollectionData;

_Static_assert(sizeof(CarCollectionRecord) == 0x22, "CarCollectionRecord size");
_Static_assert(offsetof(CarCollectionRecord, colours) == 0x02, "CarCollectionRecord colours");
_Static_assert(sizeof(CarListEntry) == 4, "CarListEntry size");
_Static_assert(offsetof(CarCollectionData, records) == 0x30, "CarCollectionData records");
 
 
 
_Static_assert(offsetof(CarCollectionData, riding_colour) == 0x0c, "CarCollectionData riding_colour");
#if GT_GUEST_LAYOUT
_Static_assert(offsetof(CarCollectionData, recent) == 0x34, "CarCollectionData recent");
_Static_assert(offsetof(CarCollectionData, newly_gained) == 0x1c4, "CarCollectionData newly_gained");
_Static_assert(offsetof(CarCollectionData, favorites) == 0x354, "CarCollectionData favorites");
_Static_assert(sizeof(CarCollectionData) == 0x448, "CarCollectionData size");
#endif

#endif /* GT_TYPES_CAR_COLLECTION_H */
