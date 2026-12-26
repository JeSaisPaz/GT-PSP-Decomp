/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 4u thread helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R4U_THREAD_H
#define GT_R4U_THREAD_H
#include "../include/gt_types.h"

typedef void (*R4uCode)(void);

typedef struct R4uObj_00258b28_ptr R4uObj_00258b28_ptr;
typedef struct R4uObj_00258b28_tmp2 R4uObj_00258b28_tmp2;
typedef struct R4uObj_00258ca8_object R4uObj_00258ca8_object;
typedef struct R4uObj_002593c4_object R4uObj_002593c4_object;
typedef struct R4uObj_00259454_value R4uObj_00259454_value;
typedef struct R4uObjNest_00259454_1 R4uObjNest_00259454_1;
typedef struct R4uObj_00259460_value R4uObj_00259460_value;
typedef struct R4uObj_00259460_tmp R4uObj_00259460_tmp;
typedef struct R4uObj_002594a0_value R4uObj_002594a0_value;
typedef struct R4uObj_002594f4_value R4uObj_002594f4_value;
typedef struct R4uObj_00259544_object R4uObj_00259544_object;
typedef struct R4uObj_002595a0_object R4uObj_002595a0_object;
typedef struct R4uObj_002595ec_object R4uObj_002595ec_object;
typedef struct R4uObj_00259638_object R4uObj_00259638_object;
typedef struct R4uObj_00259684_object R4uObj_00259684_object;
typedef struct R4uObj_002596d0_value R4uObj_002596d0_value;
typedef struct R4uObj_00259750_object R4uObj_00259750_object;
typedef struct R4uObj_002597f0_value2 R4uObj_002597f0_value2;
typedef struct R4uObj_002597f0_object R4uObj_002597f0_object;
typedef struct R4uObj_0025983c_value2 R4uObj_0025983c_value2;
typedef struct R4uObj_0025983c_object R4uObj_0025983c_object;
typedef struct R4uObj_00259888_value2 R4uObj_00259888_value2;
typedef struct R4uObj_002598d4_value R4uObj_002598d4_value;
typedef struct R4uObj_002598f4_value R4uObj_002598f4_value;
typedef struct R4uObj_00259950_value R4uObj_00259950_value;
typedef struct R4uObj_002599d4_value R4uObj_002599d4_value;
typedef struct R4uObj_00259bf0_object2 R4uObj_00259bf0_object2;
typedef struct R4uObj_00259bf0_value R4uObj_00259bf0_value;
typedef struct R4uObj_00259bf0_ptr R4uObj_00259bf0_ptr;
typedef struct R4uObj_00259d38_object4 R4uObj_00259d38_object4;
typedef struct R4uObj_00259d38_ptr R4uObj_00259d38_ptr;
typedef struct R4uObj_00259f58_object3 R4uObj_00259f58_object3;
typedef struct R4uObj_00259f58_ptr R4uObj_00259f58_ptr;
typedef struct R4uObj_00259fd0_value2 R4uObj_00259fd0_value2;
typedef struct R4uObj_0025a164_object4 R4uObj_0025a164_object4;
typedef struct R4uObj_0025a164_ptr R4uObj_0025a164_ptr;
typedef struct R4uObj_0025a1fc_object4 R4uObj_0025a1fc_object4;
typedef struct R4uObj_0025a1fc_ptr R4uObj_0025a1fc_ptr;
typedef struct R4uObj_0025a294_object4 R4uObj_0025a294_object4;
typedef struct R4uObj_0025a294_ptr R4uObj_0025a294_ptr;
typedef struct R4uObj_0025a338_object4 R4uObj_0025a338_object4;
typedef struct R4uObj_0025a338_value R4uObj_0025a338_value;
typedef struct R4uObj_0025a338_ptr R4uObj_0025a338_ptr;
typedef struct R4uObj_0025a40c_object4 R4uObj_0025a40c_object4;
typedef struct R4uObj_0025a40c_value R4uObj_0025a40c_value;
typedef struct R4uObj_0025a40c_ptr R4uObj_0025a40c_ptr;
typedef struct R4uObj_0025a4e0_value R4uObj_0025a4e0_value;
typedef struct R4uObj_0025a4e0_object4 R4uObj_0025a4e0_object4;
typedef struct R4uObj_0025a4e0_ptr R4uObj_0025a4e0_ptr;
typedef struct R4uObj_0025a680_object4 R4uObj_0025a680_object4;
typedef struct R4uObj_0025a680_value R4uObj_0025a680_value;
typedef struct R4uObj_0025a680_ptr R4uObj_0025a680_ptr;
typedef struct R4uObj_0025a71c_object4 R4uObj_0025a71c_object4;
typedef struct R4uObj_0025a71c_value R4uObj_0025a71c_value;
typedef struct R4uObj_0025a71c_ptr R4uObj_0025a71c_ptr;
typedef struct R4uObj_0025a7bc_object4 R4uObj_0025a7bc_object4;
typedef struct R4uObj_0025a7bc_value R4uObj_0025a7bc_value;
typedef struct R4uObj_0025a7bc_ptr R4uObj_0025a7bc_ptr;
typedef struct R4uObj_0025a86c_object4 R4uObj_0025a86c_object4;
typedef struct R4uObj_0025a86c_value R4uObj_0025a86c_value;
typedef struct R4uObj_0025a86c_ptr R4uObj_0025a86c_ptr;
typedef struct R4uObj_0025a91c_object4 R4uObj_0025a91c_object4;
typedef struct R4uObj_0025a91c_value R4uObj_0025a91c_value;
typedef struct R4uObj_0025a91c_ptr R4uObj_0025a91c_ptr;
typedef struct R4uObj_0025a9cc_object4 R4uObj_0025a9cc_object4;
typedef struct R4uObj_0025a9cc_value R4uObj_0025a9cc_value;
typedef struct R4uObj_0025a9cc_ptr R4uObj_0025a9cc_ptr;
typedef struct R4uObj_0025aa7c_value R4uObj_0025aa7c_value;
typedef struct R4uObj_0025aacc_value R4uObj_0025aacc_value;
typedef struct R4uObj_0025ab24_value R4uObj_0025ab24_value;
typedef struct R4uObj_0025ab6c_value R4uObj_0025ab6c_value;
typedef struct R4uObj_0025abcc_value R4uObj_0025abcc_value;
typedef struct R4uObj_0025ac30_value R4uObj_0025ac30_value;
typedef struct R4uObj_0025ac90_value R4uObj_0025ac90_value;
typedef struct R4uObj_0025acf4_object4 R4uObj_0025acf4_object4;
typedef struct R4uObj_0025acf4_ptr R4uObj_0025acf4_ptr;
typedef struct R4uObj_0025ad84_object4 R4uObj_0025ad84_object4;
typedef struct R4uObj_0025ad84_ptr R4uObj_0025ad84_ptr;
typedef struct R4uObj_0025ae14_object4 R4uObj_0025ae14_object4;
typedef struct R4uObj_0025ae14_ptr R4uObj_0025ae14_ptr;
typedef struct R4uObj_0025aea4_object4 R4uObj_0025aea4_object4;
typedef struct R4uObj_0025aea4_ptr R4uObj_0025aea4_ptr;
typedef struct R4uObj_0025af7c_object4 R4uObj_0025af7c_object4;
typedef struct R4uObj_0025af7c_ptr R4uObj_0025af7c_ptr;
typedef struct R4uObj_0025b054_value R4uObj_0025b054_value;
typedef struct R4uObj_0025b0a4_object R4uObj_0025b0a4_object;
typedef struct R4uObj_0025b0a4_ptr5 R4uObj_0025b0a4_ptr5;
typedef struct R4uObj_0025b0a4_ptr8 R4uObj_0025b0a4_ptr8;
typedef struct R4uObjNest_0025b0a4_1 R4uObjNest_0025b0a4_1;
typedef struct R4uObj_0025b2f0_object2 R4uObj_0025b2f0_object2;
typedef struct R4uObj_0025b4c0_value R4uObj_0025b4c0_value;
typedef struct R4uObj_0025b51c_value R4uObj_0025b51c_value;
typedef struct R4uObj_0025b570_value R4uObj_0025b570_value;
typedef struct R4uObj_0025b5a0_value R4uObj_0025b5a0_value;
typedef struct R4uObj_0025b5e4_value R4uObj_0025b5e4_value;
typedef struct R4uObj_0025b7ac_object2 R4uObj_0025b7ac_object2;
typedef struct R4uObj_0025b7ac_value R4uObj_0025b7ac_value;
typedef struct R4uObj_0025b7ac_ptr R4uObj_0025b7ac_ptr;
typedef struct R4uObj_0025b8f0_object4 R4uObj_0025b8f0_object4;
typedef struct R4uObj_0025b8f0_ptr R4uObj_0025b8f0_ptr;
typedef struct R4uObj_0025baec_object3 R4uObj_0025baec_object3;
typedef struct R4uObj_0025baec_ptr R4uObj_0025baec_ptr;
typedef struct R4uObj_0025bb60_value2 R4uObj_0025bb60_value2;
typedef struct R4uObj_0025bce8_object4 R4uObj_0025bce8_object4;
typedef struct R4uObj_0025bce8_value R4uObj_0025bce8_value;
typedef struct R4uObj_0025bce8_ptr R4uObj_0025bce8_ptr;
typedef struct R4uObj_0025bd68_object4 R4uObj_0025bd68_object4;
typedef struct R4uObj_0025bd68_value R4uObj_0025bd68_value;
typedef struct R4uObj_0025bd68_ptr R4uObj_0025bd68_ptr;
typedef struct R4uObj_0025bde8_object4 R4uObj_0025bde8_object4;
typedef struct R4uObj_0025bde8_value R4uObj_0025bde8_value;
typedef struct R4uObj_0025bde8_ptr R4uObj_0025bde8_ptr;
typedef struct R4uObj_0025be6c_object4 R4uObj_0025be6c_object4;
typedef struct R4uObj_0025be6c_value R4uObj_0025be6c_value;
typedef struct R4uObj_0025be6c_ptr R4uObj_0025be6c_ptr;
typedef struct R4uObj_0025bf2c_object4 R4uObj_0025bf2c_object4;
typedef struct R4uObj_0025bf2c_value R4uObj_0025bf2c_value;
typedef struct R4uObj_0025bf2c_ptr R4uObj_0025bf2c_ptr;
typedef struct R4uObj_0025bfe8_value R4uObj_0025bfe8_value;
typedef struct R4uObj_0025bfe8_object4 R4uObj_0025bfe8_object4;
typedef struct R4uObj_0025bfe8_ptr R4uObj_0025bfe8_ptr;
typedef struct R4uObj_0025c0e4_object4 R4uObj_0025c0e4_object4;
typedef struct R4uObj_0025c0e4_value R4uObj_0025c0e4_value;
typedef struct R4uObj_0025c0e4_ptr R4uObj_0025c0e4_ptr;
typedef struct R4uObj_0025c168_object4 R4uObj_0025c168_object4;
typedef struct R4uObj_0025c168_value R4uObj_0025c168_value;
typedef struct R4uObj_0025c168_ptr R4uObj_0025c168_ptr;
typedef struct R4uObj_0025c1ec_object4 R4uObj_0025c1ec_object4;
typedef struct R4uObj_0025c1ec_value R4uObj_0025c1ec_value;
typedef struct R4uObj_0025c1ec_ptr R4uObj_0025c1ec_ptr;
typedef struct R4uObj_0025c26c_object4 R4uObj_0025c26c_object4;
typedef struct R4uObj_0025c26c_value R4uObj_0025c26c_value;
typedef struct R4uObj_0025c26c_ptr R4uObj_0025c26c_ptr;
typedef struct R4uObj_0025c2f0_object4 R4uObj_0025c2f0_object4;
typedef struct R4uObj_0025c2f0_value R4uObj_0025c2f0_value;
typedef struct R4uObj_0025c2f0_ptr R4uObj_0025c2f0_ptr;
typedef struct R4uObj_0025c370_object4 R4uObj_0025c370_object4;
typedef struct R4uObj_0025c370_value R4uObj_0025c370_value;
typedef struct R4uObj_0025c370_ptr R4uObj_0025c370_ptr;
typedef struct R4uObj_0025c3f4_value R4uObj_0025c3f4_value;
typedef struct R4uObj_0025c43c_value R4uObj_0025c43c_value;
typedef struct R4uObj_0025c484_value R4uObj_0025c484_value;
typedef struct R4uObj_0025c4cc_value R4uObj_0025c4cc_value;
typedef struct R4uObj_0025c520_value R4uObj_0025c520_value;
typedef struct R4uObj_0025c574_value R4uObj_0025c574_value;
typedef struct R4uObj_0025c5c8_value R4uObj_0025c5c8_value;
typedef struct R4uObj_0025c61c_object4 R4uObj_0025c61c_object4;
typedef struct R4uObj_0025c61c_value R4uObj_0025c61c_value;
typedef struct R4uObj_0025c61c_ptr R4uObj_0025c61c_ptr;
typedef struct R4uObj_0025c69c_object4 R4uObj_0025c69c_object4;
typedef struct R4uObj_0025c69c_value R4uObj_0025c69c_value;
typedef struct R4uObj_0025c69c_ptr R4uObj_0025c69c_ptr;
typedef struct R4uObj_0025c71c_object4 R4uObj_0025c71c_object4;
typedef struct R4uObj_0025c71c_value R4uObj_0025c71c_value;
typedef struct R4uObj_0025c71c_ptr R4uObj_0025c71c_ptr;
typedef struct R4uObj_0025c79c_object4 R4uObj_0025c79c_object4;
typedef struct R4uObj_0025c79c_value R4uObj_0025c79c_value;
typedef struct R4uObj_0025c79c_ptr R4uObj_0025c79c_ptr;
typedef struct R4uObj_0025c81c_object4 R4uObj_0025c81c_object4;
typedef struct R4uObj_0025c81c_value R4uObj_0025c81c_value;
typedef struct R4uObj_0025c81c_ptr R4uObj_0025c81c_ptr;
typedef struct R4uObj_0025c89c_value R4uObj_0025c89c_value;
typedef struct R4uObj_0025c8e4_object R4uObj_0025c8e4_object;
typedef struct R4uObj_0025c8e4_ptr5 R4uObj_0025c8e4_ptr5;
typedef struct R4uObj_0025c8e4_ptr8 R4uObj_0025c8e4_ptr8;
typedef struct R4uObjNest_0025c8e4_1 R4uObjNest_0025c8e4_1;
typedef struct R4uObj_0025ca90_value2 R4uObj_0025ca90_value2;
typedef struct R4uObj_0025cb2c_object2 R4uObj_0025cb2c_object2;
typedef struct R4uObj_0025ce10_object R4uObj_0025ce10_object;
typedef struct R4uObj_0025ce5c_value R4uObj_0025ce5c_value;
typedef struct R4uObj_0025d240_object R4uObj_0025d240_object;
typedef struct R4uObj_0025d280_object R4uObj_0025d280_object;
typedef struct R4uObj_0025d2c0_object R4uObj_0025d2c0_object;
typedef struct R4uObj_0025d52c_object R4uObj_0025d52c_object;
typedef struct R4uObj_0025e22c_value2 R4uObj_0025e22c_value2;
typedef struct R4uObjNest_0025e22c_1 R4uObjNest_0025e22c_1;
typedef struct R4uObj_0025eb98_object R4uObj_0025eb98_object;
typedef struct R4uObj_0025f97c_object R4uObj_0025f97c_object;
typedef struct R4uObj_0025f97c_ptr R4uObj_0025f97c_ptr;
typedef struct R4uObj_0025fa6c_object R4uObj_0025fa6c_object;
typedef struct R4uObj_0025fa6c_ptr R4uObj_0025fa6c_ptr;
typedef struct R4uObj_0025fb5c_object R4uObj_0025fb5c_object;
typedef struct R4uObj_0025fb5c_ptr R4uObj_0025fb5c_ptr;
typedef struct R4uObj_002600ec_value R4uObj_002600ec_value;
typedef struct R4uObj_002601f4_object2 R4uObj_002601f4_object2;
typedef struct R4uObj_002601f4_value R4uObj_002601f4_value;
typedef struct R4uObj_002601f4_ptr R4uObj_002601f4_ptr;
typedef struct R4uObj_002604fc_object R4uObj_002604fc_object;
typedef struct R4uObj_00260c38_object R4uObj_00260c38_object;
typedef struct R4uObj_00260ca4_object R4uObj_00260ca4_object;
typedef struct R4uObj_00260d1c_object R4uObj_00260d1c_object;
typedef struct R4uObj_00260d64_object R4uObj_00260d64_object;
typedef struct R4uObj_00260e04_object R4uObj_00260e04_object;
typedef struct R4uObj_00260e60_object R4uObj_00260e60_object;
typedef struct R4uFrame_00258b28 R4uFrame_00258b28;
typedef struct R4uFrame_00258ca8 R4uFrame_00258ca8;
typedef struct R4uFrame_00258eb8 R4uFrame_00258eb8;
typedef struct R4uVt_00259bf0_ptr R4uVt_00259bf0_ptr;
typedef struct R4uFrame_00259d38 R4uFrame_00259d38;
typedef struct R4uVt_00259d38_ptr R4uVt_00259d38_ptr;
typedef struct R4uFrame_00259e78 R4uFrame_00259e78;
typedef struct R4uFrame_00259f58 R4uFrame_00259f58;
typedef struct R4uVt_00259f58_ptr R4uVt_00259f58_ptr;
typedef struct R4uFrame_00259fd0 R4uFrame_00259fd0;
typedef struct R4uFrame_0025a018 R4uFrame_0025a018;
typedef struct R4uFrame_0025a070 R4uFrame_0025a070;
typedef struct R4uFrame_0025a164 R4uFrame_0025a164;
typedef struct R4uVt_0025a164_ptr R4uVt_0025a164_ptr;
typedef struct R4uFrame_0025a1fc R4uFrame_0025a1fc;
typedef struct R4uVt_0025a1fc_ptr R4uVt_0025a1fc_ptr;
typedef struct R4uFrame_0025a294 R4uFrame_0025a294;
typedef struct R4uVt_0025a294_ptr R4uVt_0025a294_ptr;
typedef struct R4uFrame_0025a338 R4uFrame_0025a338;
typedef struct R4uVt_0025a338_ptr R4uVt_0025a338_ptr;
typedef struct R4uFrame_0025a40c R4uFrame_0025a40c;
typedef struct R4uVt_0025a40c_ptr R4uVt_0025a40c_ptr;
typedef struct R4uFrame_0025a4e0 R4uFrame_0025a4e0;
typedef struct R4uVt_0025a4e0_ptr R4uVt_0025a4e0_ptr;
typedef struct R4uFrame_0025a680 R4uFrame_0025a680;
typedef struct R4uVt_0025a680_ptr R4uVt_0025a680_ptr;
typedef struct R4uFrame_0025a71c R4uFrame_0025a71c;
typedef struct R4uVt_0025a71c_ptr R4uVt_0025a71c_ptr;
typedef struct R4uFrame_0025a7bc R4uFrame_0025a7bc;
typedef struct R4uVt_0025a7bc_ptr R4uVt_0025a7bc_ptr;
typedef struct R4uFrame_0025a86c R4uFrame_0025a86c;
typedef struct R4uVt_0025a86c_ptr R4uVt_0025a86c_ptr;
typedef struct R4uFrame_0025a91c R4uFrame_0025a91c;
typedef struct R4uVt_0025a91c_ptr R4uVt_0025a91c_ptr;
typedef struct R4uFrame_0025a9cc R4uFrame_0025a9cc;
typedef struct R4uVt_0025a9cc_ptr R4uVt_0025a9cc_ptr;
typedef struct R4uFrame_0025aa7c R4uFrame_0025aa7c;
typedef struct R4uFrame_0025aacc R4uFrame_0025aacc;
typedef struct R4uFrame_0025ab24 R4uFrame_0025ab24;
typedef struct R4uFrame_0025ab6c R4uFrame_0025ab6c;
typedef struct R4uFrame_0025abcc R4uFrame_0025abcc;
typedef struct R4uFrame_0025ac30 R4uFrame_0025ac30;
typedef struct R4uFrame_0025ac90 R4uFrame_0025ac90;
typedef struct R4uFrame_0025acf4 R4uFrame_0025acf4;
typedef struct R4uVt_0025acf4_ptr R4uVt_0025acf4_ptr;
typedef struct R4uFrame_0025ad84 R4uFrame_0025ad84;
typedef struct R4uVt_0025ad84_ptr R4uVt_0025ad84_ptr;
typedef struct R4uFrame_0025ae14 R4uFrame_0025ae14;
typedef struct R4uVt_0025ae14_ptr R4uVt_0025ae14_ptr;
typedef struct R4uFrame_0025aea4 R4uFrame_0025aea4;
typedef struct R4uVt_0025aea4_ptr R4uVt_0025aea4_ptr;
typedef struct R4uFrame_0025af7c R4uFrame_0025af7c;
typedef struct R4uVt_0025af7c_ptr R4uVt_0025af7c_ptr;
typedef struct R4uFrame_0025b054 R4uFrame_0025b054;
typedef struct R4uFrame_0025b0a4 R4uFrame_0025b0a4;
typedef struct R4uVt_0025b0a4_object R4uVt_0025b0a4_object;
typedef struct R4uFrame_0025b250 R4uFrame_0025b250;
typedef struct R4uFrame_0025b2f0 R4uFrame_0025b2f0;
typedef struct R4uVt_0025b2f0_object2 R4uVt_0025b2f0_object2;
typedef struct R4uVt_0025b7ac_ptr R4uVt_0025b7ac_ptr;
typedef struct R4uFrame_0025b8f0 R4uFrame_0025b8f0;
typedef struct R4uVt_0025b8f0_ptr R4uVt_0025b8f0_ptr;
typedef struct R4uFrame_0025ba2c R4uFrame_0025ba2c;
typedef struct R4uFrame_0025ba8c R4uFrame_0025ba8c;
typedef struct R4uFrame_0025baec R4uFrame_0025baec;
typedef struct R4uVt_0025baec_ptr R4uVt_0025baec_ptr;
typedef struct R4uFrame_0025bb60 R4uFrame_0025bb60;
typedef struct R4uFrame_0025bba4 R4uFrame_0025bba4;
typedef struct R4uFrame_0025bbf8 R4uFrame_0025bbf8;
typedef struct R4uFrame_0025bce8 R4uFrame_0025bce8;
typedef struct R4uVt_0025bce8_ptr R4uVt_0025bce8_ptr;
typedef struct R4uFrame_0025bd68 R4uFrame_0025bd68;
typedef struct R4uVt_0025bd68_ptr R4uVt_0025bd68_ptr;
typedef struct R4uFrame_0025bde8 R4uFrame_0025bde8;
typedef struct R4uVt_0025bde8_ptr R4uVt_0025bde8_ptr;
typedef struct R4uFrame_0025be6c R4uFrame_0025be6c;
typedef struct R4uVt_0025be6c_ptr R4uVt_0025be6c_ptr;
typedef struct R4uFrame_0025bf2c R4uFrame_0025bf2c;
typedef struct R4uVt_0025bf2c_ptr R4uVt_0025bf2c_ptr;
typedef struct R4uFrame_0025bfe8 R4uFrame_0025bfe8;
typedef struct R4uVt_0025bfe8_ptr R4uVt_0025bfe8_ptr;
typedef struct R4uFrame_0025c0e4 R4uFrame_0025c0e4;
typedef struct R4uVt_0025c0e4_ptr R4uVt_0025c0e4_ptr;
typedef struct R4uFrame_0025c168 R4uFrame_0025c168;
typedef struct R4uVt_0025c168_ptr R4uVt_0025c168_ptr;
typedef struct R4uFrame_0025c1ec R4uFrame_0025c1ec;
typedef struct R4uVt_0025c1ec_ptr R4uVt_0025c1ec_ptr;
typedef struct R4uFrame_0025c26c R4uFrame_0025c26c;
typedef struct R4uVt_0025c26c_ptr R4uVt_0025c26c_ptr;
typedef struct R4uFrame_0025c2f0 R4uFrame_0025c2f0;
typedef struct R4uVt_0025c2f0_ptr R4uVt_0025c2f0_ptr;
typedef struct R4uFrame_0025c370 R4uFrame_0025c370;
typedef struct R4uVt_0025c370_ptr R4uVt_0025c370_ptr;
typedef struct R4uFrame_0025c3f4 R4uFrame_0025c3f4;
typedef struct R4uFrame_0025c43c R4uFrame_0025c43c;
typedef struct R4uFrame_0025c484 R4uFrame_0025c484;
typedef struct R4uFrame_0025c4cc R4uFrame_0025c4cc;
typedef struct R4uFrame_0025c520 R4uFrame_0025c520;
typedef struct R4uFrame_0025c574 R4uFrame_0025c574;
typedef struct R4uFrame_0025c5c8 R4uFrame_0025c5c8;
typedef struct R4uFrame_0025c61c R4uFrame_0025c61c;
typedef struct R4uVt_0025c61c_ptr R4uVt_0025c61c_ptr;
typedef struct R4uFrame_0025c69c R4uFrame_0025c69c;
typedef struct R4uVt_0025c69c_ptr R4uVt_0025c69c_ptr;
typedef struct R4uFrame_0025c71c R4uFrame_0025c71c;
typedef struct R4uVt_0025c71c_ptr R4uVt_0025c71c_ptr;
typedef struct R4uFrame_0025c79c R4uFrame_0025c79c;
typedef struct R4uVt_0025c79c_ptr R4uVt_0025c79c_ptr;
typedef struct R4uFrame_0025c81c R4uFrame_0025c81c;
typedef struct R4uVt_0025c81c_ptr R4uVt_0025c81c_ptr;
typedef struct R4uFrame_0025c89c R4uFrame_0025c89c;
typedef struct R4uFrame_0025c8e4 R4uFrame_0025c8e4;
typedef struct R4uVt_0025c8e4_object R4uVt_0025c8e4_object;
typedef struct R4uFrame_0025ca90 R4uFrame_0025ca90;
typedef struct R4uFrame_0025cb2c R4uFrame_0025cb2c;
typedef struct R4uVt_0025cb2c_object2 R4uVt_0025cb2c_object2;
typedef struct R4uFrame_0025ce5c R4uFrame_0025ce5c;
typedef struct R4uFrame_0025ced0 R4uFrame_0025ced0;
typedef struct R4uFrame_0025cfb0 R4uFrame_0025cfb0;
typedef struct R4uFrame_0025d1c0 R4uFrame_0025d1c0;
typedef struct R4uFrame_0025d4a8 R4uFrame_0025d4a8;
typedef struct R4uFrame_0025e22c R4uFrame_0025e22c;
typedef struct R4uFrame_0025eb48 R4uFrame_0025eb48;
typedef struct R4uFrame_0025f97c R4uFrame_0025f97c;
typedef struct R4uVt_0025f97c_ptr R4uVt_0025f97c_ptr;
typedef struct R4uFrame_0025fa6c R4uFrame_0025fa6c;
typedef struct R4uVt_0025fa6c_ptr R4uVt_0025fa6c_ptr;
typedef struct R4uFrame_0025fb5c R4uFrame_0025fb5c;
typedef struct R4uVt_0025fb5c_ptr R4uVt_0025fb5c_ptr;
typedef struct R4uFrame_00260008 R4uFrame_00260008;
typedef struct R4uFrame_002600ec R4uFrame_002600ec;
typedef struct R4uFrame_00260198 R4uFrame_00260198;
typedef struct R4uFrame_002601f4 R4uFrame_002601f4;
typedef struct R4uVt_002601f4_ptr R4uVt_002601f4_ptr;
typedef struct R4uFrame_002602c8 R4uFrame_002602c8;
typedef struct R4uFrame_00260340 R4uFrame_00260340;

struct R4uFrame_00258b28 {
    s32 f_30;
    s32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00258b28, f_30) == 0x0, "R4uFrame_00258b28.f_30");
_Static_assert(offsetof(R4uFrame_00258b28, f_2c) == 0x4, "R4uFrame_00258b28.f_2c");

struct R4uFrame_00258ca8 {
    GT_PTR32(void) f_5c[11];
    u8 pad_2c[24];
    u32 f_18;
    u32 f_14;
    u32 f_10;
    u32 f_c;
    u32 f_8;
    u32 f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00258ca8, f_5c) == 0x0, "R4uFrame_00258ca8.f_5c");
_Static_assert(offsetof(R4uFrame_00258ca8, f_18) == 0x44, "R4uFrame_00258ca8.f_18");
_Static_assert(offsetof(R4uFrame_00258ca8, f_14) == 0x48, "R4uFrame_00258ca8.f_14");
_Static_assert(offsetof(R4uFrame_00258ca8, f_10) == 0x4c, "R4uFrame_00258ca8.f_10");
_Static_assert(offsetof(R4uFrame_00258ca8, f_c) == 0x50, "R4uFrame_00258ca8.f_c");
_Static_assert(offsetof(R4uFrame_00258ca8, f_8) == 0x54, "R4uFrame_00258ca8.f_8");
_Static_assert(offsetof(R4uFrame_00258ca8, f_4) == 0x58, "R4uFrame_00258ca8.f_4");
#endif

struct R4uFrame_00258eb8 {
    u8 f_30[4];
    GT_PTR32(u8) f_2c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00258eb8, f_30) == 0x0, "R4uFrame_00258eb8.f_30");
_Static_assert(offsetof(R4uFrame_00258eb8, f_2c) == 0x4, "R4uFrame_00258eb8.f_2c");
#endif

typedef u64 (*R4uVfn_00259bf0_1)(void *);

struct R4uVt_00259bf0_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_00259bf0_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00259bf0_ptr, f_50) == 0x50, "R4uVt_00259bf0_ptr.f_50");
#endif

struct R4uFrame_00259d38 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00259d38, f_20) == 0x0, "R4uFrame_00259d38.f_20");

typedef u64 (*R4uVfn_00259d38_1)(void *);

struct R4uVt_00259d38_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_00259d38_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00259d38_ptr, f_50) == 0x50, "R4uVt_00259d38_ptr.f_50");
#endif

struct R4uFrame_00259e78 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00259e78, f_30) == 0x0, "R4uFrame_00259e78.f_30");

struct R4uFrame_00259f58 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00259f58, f_20) == 0x0, "R4uFrame_00259f58.f_20");

typedef u64 (*R4uVfn_00259f58_1)(void *);

struct R4uVt_00259f58_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_00259f58_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00259f58_ptr, f_50) == 0x50, "R4uVt_00259f58_ptr.f_50");
#endif

struct R4uFrame_00259fd0 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00259fd0, f_20) == 0x0, "R4uFrame_00259fd0.f_20");

struct R4uFrame_0025a018 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025a018, f_20) == 0x0, "R4uFrame_0025a018.f_20");

struct R4uFrame_0025a070 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025a070, f_20) == 0x0, "R4uFrame_0025a070.f_20");

struct R4uFrame_0025a164 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a164, f_30) == 0x0, "R4uFrame_0025a164.f_30");

typedef u64 (*R4uVfn_0025a164_1)(void *);

struct R4uVt_0025a164_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a164_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a164_ptr, f_50) == 0x50, "R4uVt_0025a164_ptr.f_50");
#endif

struct R4uFrame_0025a1fc {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a1fc, f_30) == 0x0, "R4uFrame_0025a1fc.f_30");

typedef u64 (*R4uVfn_0025a1fc_1)(void *);

struct R4uVt_0025a1fc_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a1fc_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a1fc_ptr, f_50) == 0x50, "R4uVt_0025a1fc_ptr.f_50");
#endif

struct R4uFrame_0025a294 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a294, f_30) == 0x0, "R4uFrame_0025a294.f_30");

typedef u64 (*R4uVfn_0025a294_1)(void *);

struct R4uVt_0025a294_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a294_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a294_ptr, f_50) == 0x50, "R4uVt_0025a294_ptr.f_50");
#endif

struct R4uFrame_0025a338 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a338, f_30) == 0x0, "R4uFrame_0025a338.f_30");

typedef u64 (*R4uVfn_0025a338_1)(void *);

struct R4uVt_0025a338_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a338_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a338_ptr, f_50) == 0x50, "R4uVt_0025a338_ptr.f_50");
#endif

struct R4uFrame_0025a40c {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a40c, f_30) == 0x0, "R4uFrame_0025a40c.f_30");

typedef u64 (*R4uVfn_0025a40c_1)(void *);

struct R4uVt_0025a40c_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a40c_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a40c_ptr, f_50) == 0x50, "R4uVt_0025a40c_ptr.f_50");
#endif

struct R4uFrame_0025a4e0 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a4e0, f_30) == 0x0, "R4uFrame_0025a4e0.f_30");

typedef u64 (*R4uVfn_0025a4e0_1)(void *);

struct R4uVt_0025a4e0_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a4e0_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a4e0_ptr, f_50) == 0x50, "R4uVt_0025a4e0_ptr.f_50");
#endif

struct R4uFrame_0025a680 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a680, f_30) == 0x0, "R4uFrame_0025a680.f_30");

typedef s64 (*R4uVfn_0025a680_1)(void *);

struct R4uVt_0025a680_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a680_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a680_ptr, f_50) == 0x50, "R4uVt_0025a680_ptr.f_50");
#endif

struct R4uFrame_0025a71c {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a71c, f_30) == 0x0, "R4uFrame_0025a71c.f_30");

typedef s64 (*R4uVfn_0025a71c_1)(void *);

struct R4uVt_0025a71c_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a71c_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a71c_ptr, f_50) == 0x50, "R4uVt_0025a71c_ptr.f_50");
#endif

struct R4uFrame_0025a7bc {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a7bc, f_30) == 0x0, "R4uFrame_0025a7bc.f_30");

typedef u64 (*R4uVfn_0025a7bc_1)(void *);

struct R4uVt_0025a7bc_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a7bc_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a7bc_ptr, f_50) == 0x50, "R4uVt_0025a7bc_ptr.f_50");
#endif

struct R4uFrame_0025a86c {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a86c, f_30) == 0x0, "R4uFrame_0025a86c.f_30");

typedef u64 (*R4uVfn_0025a86c_1)(void *);

struct R4uVt_0025a86c_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a86c_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a86c_ptr, f_50) == 0x50, "R4uVt_0025a86c_ptr.f_50");
#endif

struct R4uFrame_0025a91c {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a91c, f_30) == 0x0, "R4uFrame_0025a91c.f_30");

typedef u64 (*R4uVfn_0025a91c_1)(void *);

struct R4uVt_0025a91c_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a91c_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a91c_ptr, f_50) == 0x50, "R4uVt_0025a91c_ptr.f_50");
#endif

struct R4uFrame_0025a9cc {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025a9cc, f_30) == 0x0, "R4uFrame_0025a9cc.f_30");

typedef u64 (*R4uVfn_0025a9cc_1)(void *);

struct R4uVt_0025a9cc_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025a9cc_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025a9cc_ptr, f_50) == 0x50, "R4uVt_0025a9cc_ptr.f_50");
#endif

struct R4uFrame_0025aa7c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025aa7c, f_20) == 0x0, "R4uFrame_0025aa7c.f_20");

struct R4uFrame_0025aacc {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025aacc, f_20) == 0x0, "R4uFrame_0025aacc.f_20");

struct R4uFrame_0025ab24 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025ab24, f_20) == 0x0, "R4uFrame_0025ab24.f_20");

struct R4uFrame_0025ab6c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025ab6c, f_20) == 0x0, "R4uFrame_0025ab6c.f_20");

struct R4uFrame_0025abcc {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025abcc, f_20) == 0x0, "R4uFrame_0025abcc.f_20");

struct R4uFrame_0025ac30 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025ac30, f_20) == 0x0, "R4uFrame_0025ac30.f_20");

struct R4uFrame_0025ac90 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025ac90, f_20) == 0x0, "R4uFrame_0025ac90.f_20");

struct R4uFrame_0025acf4 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025acf4, f_30) == 0x0, "R4uFrame_0025acf4.f_30");

typedef u64 (*R4uVfn_0025acf4_1)(void *);

struct R4uVt_0025acf4_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025acf4_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025acf4_ptr, f_50) == 0x50, "R4uVt_0025acf4_ptr.f_50");
#endif

struct R4uFrame_0025ad84 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025ad84, f_30) == 0x0, "R4uFrame_0025ad84.f_30");

typedef u64 (*R4uVfn_0025ad84_1)(void *);

struct R4uVt_0025ad84_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025ad84_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025ad84_ptr, f_50) == 0x50, "R4uVt_0025ad84_ptr.f_50");
#endif

struct R4uFrame_0025ae14 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025ae14, f_30) == 0x0, "R4uFrame_0025ae14.f_30");

typedef u64 (*R4uVfn_0025ae14_1)(void *);

struct R4uVt_0025ae14_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025ae14_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025ae14_ptr, f_50) == 0x50, "R4uVt_0025ae14_ptr.f_50");
#endif

struct R4uFrame_0025aea4 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025aea4, f_30) == 0x0, "R4uFrame_0025aea4.f_30");

typedef u32 (*R4uVfn_0025aea4_1)(void *);

struct R4uVt_0025aea4_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025aea4_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025aea4_ptr, f_50) == 0x50, "R4uVt_0025aea4_ptr.f_50");
#endif

struct R4uFrame_0025af7c {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025af7c, f_30) == 0x0, "R4uFrame_0025af7c.f_30");

typedef u32 (*R4uVfn_0025af7c_1)(void *);

struct R4uVt_0025af7c_ptr {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_0025af7c_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025af7c_ptr, f_50) == 0x50, "R4uVt_0025af7c_ptr.f_50");
#endif

struct R4uFrame_0025b054 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025b054, f_20) == 0x0, "R4uFrame_0025b054.f_20");

struct R4uFrame_0025b0a4 {
    u8 f_160;
    u8 f_15f[3];
    GT_PTR32(u8) f_15c;
    GT_PTR32(R4uObj_0025b0a4_ptr8) f_158[78];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025b0a4, f_160) == 0x0, "R4uFrame_0025b0a4.f_160");
_Static_assert(offsetof(R4uFrame_0025b0a4, f_15f) == 0x1, "R4uFrame_0025b0a4.f_15f");
_Static_assert(offsetof(R4uFrame_0025b0a4, f_15c) == 0x4, "R4uFrame_0025b0a4.f_15c");
_Static_assert(offsetof(R4uFrame_0025b0a4, f_158) == 0x8, "R4uFrame_0025b0a4.f_158");
#endif

typedef void (*R4uFp_0025b0a4_ptr7)(void *, void *);

struct R4uVt_0025b0a4_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0025b0a4_ptr7) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025b0a4_object, f_108) == 0x108, "R4uVt_0025b0a4_object.f_108");
#endif

struct R4uFrame_0025b250 {
    u8 f_20[4];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025b250, f_20) == 0x0, "R4uFrame_0025b250.f_20");
_Static_assert(offsetof(R4uFrame_0025b250, f_1c) == 0x4, "R4uFrame_0025b250.f_1c");
#endif

struct R4uFrame_0025b2f0 {
    u8 f_20[4];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025b2f0, f_20) == 0x0, "R4uFrame_0025b2f0.f_20");
_Static_assert(offsetof(R4uFrame_0025b2f0, f_1c) == 0x4, "R4uFrame_0025b2f0.f_1c");
#endif

typedef void (*R4uVfn_0025b2f0_1)(void *, void *, void *, void *);

struct R4uVt_0025b2f0_object2 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_0025b2f0_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025b2f0_object2, f_c) == 0xc, "R4uVt_0025b2f0_object2.f_c");
#endif

typedef u32 (*R4uVfn_0025b7ac_1)(void *);

struct R4uVt_0025b7ac_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025b7ac_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025b7ac_ptr, f_4c) == 0x4c, "R4uVt_0025b7ac_ptr.f_4c");
#endif

struct R4uFrame_0025b8f0 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025b8f0, f_20) == 0x0, "R4uFrame_0025b8f0.f_20");

typedef u32 (*R4uVfn_0025b8f0_1)(void *);

struct R4uVt_0025b8f0_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025b8f0_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025b8f0_ptr, f_4c) == 0x4c, "R4uVt_0025b8f0_ptr.f_4c");
#endif

struct R4uFrame_0025ba2c {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025ba2c, f_20) == 0x0, "R4uFrame_0025ba2c.f_20");
#endif

struct R4uFrame_0025ba8c {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025ba8c, f_20) == 0x0, "R4uFrame_0025ba8c.f_20");
#endif

struct R4uFrame_0025baec {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0025baec, f_20) == 0x0, "R4uFrame_0025baec.f_20");

typedef u32 (*R4uVfn_0025baec_1)(void *);

struct R4uVt_0025baec_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025baec_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025baec_ptr, f_4c) == 0x4c, "R4uVt_0025baec_ptr.f_4c");
#endif

struct R4uFrame_0025bb60 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0025bb60, f_20) == 0x0, "R4uFrame_0025bb60.f_20");

struct R4uFrame_0025bba4 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025bba4, f_20) == 0x0, "R4uFrame_0025bba4.f_20");
#endif

struct R4uFrame_0025bbf8 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025bbf8, f_20) == 0x0, "R4uFrame_0025bbf8.f_20");
#endif

struct R4uFrame_0025bce8 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025bce8, f_20) == 0x0, "R4uFrame_0025bce8.f_20");

typedef s32 (*R4uVfn_0025bce8_1)(void *);

struct R4uVt_0025bce8_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025bce8_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025bce8_ptr, f_4c) == 0x4c, "R4uVt_0025bce8_ptr.f_4c");
#endif

struct R4uFrame_0025bd68 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025bd68, f_20) == 0x0, "R4uFrame_0025bd68.f_20");

typedef s32 (*R4uVfn_0025bd68_1)(void *);

struct R4uVt_0025bd68_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025bd68_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025bd68_ptr, f_4c) == 0x4c, "R4uVt_0025bd68_ptr.f_4c");
#endif

struct R4uFrame_0025bde8 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025bde8, f_20) == 0x0, "R4uFrame_0025bde8.f_20");

typedef s32 (*R4uVfn_0025bde8_1)(void *);

struct R4uVt_0025bde8_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025bde8_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025bde8_ptr, f_4c) == 0x4c, "R4uVt_0025bde8_ptr.f_4c");
#endif

struct R4uFrame_0025be6c {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025be6c, f_30) == 0x0, "R4uFrame_0025be6c.f_30");

typedef u32 (*R4uVfn_0025be6c_1)(void *);

struct R4uVt_0025be6c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025be6c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025be6c_ptr, f_4c) == 0x4c, "R4uVt_0025be6c_ptr.f_4c");
#endif

struct R4uFrame_0025bf2c {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025bf2c, f_30) == 0x0, "R4uFrame_0025bf2c.f_30");

typedef u32 (*R4uVfn_0025bf2c_1)(void *);

struct R4uVt_0025bf2c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025bf2c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025bf2c_ptr, f_4c) == 0x4c, "R4uVt_0025bf2c_ptr.f_4c");
#endif

struct R4uFrame_0025bfe8 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025bfe8, f_30) == 0x0, "R4uFrame_0025bfe8.f_30");

typedef u32 (*R4uVfn_0025bfe8_1)(void *);

struct R4uVt_0025bfe8_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025bfe8_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025bfe8_ptr, f_4c) == 0x4c, "R4uVt_0025bfe8_ptr.f_4c");
#endif

struct R4uFrame_0025c0e4 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c0e4, f_20) == 0x0, "R4uFrame_0025c0e4.f_20");

typedef s32 (*R4uVfn_0025c0e4_1)(void *);

struct R4uVt_0025c0e4_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c0e4_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c0e4_ptr, f_4c) == 0x4c, "R4uVt_0025c0e4_ptr.f_4c");
#endif

struct R4uFrame_0025c168 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c168, f_20) == 0x0, "R4uFrame_0025c168.f_20");

typedef s32 (*R4uVfn_0025c168_1)(void *);

struct R4uVt_0025c168_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c168_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c168_ptr, f_4c) == 0x4c, "R4uVt_0025c168_ptr.f_4c");
#endif

struct R4uFrame_0025c1ec {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c1ec, f_20) == 0x0, "R4uFrame_0025c1ec.f_20");

typedef u32 (*R4uVfn_0025c1ec_1)(void *);

struct R4uVt_0025c1ec_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c1ec_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c1ec_ptr, f_4c) == 0x4c, "R4uVt_0025c1ec_ptr.f_4c");
#endif

struct R4uFrame_0025c26c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c26c, f_20) == 0x0, "R4uFrame_0025c26c.f_20");

typedef u32 (*R4uVfn_0025c26c_1)(void *);

struct R4uVt_0025c26c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c26c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c26c_ptr, f_4c) == 0x4c, "R4uVt_0025c26c_ptr.f_4c");
#endif

struct R4uFrame_0025c2f0 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c2f0, f_20) == 0x0, "R4uFrame_0025c2f0.f_20");

typedef u32 (*R4uVfn_0025c2f0_1)(void *);

struct R4uVt_0025c2f0_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c2f0_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c2f0_ptr, f_4c) == 0x4c, "R4uVt_0025c2f0_ptr.f_4c");
#endif

struct R4uFrame_0025c370 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c370, f_20) == 0x0, "R4uFrame_0025c370.f_20");

typedef u32 (*R4uVfn_0025c370_1)(void *);

struct R4uVt_0025c370_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c370_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c370_ptr, f_4c) == 0x4c, "R4uVt_0025c370_ptr.f_4c");
#endif

struct R4uFrame_0025c3f4 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c3f4, f_20) == 0x0, "R4uFrame_0025c3f4.f_20");

struct R4uFrame_0025c43c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c43c, f_20) == 0x0, "R4uFrame_0025c43c.f_20");

struct R4uFrame_0025c484 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c484, f_20) == 0x0, "R4uFrame_0025c484.f_20");

struct R4uFrame_0025c4cc {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c4cc, f_20) == 0x0, "R4uFrame_0025c4cc.f_20");

struct R4uFrame_0025c520 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c520, f_20) == 0x0, "R4uFrame_0025c520.f_20");

struct R4uFrame_0025c574 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c574, f_20) == 0x0, "R4uFrame_0025c574.f_20");

struct R4uFrame_0025c5c8 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c5c8, f_20) == 0x0, "R4uFrame_0025c5c8.f_20");

struct R4uFrame_0025c61c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c61c, f_20) == 0x0, "R4uFrame_0025c61c.f_20");

typedef u32 (*R4uVfn_0025c61c_1)(void *);

struct R4uVt_0025c61c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c61c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c61c_ptr, f_4c) == 0x4c, "R4uVt_0025c61c_ptr.f_4c");
#endif

struct R4uFrame_0025c69c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c69c, f_20) == 0x0, "R4uFrame_0025c69c.f_20");

typedef u32 (*R4uVfn_0025c69c_1)(void *);

struct R4uVt_0025c69c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c69c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c69c_ptr, f_4c) == 0x4c, "R4uVt_0025c69c_ptr.f_4c");
#endif

struct R4uFrame_0025c71c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c71c, f_20) == 0x0, "R4uFrame_0025c71c.f_20");

typedef u32 (*R4uVfn_0025c71c_1)(void *);

struct R4uVt_0025c71c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c71c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c71c_ptr, f_4c) == 0x4c, "R4uVt_0025c71c_ptr.f_4c");
#endif

struct R4uFrame_0025c79c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c79c, f_20) == 0x0, "R4uFrame_0025c79c.f_20");

typedef u32 (*R4uVfn_0025c79c_1)(void *);

struct R4uVt_0025c79c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c79c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c79c_ptr, f_4c) == 0x4c, "R4uVt_0025c79c_ptr.f_4c");
#endif

struct R4uFrame_0025c81c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c81c, f_20) == 0x0, "R4uFrame_0025c81c.f_20");

typedef u32 (*R4uVfn_0025c81c_1)(void *);

struct R4uVt_0025c81c_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025c81c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c81c_ptr, f_4c) == 0x4c, "R4uVt_0025c81c_ptr.f_4c");
#endif

struct R4uFrame_0025c89c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025c89c, f_20) == 0x0, "R4uFrame_0025c89c.f_20");

struct R4uFrame_0025c8e4 {
    u8 f_160;
    u8 f_15f[3];
    GT_PTR32(u8) f_15c;
    GT_PTR32(R4uObj_0025c8e4_ptr8) f_158[78];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025c8e4, f_160) == 0x0, "R4uFrame_0025c8e4.f_160");
_Static_assert(offsetof(R4uFrame_0025c8e4, f_15f) == 0x1, "R4uFrame_0025c8e4.f_15f");
_Static_assert(offsetof(R4uFrame_0025c8e4, f_15c) == 0x4, "R4uFrame_0025c8e4.f_15c");
_Static_assert(offsetof(R4uFrame_0025c8e4, f_158) == 0x8, "R4uFrame_0025c8e4.f_158");
#endif

typedef void (*R4uFp_0025c8e4_ptr7)(void *, void *);

struct R4uVt_0025c8e4_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0025c8e4_ptr7) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025c8e4_object, f_108) == 0x108, "R4uVt_0025c8e4_object.f_108");
#endif

struct R4uFrame_0025ca90 {
    u8 f_20[4];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025ca90, f_20) == 0x0, "R4uFrame_0025ca90.f_20");
_Static_assert(offsetof(R4uFrame_0025ca90, f_1c) == 0x4, "R4uFrame_0025ca90.f_1c");
#endif

struct R4uFrame_0025cb2c {
    u8 f_20[4];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025cb2c, f_20) == 0x0, "R4uFrame_0025cb2c.f_20");
_Static_assert(offsetof(R4uFrame_0025cb2c, f_1c) == 0x4, "R4uFrame_0025cb2c.f_1c");
#endif

typedef void (*R4uVfn_0025cb2c_1)(void *, void *, void *, void *);

struct R4uVt_0025cb2c_object2 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_0025cb2c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025cb2c_object2, f_c) == 0xc, "R4uVt_0025cb2c_object2.f_c");
#endif

struct R4uFrame_0025ce5c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025ce5c, f_20) == 0x0, "R4uFrame_0025ce5c.f_20");

struct R4uFrame_0025ced0 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025ced0, f_20) == 0x0, "R4uFrame_0025ced0.f_20");
#endif

struct R4uFrame_0025cfb0 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025cfb0, f_20) == 0x0, "R4uFrame_0025cfb0.f_20");

struct R4uFrame_0025d1c0 {
    u32 f_20;
    s32 f_1c[3];
};
_Static_assert(offsetof(R4uFrame_0025d1c0, f_20) == 0x0, "R4uFrame_0025d1c0.f_20");
_Static_assert(offsetof(R4uFrame_0025d1c0, f_1c) == 0x4, "R4uFrame_0025d1c0.f_1c");

struct R4uFrame_0025d4a8 {
    s32 f_20;
    u8 f_1c[12];
};
_Static_assert(offsetof(R4uFrame_0025d4a8, f_20) == 0x0, "R4uFrame_0025d4a8.f_20");
_Static_assert(offsetof(R4uFrame_0025d4a8, f_1c) == 0x4, "R4uFrame_0025d4a8.f_1c");

struct R4uFrame_0025e22c {
    u8 f_20[4];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025e22c, f_20) == 0x0, "R4uFrame_0025e22c.f_20");
_Static_assert(offsetof(R4uFrame_0025e22c, f_1c) == 0x4, "R4uFrame_0025e22c.f_1c");
#endif

struct R4uFrame_0025eb48 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025eb48, f_20) == 0x0, "R4uFrame_0025eb48.f_20");
#endif

struct R4uFrame_0025f97c {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0025f97c, f_20) == 0x0, "R4uFrame_0025f97c.f_20");

typedef void (*R4uVfn_0025f97c_1)(void *, void *);

typedef void (*R4uVfn_0025f97c_2)(void *);

struct R4uVt_0025f97c_ptr {
    u8 pad_0[4];
    GT_FNPTR32(R4uVfn_0025f97c_2) f_4;
    u8 pad_8[4];
    GT_FNPTR32(R4uVfn_0025f97c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025f97c_ptr, f_4) == 0x4, "R4uVt_0025f97c_ptr.f_4");
_Static_assert(offsetof(R4uVt_0025f97c_ptr, f_c) == 0xc, "R4uVt_0025f97c_ptr.f_c");
#endif

struct R4uFrame_0025fa6c {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0025fa6c, f_20) == 0x0, "R4uFrame_0025fa6c.f_20");

typedef void (*R4uVfn_0025fa6c_1)(void *, void *);

typedef void (*R4uVfn_0025fa6c_2)(void *);

struct R4uVt_0025fa6c_ptr {
    u8 pad_0[4];
    GT_FNPTR32(R4uVfn_0025fa6c_2) f_4;
    u8 pad_8[4];
    GT_FNPTR32(R4uVfn_0025fa6c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025fa6c_ptr, f_4) == 0x4, "R4uVt_0025fa6c_ptr.f_4");
_Static_assert(offsetof(R4uVt_0025fa6c_ptr, f_c) == 0xc, "R4uVt_0025fa6c_ptr.f_c");
#endif

struct R4uFrame_0025fb5c {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0025fb5c, f_20) == 0x0, "R4uFrame_0025fb5c.f_20");

typedef void (*R4uVfn_0025fb5c_1)(void *, void *);

typedef void (*R4uVfn_0025fb5c_2)(void *);

struct R4uVt_0025fb5c_ptr {
    u8 pad_0[4];
    GT_FNPTR32(R4uVfn_0025fb5c_2) f_4;
    u8 pad_8[4];
    GT_FNPTR32(R4uVfn_0025fb5c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025fb5c_ptr, f_4) == 0x4, "R4uVt_0025fb5c_ptr.f_4");
_Static_assert(offsetof(R4uVt_0025fb5c_ptr, f_c) == 0xc, "R4uVt_0025fb5c_ptr.f_c");
#endif

struct R4uFrame_00260008 {
    u8 f_30[16];
};
_Static_assert(offsetof(R4uFrame_00260008, f_30) == 0x0, "R4uFrame_00260008.f_30");

struct R4uFrame_002600ec {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_002600ec, f_20) == 0x0, "R4uFrame_002600ec.f_20");

struct R4uFrame_00260198 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00260198, f_20) == 0x0, "R4uFrame_00260198.f_20");

struct R4uFrame_002601f4 {
    GT_PTR32(R4uObj_002601f4_value) f_30;
    u8 f_2c[12];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002601f4, f_30) == 0x0, "R4uFrame_002601f4.f_30");
_Static_assert(offsetof(R4uFrame_002601f4, f_2c) == 0x4, "R4uFrame_002601f4.f_2c");
#endif

typedef void (*R4uVfn_002601f4_1)(void *, void *, u32, u32);

struct R4uVt_002601f4_ptr {
    u8 pad_0[208];
    GT_FNPTR32(R4uVfn_002601f4_1) f_d0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002601f4_ptr, f_d0) == 0xd0, "R4uVt_002601f4_ptr.f_d0");
#endif

struct R4uFrame_002602c8 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_002602c8, f_20) == 0x0, "R4uFrame_002602c8.f_20");

struct R4uFrame_00260340 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00260340, f_20) == 0x0, "R4uFrame_00260340.f_20");

struct R4uObj_00258b28_ptr {
    u8 pad_0[16];
    u32 f_10;
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00258b28_ptr, f_10) == 0x10, "R4uObj_00258b28_ptr.f_10");
_Static_assert(offsetof(R4uObj_00258b28_ptr, f_14) == 0x14, "R4uObj_00258b28_ptr.f_14");
#endif

struct R4uObj_00258b28_tmp2 {
    u8 pad_0[20];
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00258b28_tmp2, f_14) == 0x14, "R4uObj_00258b28_tmp2.f_14");
#endif

struct R4uObj_00258ca8_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00258ca8_object, f_0) == 0x0, "R4uObj_00258ca8_object.f_0");
#endif

struct R4uObj_002593c4_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002593c4_object, f_0) == 0x0, "R4uObj_002593c4_object.f_0");
#endif

struct R4uObj_00259454_value {
    u8 pad_0[12];
    GT_PTR32(R4uObjNest_00259454_1) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259454_value, f_c) == 0xc, "R4uObj_00259454_value.f_c");
#endif

struct R4uObjNest_00259454_1 {
    u8 pad_0[4];
    u32 f_4;
};

_Static_assert(offsetof(R4uObjNest_00259454_1, f_4) == 0x4, "R4uObjNest_00259454_1.f_4");

struct R4uObj_00259460_value {
    u8 pad_0[16];
    GT_PTR32(R4uObj_00259460_tmp) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259460_value, f_10) == 0x10, "R4uObj_00259460_value.f_10");
#endif

struct R4uObj_00259460_tmp {
    u8 pad_0[4];
    s32 f_4;
};

_Static_assert(offsetof(R4uObj_00259460_tmp, f_4) == 0x4, "R4uObj_00259460_tmp.f_4");

struct R4uObj_002594a0_value {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002594a0_value, f_10) == 0x10, "R4uObj_002594a0_value.f_10");
#endif

struct R4uObj_002594f4_value {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObj_002594f4_value, f_c) == 0xc, "R4uObj_002594f4_value.f_c");

struct R4uObj_00259544_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259544_object, f_0) == 0x0, "R4uObj_00259544_object.f_0");
_Static_assert(offsetof(R4uObj_00259544_object, f_10) == 0x10, "R4uObj_00259544_object.f_10");
#endif

struct R4uObj_002595a0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    u32 f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002595a0_object, f_0) == 0x0, "R4uObj_002595a0_object.f_0");
_Static_assert(offsetof(R4uObj_002595a0_object, f_10) == 0x10, "R4uObj_002595a0_object.f_10");
#endif

struct R4uObj_002595ec_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    u32 f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002595ec_object, f_0) == 0x0, "R4uObj_002595ec_object.f_0");
_Static_assert(offsetof(R4uObj_002595ec_object, f_10) == 0x10, "R4uObj_002595ec_object.f_10");
#endif

struct R4uObj_00259638_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259638_object, f_0) == 0x0, "R4uObj_00259638_object.f_0");
_Static_assert(offsetof(R4uObj_00259638_object, f_10) == 0x10, "R4uObj_00259638_object.f_10");
#endif

struct R4uObj_00259684_object {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    GT_PTR32(void) f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259684_object, f_0) == 0x0, "R4uObj_00259684_object.f_0");
_Static_assert(offsetof(R4uObj_00259684_object, f_10) == 0x10, "R4uObj_00259684_object.f_10");
#endif

struct R4uObj_002596d0_value {
    u8 pad_0[16];
    union {
        u32 f_10;
        GT_PTR32(void) f_10_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002596d0_value, f_10) == 0x10, "R4uObj_002596d0_value.f_10");
#endif

struct R4uObj_00259750_object {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
    u32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259750_object, f_0) == 0x0, "R4uObj_00259750_object.f_0");
_Static_assert(offsetof(R4uObj_00259750_object, f_18) == 0x18, "R4uObj_00259750_object.f_18");
_Static_assert(offsetof(R4uObj_00259750_object, f_1c) == 0x1c, "R4uObj_00259750_object.f_1c");
#endif

struct R4uObj_002597f0_value2 {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_002597f0_value2, f_18) == 0x18, "R4uObj_002597f0_value2.f_18");
_Static_assert(offsetof(R4uObj_002597f0_value2, f_1c) == 0x1c, "R4uObj_002597f0_value2.f_1c");

struct R4uObj_002597f0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
    u32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002597f0_object, f_0) == 0x0, "R4uObj_002597f0_object.f_0");
_Static_assert(offsetof(R4uObj_002597f0_object, f_18) == 0x18, "R4uObj_002597f0_object.f_18");
_Static_assert(offsetof(R4uObj_002597f0_object, f_1c) == 0x1c, "R4uObj_002597f0_object.f_1c");
#endif

struct R4uObj_0025983c_value2 {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025983c_value2, f_18) == 0x18, "R4uObj_0025983c_value2.f_18");
_Static_assert(offsetof(R4uObj_0025983c_value2, f_1c) == 0x1c, "R4uObj_0025983c_value2.f_1c");

struct R4uObj_0025983c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    u32 f_18;
    u32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025983c_object, f_0) == 0x0, "R4uObj_0025983c_object.f_0");
_Static_assert(offsetof(R4uObj_0025983c_object, f_18) == 0x18, "R4uObj_0025983c_object.f_18");
_Static_assert(offsetof(R4uObj_0025983c_object, f_1c) == 0x1c, "R4uObj_0025983c_object.f_1c");
#endif

struct R4uObj_00259888_value2 {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_00259888_value2, f_18) == 0x18, "R4uObj_00259888_value2.f_18");
_Static_assert(offsetof(R4uObj_00259888_value2, f_1c) == 0x1c, "R4uObj_00259888_value2.f_1c");

struct R4uObj_002598d4_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_002598d4_value, f_18) == 0x18, "R4uObj_002598d4_value.f_18");
_Static_assert(offsetof(R4uObj_002598d4_value, f_1c) == 0x1c, "R4uObj_002598d4_value.f_1c");

struct R4uObj_002598f4_value {
    u8 pad_0[24];
    s32 f_18;
    s32 f_1c;
};

_Static_assert(offsetof(R4uObj_002598f4_value, f_18) == 0x18, "R4uObj_002598f4_value.f_18");
_Static_assert(offsetof(R4uObj_002598f4_value, f_1c) == 0x1c, "R4uObj_002598f4_value.f_1c");

struct R4uObj_00259950_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_00259950_value, f_18) == 0x18, "R4uObj_00259950_value.f_18");
_Static_assert(offsetof(R4uObj_00259950_value, f_1c) == 0x1c, "R4uObj_00259950_value.f_1c");

struct R4uObj_002599d4_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_002599d4_value, f_18) == 0x18, "R4uObj_002599d4_value.f_18");
_Static_assert(offsetof(R4uObj_002599d4_value, f_1c) == 0x1c, "R4uObj_002599d4_value.f_1c");

struct R4uObj_00259bf0_object2 {
    GT_PTR32(R4uObj_00259bf0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259bf0_object2, f_0) == 0x0, "R4uObj_00259bf0_object2.f_0");
#endif

struct R4uObj_00259bf0_value {
    u8 pad_0[24];
    u64 f_18;
};

_Static_assert(offsetof(R4uObj_00259bf0_value, f_18) == 0x18, "R4uObj_00259bf0_value.f_18");

struct R4uObj_00259bf0_ptr {
    GT_PTR32(R4uVt_00259bf0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259bf0_ptr, f_0) == 0x0, "R4uObj_00259bf0_ptr.f_0");
#endif

struct R4uObj_00259d38_object4 {
    GT_PTR32(R4uObj_00259d38_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259d38_object4, f_0) == 0x0, "R4uObj_00259d38_object4.f_0");
#endif

struct R4uObj_00259d38_ptr {
    GT_PTR32(R4uVt_00259d38_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259d38_ptr, f_0) == 0x0, "R4uObj_00259d38_ptr.f_0");
#endif

struct R4uObj_00259f58_object3 {
    GT_PTR32(R4uObj_00259f58_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259f58_object3, f_0) == 0x0, "R4uObj_00259f58_object3.f_0");
#endif

struct R4uObj_00259f58_ptr {
    GT_PTR32(R4uVt_00259f58_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00259f58_ptr, f_0) == 0x0, "R4uObj_00259f58_ptr.f_0");
#endif

struct R4uObj_00259fd0_value2 {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_00259fd0_value2, f_18) == 0x18, "R4uObj_00259fd0_value2.f_18");
_Static_assert(offsetof(R4uObj_00259fd0_value2, f_1c) == 0x1c, "R4uObj_00259fd0_value2.f_1c");

struct R4uObj_0025a164_object4 {
    GT_PTR32(R4uObj_0025a164_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a164_object4, f_0) == 0x0, "R4uObj_0025a164_object4.f_0");
#endif

struct R4uObj_0025a164_ptr {
    GT_PTR32(R4uVt_0025a164_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a164_ptr, f_0) == 0x0, "R4uObj_0025a164_ptr.f_0");
#endif

struct R4uObj_0025a1fc_object4 {
    GT_PTR32(R4uObj_0025a1fc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a1fc_object4, f_0) == 0x0, "R4uObj_0025a1fc_object4.f_0");
#endif

struct R4uObj_0025a1fc_ptr {
    GT_PTR32(R4uVt_0025a1fc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a1fc_ptr, f_0) == 0x0, "R4uObj_0025a1fc_ptr.f_0");
#endif

struct R4uObj_0025a294_object4 {
    GT_PTR32(R4uObj_0025a294_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a294_object4, f_0) == 0x0, "R4uObj_0025a294_object4.f_0");
#endif

struct R4uObj_0025a294_ptr {
    GT_PTR32(R4uVt_0025a294_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a294_ptr, f_0) == 0x0, "R4uObj_0025a294_ptr.f_0");
#endif

struct R4uObj_0025a338_object4 {
    GT_PTR32(R4uObj_0025a338_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a338_object4, f_0) == 0x0, "R4uObj_0025a338_object4.f_0");
#endif

struct R4uObj_0025a338_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025a338_value, f_18) == 0x18, "R4uObj_0025a338_value.f_18");
_Static_assert(offsetof(R4uObj_0025a338_value, f_1c) == 0x1c, "R4uObj_0025a338_value.f_1c");

struct R4uObj_0025a338_ptr {
    GT_PTR32(R4uVt_0025a338_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a338_ptr, f_0) == 0x0, "R4uObj_0025a338_ptr.f_0");
#endif

struct R4uObj_0025a40c_object4 {
    GT_PTR32(R4uObj_0025a40c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a40c_object4, f_0) == 0x0, "R4uObj_0025a40c_object4.f_0");
#endif

struct R4uObj_0025a40c_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025a40c_value, f_18) == 0x18, "R4uObj_0025a40c_value.f_18");
_Static_assert(offsetof(R4uObj_0025a40c_value, f_1c) == 0x1c, "R4uObj_0025a40c_value.f_1c");

struct R4uObj_0025a40c_ptr {
    GT_PTR32(R4uVt_0025a40c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a40c_ptr, f_0) == 0x0, "R4uObj_0025a40c_ptr.f_0");
#endif

struct R4uObj_0025a4e0_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025a4e0_value, f_18) == 0x18, "R4uObj_0025a4e0_value.f_18");
_Static_assert(offsetof(R4uObj_0025a4e0_value, f_1c) == 0x1c, "R4uObj_0025a4e0_value.f_1c");

struct R4uObj_0025a4e0_object4 {
    GT_PTR32(R4uObj_0025a4e0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a4e0_object4, f_0) == 0x0, "R4uObj_0025a4e0_object4.f_0");
#endif

struct R4uObj_0025a4e0_ptr {
    GT_PTR32(R4uVt_0025a4e0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a4e0_ptr, f_0) == 0x0, "R4uObj_0025a4e0_ptr.f_0");
#endif

struct R4uObj_0025a680_object4 {
    GT_PTR32(R4uObj_0025a680_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a680_object4, f_0) == 0x0, "R4uObj_0025a680_object4.f_0");
#endif

struct R4uObj_0025a680_value {
    u8 pad_0[24];
    s64 f_18;
};

_Static_assert(offsetof(R4uObj_0025a680_value, f_18) == 0x18, "R4uObj_0025a680_value.f_18");

struct R4uObj_0025a680_ptr {
    GT_PTR32(R4uVt_0025a680_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a680_ptr, f_0) == 0x0, "R4uObj_0025a680_ptr.f_0");
#endif

struct R4uObj_0025a71c_object4 {
    GT_PTR32(R4uObj_0025a71c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a71c_object4, f_0) == 0x0, "R4uObj_0025a71c_object4.f_0");
#endif

struct R4uObj_0025a71c_value {
    u8 pad_0[24];
    s64 f_18;
};

_Static_assert(offsetof(R4uObj_0025a71c_value, f_18) == 0x18, "R4uObj_0025a71c_value.f_18");

struct R4uObj_0025a71c_ptr {
    GT_PTR32(R4uVt_0025a71c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a71c_ptr, f_0) == 0x0, "R4uObj_0025a71c_ptr.f_0");
#endif

struct R4uObj_0025a7bc_object4 {
    GT_PTR32(R4uObj_0025a7bc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a7bc_object4, f_0) == 0x0, "R4uObj_0025a7bc_object4.f_0");
#endif

struct R4uObj_0025a7bc_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025a7bc_value, f_18) == 0x18, "R4uObj_0025a7bc_value.f_18");
_Static_assert(offsetof(R4uObj_0025a7bc_value, f_1c) == 0x1c, "R4uObj_0025a7bc_value.f_1c");

struct R4uObj_0025a7bc_ptr {
    GT_PTR32(R4uVt_0025a7bc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a7bc_ptr, f_0) == 0x0, "R4uObj_0025a7bc_ptr.f_0");
#endif

struct R4uObj_0025a86c_object4 {
    GT_PTR32(R4uObj_0025a86c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a86c_object4, f_0) == 0x0, "R4uObj_0025a86c_object4.f_0");
#endif

struct R4uObj_0025a86c_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025a86c_value, f_18) == 0x18, "R4uObj_0025a86c_value.f_18");
_Static_assert(offsetof(R4uObj_0025a86c_value, f_1c) == 0x1c, "R4uObj_0025a86c_value.f_1c");

struct R4uObj_0025a86c_ptr {
    GT_PTR32(R4uVt_0025a86c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a86c_ptr, f_0) == 0x0, "R4uObj_0025a86c_ptr.f_0");
#endif

struct R4uObj_0025a91c_object4 {
    GT_PTR32(R4uObj_0025a91c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a91c_object4, f_0) == 0x0, "R4uObj_0025a91c_object4.f_0");
#endif

struct R4uObj_0025a91c_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025a91c_value, f_18) == 0x18, "R4uObj_0025a91c_value.f_18");
_Static_assert(offsetof(R4uObj_0025a91c_value, f_1c) == 0x1c, "R4uObj_0025a91c_value.f_1c");

struct R4uObj_0025a91c_ptr {
    GT_PTR32(R4uVt_0025a91c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a91c_ptr, f_0) == 0x0, "R4uObj_0025a91c_ptr.f_0");
#endif

struct R4uObj_0025a9cc_object4 {
    GT_PTR32(R4uObj_0025a9cc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a9cc_object4, f_0) == 0x0, "R4uObj_0025a9cc_object4.f_0");
#endif

struct R4uObj_0025a9cc_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025a9cc_value, f_18) == 0x18, "R4uObj_0025a9cc_value.f_18");
_Static_assert(offsetof(R4uObj_0025a9cc_value, f_1c) == 0x1c, "R4uObj_0025a9cc_value.f_1c");

struct R4uObj_0025a9cc_ptr {
    GT_PTR32(R4uVt_0025a9cc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025a9cc_ptr, f_0) == 0x0, "R4uObj_0025a9cc_ptr.f_0");
#endif

struct R4uObj_0025aa7c_value {
    u8 pad_0[24];
    s32 f_18;
    s32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025aa7c_value, f_18) == 0x18, "R4uObj_0025aa7c_value.f_18");
_Static_assert(offsetof(R4uObj_0025aa7c_value, f_1c) == 0x1c, "R4uObj_0025aa7c_value.f_1c");

struct R4uObj_0025aacc_value {
    u8 pad_0[24];
    s32 f_18;
    s32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025aacc_value, f_18) == 0x18, "R4uObj_0025aacc_value.f_18");
_Static_assert(offsetof(R4uObj_0025aacc_value, f_1c) == 0x1c, "R4uObj_0025aacc_value.f_1c");

struct R4uObj_0025ab24_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025ab24_value, f_18) == 0x18, "R4uObj_0025ab24_value.f_18");
_Static_assert(offsetof(R4uObj_0025ab24_value, f_1c) == 0x1c, "R4uObj_0025ab24_value.f_1c");

struct R4uObj_0025ab6c_value {
    u8 pad_0[24];
    u32 f_18;
    union {
        s32 f_1c;
        u32 f_1c_u32;
    };
};

_Static_assert(offsetof(R4uObj_0025ab6c_value, f_18) == 0x18, "R4uObj_0025ab6c_value.f_18");
_Static_assert(offsetof(R4uObj_0025ab6c_value, f_1c) == 0x1c, "R4uObj_0025ab6c_value.f_1c");

struct R4uObj_0025abcc_value {
    u8 pad_0[24];
    u32 f_18;
    union {
        s32 f_1c;
        u32 f_1c_u32;
    };
};

_Static_assert(offsetof(R4uObj_0025abcc_value, f_18) == 0x18, "R4uObj_0025abcc_value.f_18");
_Static_assert(offsetof(R4uObj_0025abcc_value, f_1c) == 0x1c, "R4uObj_0025abcc_value.f_1c");

struct R4uObj_0025ac30_value {
    u8 pad_0[24];
    u32 f_18;
    union {
        s32 f_1c;
        u32 f_1c_u32;
    };
};

_Static_assert(offsetof(R4uObj_0025ac30_value, f_18) == 0x18, "R4uObj_0025ac30_value.f_18");
_Static_assert(offsetof(R4uObj_0025ac30_value, f_1c) == 0x1c, "R4uObj_0025ac30_value.f_1c");

struct R4uObj_0025ac90_value {
    u8 pad_0[24];
    u32 f_18;
    union {
        s32 f_1c;
        u32 f_1c_u32;
    };
};

_Static_assert(offsetof(R4uObj_0025ac90_value, f_18) == 0x18, "R4uObj_0025ac90_value.f_18");
_Static_assert(offsetof(R4uObj_0025ac90_value, f_1c) == 0x1c, "R4uObj_0025ac90_value.f_1c");

struct R4uObj_0025acf4_object4 {
    GT_PTR32(R4uObj_0025acf4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025acf4_object4, f_0) == 0x0, "R4uObj_0025acf4_object4.f_0");
#endif

struct R4uObj_0025acf4_ptr {
    GT_PTR32(R4uVt_0025acf4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025acf4_ptr, f_0) == 0x0, "R4uObj_0025acf4_ptr.f_0");
#endif

struct R4uObj_0025ad84_object4 {
    GT_PTR32(R4uObj_0025ad84_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ad84_object4, f_0) == 0x0, "R4uObj_0025ad84_object4.f_0");
#endif

struct R4uObj_0025ad84_ptr {
    GT_PTR32(R4uVt_0025ad84_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ad84_ptr, f_0) == 0x0, "R4uObj_0025ad84_ptr.f_0");
#endif

struct R4uObj_0025ae14_object4 {
    GT_PTR32(R4uObj_0025ae14_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ae14_object4, f_0) == 0x0, "R4uObj_0025ae14_object4.f_0");
#endif

struct R4uObj_0025ae14_ptr {
    GT_PTR32(R4uVt_0025ae14_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ae14_ptr, f_0) == 0x0, "R4uObj_0025ae14_ptr.f_0");
#endif

struct R4uObj_0025aea4_object4 {
    GT_PTR32(R4uObj_0025aea4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025aea4_object4, f_0) == 0x0, "R4uObj_0025aea4_object4.f_0");
#endif

struct R4uObj_0025aea4_ptr {
    GT_PTR32(R4uVt_0025aea4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025aea4_ptr, f_0) == 0x0, "R4uObj_0025aea4_ptr.f_0");
#endif

struct R4uObj_0025af7c_object4 {
    GT_PTR32(R4uObj_0025af7c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025af7c_object4, f_0) == 0x0, "R4uObj_0025af7c_object4.f_0");
#endif

struct R4uObj_0025af7c_ptr {
    GT_PTR32(R4uVt_0025af7c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025af7c_ptr, f_0) == 0x0, "R4uObj_0025af7c_ptr.f_0");
#endif

struct R4uObj_0025b054_value {
    u8 pad_0[24];
    u32 f_18;
    u32 f_1c;
};

_Static_assert(offsetof(R4uObj_0025b054_value, f_18) == 0x18, "R4uObj_0025b054_value.f_18");
_Static_assert(offsetof(R4uObj_0025b054_value, f_1c) == 0x1c, "R4uObj_0025b054_value.f_1c");

struct R4uObj_0025b0a4_object {
    GT_PTR32(R4uVt_0025b0a4_object) f_0;
    u8 pad_4[52];
    s32 f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b0a4_object, f_0) == 0x0, "R4uObj_0025b0a4_object.f_0");
_Static_assert(offsetof(R4uObj_0025b0a4_object, f_38) == 0x38, "R4uObj_0025b0a4_object.f_38");
#endif

struct R4uObj_0025b0a4_ptr5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b0a4_ptr5, f_0) == 0x0, "R4uObj_0025b0a4_ptr5.f_0");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr5, f_4) == 0x4, "R4uObj_0025b0a4_ptr5.f_4");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr5, f_8) == 0x8, "R4uObj_0025b0a4_ptr5.f_8");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr5, f_c) == 0xc, "R4uObj_0025b0a4_ptr5.f_c");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr5, f_14) == 0x14, "R4uObj_0025b0a4_ptr5.f_14");
#endif

struct R4uObj_0025b0a4_ptr8 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(R4uObj_0025b0a4_ptr8) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b0a4_ptr8, f_0) == 0x0, "R4uObj_0025b0a4_ptr8.f_0");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr8, f_4) == 0x4, "R4uObj_0025b0a4_ptr8.f_4");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr8, f_8) == 0x8, "R4uObj_0025b0a4_ptr8.f_8");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr8, f_c) == 0xc, "R4uObj_0025b0a4_ptr8.f_c");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr8, f_10) == 0x10, "R4uObj_0025b0a4_ptr8.f_10");
_Static_assert(offsetof(R4uObj_0025b0a4_ptr8, f_14) == 0x14, "R4uObj_0025b0a4_ptr8.f_14");
#endif

struct R4uObjNest_0025b0a4_1 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_0025b0a4_1, f_0) == 0x0, "R4uObjNest_0025b0a4_1.f_0");

struct R4uObj_0025b2f0_object2 {
    GT_PTR32(R4uVt_0025b2f0_object2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b2f0_object2, f_0) == 0x0, "R4uObj_0025b2f0_object2.f_0");
#endif

struct R4uObj_0025b4c0_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025b4c0_value, f_14) == 0x14, "R4uObj_0025b4c0_value.f_14");

struct R4uObj_0025b51c_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025b51c_value, f_14) == 0x14, "R4uObj_0025b51c_value.f_14");

struct R4uObj_0025b570_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025b570_value, f_14) == 0x14, "R4uObj_0025b570_value.f_14");

struct R4uObj_0025b5a0_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025b5a0_value, f_14) == 0x14, "R4uObj_0025b5a0_value.f_14");

struct R4uObj_0025b5e4_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025b5e4_value, f_14) == 0x14, "R4uObj_0025b5e4_value.f_14");

struct R4uObj_0025b7ac_object2 {
    GT_PTR32(R4uObj_0025b7ac_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b7ac_object2, f_0) == 0x0, "R4uObj_0025b7ac_object2.f_0");
#endif

struct R4uObj_0025b7ac_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025b7ac_value, f_14) == 0x14, "R4uObj_0025b7ac_value.f_14");

struct R4uObj_0025b7ac_ptr {
    GT_PTR32(R4uVt_0025b7ac_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b7ac_ptr, f_0) == 0x0, "R4uObj_0025b7ac_ptr.f_0");
#endif

struct R4uObj_0025b8f0_object4 {
    GT_PTR32(R4uObj_0025b8f0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b8f0_object4, f_0) == 0x0, "R4uObj_0025b8f0_object4.f_0");
#endif

struct R4uObj_0025b8f0_ptr {
    GT_PTR32(R4uVt_0025b8f0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025b8f0_ptr, f_0) == 0x0, "R4uObj_0025b8f0_ptr.f_0");
#endif

struct R4uObj_0025baec_object3 {
    GT_PTR32(R4uObj_0025baec_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025baec_object3, f_0) == 0x0, "R4uObj_0025baec_object3.f_0");
#endif

struct R4uObj_0025baec_ptr {
    GT_PTR32(R4uVt_0025baec_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025baec_ptr, f_0) == 0x0, "R4uObj_0025baec_ptr.f_0");
#endif

struct R4uObj_0025bb60_value2 {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025bb60_value2, f_14) == 0x14, "R4uObj_0025bb60_value2.f_14");

struct R4uObj_0025bce8_object4 {
    GT_PTR32(R4uObj_0025bce8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bce8_object4, f_0) == 0x0, "R4uObj_0025bce8_object4.f_0");
#endif

struct R4uObj_0025bce8_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025bce8_value, f_14) == 0x14, "R4uObj_0025bce8_value.f_14");

struct R4uObj_0025bce8_ptr {
    GT_PTR32(R4uVt_0025bce8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bce8_ptr, f_0) == 0x0, "R4uObj_0025bce8_ptr.f_0");
#endif

struct R4uObj_0025bd68_object4 {
    GT_PTR32(R4uObj_0025bd68_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bd68_object4, f_0) == 0x0, "R4uObj_0025bd68_object4.f_0");
#endif

struct R4uObj_0025bd68_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025bd68_value, f_14) == 0x14, "R4uObj_0025bd68_value.f_14");

struct R4uObj_0025bd68_ptr {
    GT_PTR32(R4uVt_0025bd68_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bd68_ptr, f_0) == 0x0, "R4uObj_0025bd68_ptr.f_0");
#endif

struct R4uObj_0025bde8_object4 {
    GT_PTR32(R4uObj_0025bde8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bde8_object4, f_0) == 0x0, "R4uObj_0025bde8_object4.f_0");
#endif

struct R4uObj_0025bde8_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025bde8_value, f_14) == 0x14, "R4uObj_0025bde8_value.f_14");

struct R4uObj_0025bde8_ptr {
    GT_PTR32(R4uVt_0025bde8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bde8_ptr, f_0) == 0x0, "R4uObj_0025bde8_ptr.f_0");
#endif

struct R4uObj_0025be6c_object4 {
    GT_PTR32(R4uObj_0025be6c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025be6c_object4, f_0) == 0x0, "R4uObj_0025be6c_object4.f_0");
#endif

struct R4uObj_0025be6c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025be6c_value, f_14) == 0x14, "R4uObj_0025be6c_value.f_14");

struct R4uObj_0025be6c_ptr {
    GT_PTR32(R4uVt_0025be6c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025be6c_ptr, f_0) == 0x0, "R4uObj_0025be6c_ptr.f_0");
#endif

struct R4uObj_0025bf2c_object4 {
    GT_PTR32(R4uObj_0025bf2c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bf2c_object4, f_0) == 0x0, "R4uObj_0025bf2c_object4.f_0");
#endif

struct R4uObj_0025bf2c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025bf2c_value, f_14) == 0x14, "R4uObj_0025bf2c_value.f_14");

struct R4uObj_0025bf2c_ptr {
    GT_PTR32(R4uVt_0025bf2c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bf2c_ptr, f_0) == 0x0, "R4uObj_0025bf2c_ptr.f_0");
#endif

struct R4uObj_0025bfe8_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025bfe8_value, f_14) == 0x14, "R4uObj_0025bfe8_value.f_14");

struct R4uObj_0025bfe8_object4 {
    GT_PTR32(R4uObj_0025bfe8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bfe8_object4, f_0) == 0x0, "R4uObj_0025bfe8_object4.f_0");
#endif

struct R4uObj_0025bfe8_ptr {
    GT_PTR32(R4uVt_0025bfe8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025bfe8_ptr, f_0) == 0x0, "R4uObj_0025bfe8_ptr.f_0");
#endif

struct R4uObj_0025c0e4_object4 {
    GT_PTR32(R4uObj_0025c0e4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c0e4_object4, f_0) == 0x0, "R4uObj_0025c0e4_object4.f_0");
#endif

struct R4uObj_0025c0e4_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c0e4_value, f_14) == 0x14, "R4uObj_0025c0e4_value.f_14");

struct R4uObj_0025c0e4_ptr {
    GT_PTR32(R4uVt_0025c0e4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c0e4_ptr, f_0) == 0x0, "R4uObj_0025c0e4_ptr.f_0");
#endif

struct R4uObj_0025c168_object4 {
    GT_PTR32(R4uObj_0025c168_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c168_object4, f_0) == 0x0, "R4uObj_0025c168_object4.f_0");
#endif

struct R4uObj_0025c168_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c168_value, f_14) == 0x14, "R4uObj_0025c168_value.f_14");

struct R4uObj_0025c168_ptr {
    GT_PTR32(R4uVt_0025c168_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c168_ptr, f_0) == 0x0, "R4uObj_0025c168_ptr.f_0");
#endif

struct R4uObj_0025c1ec_object4 {
    GT_PTR32(R4uObj_0025c1ec_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c1ec_object4, f_0) == 0x0, "R4uObj_0025c1ec_object4.f_0");
#endif

struct R4uObj_0025c1ec_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c1ec_value, f_14) == 0x14, "R4uObj_0025c1ec_value.f_14");

struct R4uObj_0025c1ec_ptr {
    GT_PTR32(R4uVt_0025c1ec_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c1ec_ptr, f_0) == 0x0, "R4uObj_0025c1ec_ptr.f_0");
#endif

struct R4uObj_0025c26c_object4 {
    GT_PTR32(R4uObj_0025c26c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c26c_object4, f_0) == 0x0, "R4uObj_0025c26c_object4.f_0");
#endif

struct R4uObj_0025c26c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c26c_value, f_14) == 0x14, "R4uObj_0025c26c_value.f_14");

struct R4uObj_0025c26c_ptr {
    GT_PTR32(R4uVt_0025c26c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c26c_ptr, f_0) == 0x0, "R4uObj_0025c26c_ptr.f_0");
#endif

struct R4uObj_0025c2f0_object4 {
    GT_PTR32(R4uObj_0025c2f0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c2f0_object4, f_0) == 0x0, "R4uObj_0025c2f0_object4.f_0");
#endif

struct R4uObj_0025c2f0_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c2f0_value, f_14) == 0x14, "R4uObj_0025c2f0_value.f_14");

struct R4uObj_0025c2f0_ptr {
    GT_PTR32(R4uVt_0025c2f0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c2f0_ptr, f_0) == 0x0, "R4uObj_0025c2f0_ptr.f_0");
#endif

struct R4uObj_0025c370_object4 {
    GT_PTR32(R4uObj_0025c370_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c370_object4, f_0) == 0x0, "R4uObj_0025c370_object4.f_0");
#endif

struct R4uObj_0025c370_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c370_value, f_14) == 0x14, "R4uObj_0025c370_value.f_14");

struct R4uObj_0025c370_ptr {
    GT_PTR32(R4uVt_0025c370_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c370_ptr, f_0) == 0x0, "R4uObj_0025c370_ptr.f_0");
#endif

struct R4uObj_0025c3f4_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c3f4_value, f_14) == 0x14, "R4uObj_0025c3f4_value.f_14");

struct R4uObj_0025c43c_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c43c_value, f_14) == 0x14, "R4uObj_0025c43c_value.f_14");

struct R4uObj_0025c484_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c484_value, f_14) == 0x14, "R4uObj_0025c484_value.f_14");

struct R4uObj_0025c4cc_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c4cc_value, f_14) == 0x14, "R4uObj_0025c4cc_value.f_14");

struct R4uObj_0025c520_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c520_value, f_14) == 0x14, "R4uObj_0025c520_value.f_14");

struct R4uObj_0025c574_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c574_value, f_14) == 0x14, "R4uObj_0025c574_value.f_14");

struct R4uObj_0025c5c8_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c5c8_value, f_14) == 0x14, "R4uObj_0025c5c8_value.f_14");

struct R4uObj_0025c61c_object4 {
    GT_PTR32(R4uObj_0025c61c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c61c_object4, f_0) == 0x0, "R4uObj_0025c61c_object4.f_0");
#endif

struct R4uObj_0025c61c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c61c_value, f_14) == 0x14, "R4uObj_0025c61c_value.f_14");

struct R4uObj_0025c61c_ptr {
    GT_PTR32(R4uVt_0025c61c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c61c_ptr, f_0) == 0x0, "R4uObj_0025c61c_ptr.f_0");
#endif

struct R4uObj_0025c69c_object4 {
    GT_PTR32(R4uObj_0025c69c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c69c_object4, f_0) == 0x0, "R4uObj_0025c69c_object4.f_0");
#endif

struct R4uObj_0025c69c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c69c_value, f_14) == 0x14, "R4uObj_0025c69c_value.f_14");

struct R4uObj_0025c69c_ptr {
    GT_PTR32(R4uVt_0025c69c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c69c_ptr, f_0) == 0x0, "R4uObj_0025c69c_ptr.f_0");
#endif

struct R4uObj_0025c71c_object4 {
    GT_PTR32(R4uObj_0025c71c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c71c_object4, f_0) == 0x0, "R4uObj_0025c71c_object4.f_0");
#endif

struct R4uObj_0025c71c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c71c_value, f_14) == 0x14, "R4uObj_0025c71c_value.f_14");

struct R4uObj_0025c71c_ptr {
    GT_PTR32(R4uVt_0025c71c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c71c_ptr, f_0) == 0x0, "R4uObj_0025c71c_ptr.f_0");
#endif

struct R4uObj_0025c79c_object4 {
    GT_PTR32(R4uObj_0025c79c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c79c_object4, f_0) == 0x0, "R4uObj_0025c79c_object4.f_0");
#endif

struct R4uObj_0025c79c_value {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c79c_value, f_14) == 0x14, "R4uObj_0025c79c_value.f_14");

struct R4uObj_0025c79c_ptr {
    GT_PTR32(R4uVt_0025c79c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c79c_ptr, f_0) == 0x0, "R4uObj_0025c79c_ptr.f_0");
#endif

struct R4uObj_0025c81c_object4 {
    GT_PTR32(R4uObj_0025c81c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c81c_object4, f_0) == 0x0, "R4uObj_0025c81c_object4.f_0");
#endif

struct R4uObj_0025c81c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c81c_value, f_14) == 0x14, "R4uObj_0025c81c_value.f_14");

struct R4uObj_0025c81c_ptr {
    GT_PTR32(R4uVt_0025c81c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c81c_ptr, f_0) == 0x0, "R4uObj_0025c81c_ptr.f_0");
#endif

struct R4uObj_0025c89c_value {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025c89c_value, f_14) == 0x14, "R4uObj_0025c89c_value.f_14");

struct R4uObj_0025c8e4_object {
    GT_PTR32(R4uVt_0025c8e4_object) f_0;
    u8 pad_4[52];
    s32 f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c8e4_object, f_0) == 0x0, "R4uObj_0025c8e4_object.f_0");
_Static_assert(offsetof(R4uObj_0025c8e4_object, f_38) == 0x38, "R4uObj_0025c8e4_object.f_38");
#endif

struct R4uObj_0025c8e4_ptr5 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(void) f_c;
    u8 pad_10[4];
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c8e4_ptr5, f_0) == 0x0, "R4uObj_0025c8e4_ptr5.f_0");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr5, f_4) == 0x4, "R4uObj_0025c8e4_ptr5.f_4");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr5, f_8) == 0x8, "R4uObj_0025c8e4_ptr5.f_8");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr5, f_c) == 0xc, "R4uObj_0025c8e4_ptr5.f_c");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr5, f_14) == 0x14, "R4uObj_0025c8e4_ptr5.f_14");
#endif

struct R4uObj_0025c8e4_ptr8 {
    GT_PTR32(void) f_0;
    GT_PTR32(void) f_4;
    GT_PTR32(void) f_8;
    GT_PTR32(R4uObj_0025c8e4_ptr8) f_c;
    GT_PTR32(void) f_10;
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025c8e4_ptr8, f_0) == 0x0, "R4uObj_0025c8e4_ptr8.f_0");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr8, f_4) == 0x4, "R4uObj_0025c8e4_ptr8.f_4");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr8, f_8) == 0x8, "R4uObj_0025c8e4_ptr8.f_8");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr8, f_c) == 0xc, "R4uObj_0025c8e4_ptr8.f_c");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr8, f_10) == 0x10, "R4uObj_0025c8e4_ptr8.f_10");
_Static_assert(offsetof(R4uObj_0025c8e4_ptr8, f_14) == 0x14, "R4uObj_0025c8e4_ptr8.f_14");
#endif

struct R4uObjNest_0025c8e4_1 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_0025c8e4_1, f_0) == 0x0, "R4uObjNest_0025c8e4_1.f_0");

struct R4uObj_0025ca90_value2 {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObj_0025ca90_value2, f_14) == 0x14, "R4uObj_0025ca90_value2.f_14");

struct R4uObj_0025cb2c_object2 {
    GT_PTR32(R4uVt_0025cb2c_object2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025cb2c_object2, f_0) == 0x0, "R4uObj_0025cb2c_object2.f_0");
#endif

struct R4uObj_0025ce10_object {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    union {
        u32 f_18;
        GT_PTR32(void) f_18_ptr;
    };
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ce10_object, f_0) == 0x0, "R4uObj_0025ce10_object.f_0");
_Static_assert(offsetof(R4uObj_0025ce10_object, f_18) == 0x18, "R4uObj_0025ce10_object.f_18");
_Static_assert(offsetof(R4uObj_0025ce10_object, f_1c) == 0x1c, "R4uObj_0025ce10_object.f_1c");
#endif

struct R4uObj_0025ce5c_value {
    u8 pad_0[24];
    GT_PTR32(void) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025ce5c_value, f_18) == 0x18, "R4uObj_0025ce5c_value.f_18");
_Static_assert(offsetof(R4uObj_0025ce5c_value, f_1c) == 0x1c, "R4uObj_0025ce5c_value.f_1c");
#endif

struct R4uObj_0025d240_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025d240_object, f_0) == 0x0, "R4uObj_0025d240_object.f_0");
#endif

struct R4uObj_0025d280_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025d280_object, f_0) == 0x0, "R4uObj_0025d280_object.f_0");
#endif

struct R4uObj_0025d2c0_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025d2c0_object, f_0) == 0x0, "R4uObj_0025d2c0_object.f_0");
#endif

struct R4uObj_0025d52c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[20];
    union {
        u32 f_18;
        GT_PTR32(void) f_18_ptr;
    };
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025d52c_object, f_0) == 0x0, "R4uObj_0025d52c_object.f_0");
_Static_assert(offsetof(R4uObj_0025d52c_object, f_18) == 0x18, "R4uObj_0025d52c_object.f_18");
_Static_assert(offsetof(R4uObj_0025d52c_object, f_1c) == 0x1c, "R4uObj_0025d52c_object.f_1c");
#endif

struct R4uObj_0025e22c_value2 {
    u8 pad_0[8];
    GT_PTR32(R4uObjNest_0025e22c_1) f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025e22c_value2, f_8) == 0x8, "R4uObj_0025e22c_value2.f_8");
#endif

struct R4uObjNest_0025e22c_1 {
    u8 pad_0[4];
    u32 f_4;
};

_Static_assert(offsetof(R4uObjNest_0025e22c_1, f_4) == 0x4, "R4uObjNest_0025e22c_1.f_4");

struct R4uObj_0025eb98_object {
    GT_PTR32(void) f_0;
    u8 pad_4[16];
    u32 f_14;
    u32 f_18;
    u32 f_1c;
    u32 f_20;
    u32 f_24;
    u32 f_28;
    u32 f_2c;
    u32 f_30;
    u32 f_34;
    u32 f_38;
    u32 f_3c;
    u32 f_40;
    u32 f_44;
    u32 f_48;
    u8 pad_4c[4];
    u32 f_50;
    u8 pad_54[4];
    u8 f_58;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025eb98_object, f_0) == 0x0, "R4uObj_0025eb98_object.f_0");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_14) == 0x14, "R4uObj_0025eb98_object.f_14");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_18) == 0x18, "R4uObj_0025eb98_object.f_18");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_1c) == 0x1c, "R4uObj_0025eb98_object.f_1c");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_20) == 0x20, "R4uObj_0025eb98_object.f_20");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_24) == 0x24, "R4uObj_0025eb98_object.f_24");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_28) == 0x28, "R4uObj_0025eb98_object.f_28");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_2c) == 0x2c, "R4uObj_0025eb98_object.f_2c");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_30) == 0x30, "R4uObj_0025eb98_object.f_30");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_34) == 0x34, "R4uObj_0025eb98_object.f_34");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_38) == 0x38, "R4uObj_0025eb98_object.f_38");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_3c) == 0x3c, "R4uObj_0025eb98_object.f_3c");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_40) == 0x40, "R4uObj_0025eb98_object.f_40");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_44) == 0x44, "R4uObj_0025eb98_object.f_44");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_48) == 0x48, "R4uObj_0025eb98_object.f_48");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_50) == 0x50, "R4uObj_0025eb98_object.f_50");
_Static_assert(offsetof(R4uObj_0025eb98_object, f_58) == 0x58, "R4uObj_0025eb98_object.f_58");
#endif

struct R4uObj_0025f97c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[24];
    u32 f_1c;
    u8 pad_20[4];
    u32 f_24;
    GT_PTR32(R4uObj_0025f97c_ptr) f_28;
    u32 f_2c;
    u8 pad_30[12];
    u32 f_3c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f97c_object, f_0) == 0x0, "R4uObj_0025f97c_object.f_0");
_Static_assert(offsetof(R4uObj_0025f97c_object, f_1c) == 0x1c, "R4uObj_0025f97c_object.f_1c");
_Static_assert(offsetof(R4uObj_0025f97c_object, f_24) == 0x24, "R4uObj_0025f97c_object.f_24");
_Static_assert(offsetof(R4uObj_0025f97c_object, f_28) == 0x28, "R4uObj_0025f97c_object.f_28");
_Static_assert(offsetof(R4uObj_0025f97c_object, f_2c) == 0x2c, "R4uObj_0025f97c_object.f_2c");
_Static_assert(offsetof(R4uObj_0025f97c_object, f_3c) == 0x3c, "R4uObj_0025f97c_object.f_3c");
#endif

struct R4uObj_0025f97c_ptr {
    GT_PTR32(R4uVt_0025f97c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025f97c_ptr, f_0) == 0x0, "R4uObj_0025f97c_ptr.f_0");
#endif

struct R4uObj_0025fa6c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[24];
    u32 f_1c;
    u8 pad_20[4];
    u32 f_24;
    GT_PTR32(R4uObj_0025fa6c_ptr) f_28;
    u32 f_2c;
    u8 pad_30[12];
    u32 f_3c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025fa6c_object, f_0) == 0x0, "R4uObj_0025fa6c_object.f_0");
_Static_assert(offsetof(R4uObj_0025fa6c_object, f_1c) == 0x1c, "R4uObj_0025fa6c_object.f_1c");
_Static_assert(offsetof(R4uObj_0025fa6c_object, f_24) == 0x24, "R4uObj_0025fa6c_object.f_24");
_Static_assert(offsetof(R4uObj_0025fa6c_object, f_28) == 0x28, "R4uObj_0025fa6c_object.f_28");
_Static_assert(offsetof(R4uObj_0025fa6c_object, f_2c) == 0x2c, "R4uObj_0025fa6c_object.f_2c");
_Static_assert(offsetof(R4uObj_0025fa6c_object, f_3c) == 0x3c, "R4uObj_0025fa6c_object.f_3c");
#endif

struct R4uObj_0025fa6c_ptr {
    GT_PTR32(R4uVt_0025fa6c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025fa6c_ptr, f_0) == 0x0, "R4uObj_0025fa6c_ptr.f_0");
#endif

struct R4uObj_0025fb5c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[24];
    u32 f_1c;
    u8 pad_20[4];
    u32 f_24;
    GT_PTR32(R4uObj_0025fb5c_ptr) f_28;
    u32 f_2c;
    u8 pad_30[12];
    u32 f_3c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025fb5c_object, f_0) == 0x0, "R4uObj_0025fb5c_object.f_0");
_Static_assert(offsetof(R4uObj_0025fb5c_object, f_1c) == 0x1c, "R4uObj_0025fb5c_object.f_1c");
_Static_assert(offsetof(R4uObj_0025fb5c_object, f_24) == 0x24, "R4uObj_0025fb5c_object.f_24");
_Static_assert(offsetof(R4uObj_0025fb5c_object, f_28) == 0x28, "R4uObj_0025fb5c_object.f_28");
_Static_assert(offsetof(R4uObj_0025fb5c_object, f_2c) == 0x2c, "R4uObj_0025fb5c_object.f_2c");
_Static_assert(offsetof(R4uObj_0025fb5c_object, f_3c) == 0x3c, "R4uObj_0025fb5c_object.f_3c");
#endif

struct R4uObj_0025fb5c_ptr {
    GT_PTR32(R4uVt_0025fb5c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025fb5c_ptr, f_0) == 0x0, "R4uObj_0025fb5c_ptr.f_0");
#endif

struct R4uObj_002600ec_value {
    u8 pad_0[76];
    u32 f_4c;
    s32 f_50;
};

_Static_assert(offsetof(R4uObj_002600ec_value, f_4c) == 0x4c, "R4uObj_002600ec_value.f_4c");
_Static_assert(offsetof(R4uObj_002600ec_value, f_50) == 0x50, "R4uObj_002600ec_value.f_50");

struct R4uObj_002601f4_object2 {
    GT_PTR32(R4uObj_002601f4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002601f4_object2, f_0) == 0x0, "R4uObj_002601f4_object2.f_0");
#endif

struct R4uObj_002601f4_value {
    u8 pad_0[80];
    s32 f_50;
};

_Static_assert(offsetof(R4uObj_002601f4_value, f_50) == 0x50, "R4uObj_002601f4_value.f_50");

struct R4uObj_002601f4_ptr {
    GT_PTR32(R4uVt_002601f4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002601f4_ptr, f_0) == 0x0, "R4uObj_002601f4_ptr.f_0");
#endif

struct R4uObj_002604fc_object {
    GT_PTR32(void) f_0;
    union {
        u32 f_4;
        u8 f_4_u8;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002604fc_object, f_0) == 0x0, "R4uObj_002604fc_object.f_0");
_Static_assert(offsetof(R4uObj_002604fc_object, f_4) == 0x4, "R4uObj_002604fc_object.f_4");
#endif

struct R4uObj_00260c38_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00260c38_object, f_0) == 0x0, "R4uObj_00260c38_object.f_0");
#endif

struct R4uObj_00260ca4_object {
    GT_PTR32(void) f_0;
    union {
        u32 f_4;
        u8 f_4_u8;
    };
    u32 f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00260ca4_object, f_0) == 0x0, "R4uObj_00260ca4_object.f_0");
_Static_assert(offsetof(R4uObj_00260ca4_object, f_4) == 0x4, "R4uObj_00260ca4_object.f_4");
_Static_assert(offsetof(R4uObj_00260ca4_object, f_8) == 0x8, "R4uObj_00260ca4_object.f_8");
#endif

struct R4uObj_00260d1c_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00260d1c_object, f_0) == 0x0, "R4uObj_00260d1c_object.f_0");
#endif

struct R4uObj_00260d64_object {
    GT_PTR32(void) f_0;
    union {
        u32 f_4;
        u8 f_4_u8;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00260d64_object, f_0) == 0x0, "R4uObj_00260d64_object.f_0");
_Static_assert(offsetof(R4uObj_00260d64_object, f_4) == 0x4, "R4uObj_00260d64_object.f_4");
#endif

struct R4uObj_00260e04_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00260e04_object, f_0) == 0x0, "R4uObj_00260e04_object.f_0");
#endif

struct R4uObj_00260e60_object {
    GT_PTR32(void) f_0;
    union {
        u32 f_4;
        u8 f_4_u8;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00260e60_object, f_0) == 0x0, "R4uObj_00260e60_object.f_0");
_Static_assert(offsetof(R4uObj_00260e60_object, f_4) == 0x4, "R4uObj_00260e60_object.f_4");
#endif

extern float r4u_callee_00363720(float fvalue, float fvalue2);
extern float r4u_callee_0036af68(u32 value, s32 value2);
extern s32 r4u_arrs32_004f2ed8[];
extern s32 r4u_arrs32_004f2fdc[];
extern s32 r4u_callee_0025edc8(s32 value, s32 *object2, u32 value3, s32 value4, s32 value5);
extern s32 r4u_callee_0026e818(s32 value, s32 value2, s32 value3, s32 value4);
extern s32 r4u_callee_002741d4(void *source, void *input);
extern s32 r4u_callee_0032a6dc(void);
extern s32 r4u_callee_0035c804(void *object, s32 value2);
extern s8 r4u_arrs8_004fb270[];
extern u32 r4u_arru32_004fb124[];
extern u32 r4u_arru32_004fb168[];
extern u32 r4u_arru32_004fb188[];
extern u32 r4u_arru32_004fb1a4[];
extern u32 r4u_arru32_004fb1c0[];
extern u32 r4u_arru32_004fb1e0[];
extern u32 r4u_arru32_004fb1fc[];
extern u32 r4u_arru32_004fb288[];
extern u32 r4u_callee2_00257ad8(void *object, s32 value2);
extern u32 r4u_callee2_0025ff1c(void *object, u32 value2);
extern u64 r4u_callee2_0036d328(u32 value, u32 value2, u32 value3, u32 value4);
extern u32 r4u_callee_00257bd4(void);
extern u32 r4u_callee_00257c20(u32 value, u32 value2);
extern u32 r4u_callee_00258b28(void);
extern u32 r4u_callee_00258d48(void *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6);
extern u32 r4u_callee_0025ff1c(s32 value, u32 value2);
extern u32 r4u_callee_002600ec(s32 value, u8 *object2);
extern u32 r4u_callee_00272a94(void);
extern u32 r4u_callee_002a78f0(void *object, u32 value2);
extern u32 r4u_callee_002a798c(void *object, u64 value);
extern u32 r4u_callee_002a7a8c(void *object, u32 value2);
extern u32 r4u_callee_003057a4(void *object, u32 value2);
extern u32 r4u_callee_0036041c(s8 *object);
extern u32 r4u_callee_0036ae4c(u32 value, s32 value2, u32 value3, s32 value4);
extern u64 r4u_callee_0036ae80(s32 value, u32 value2);
extern u64 r4u_callee_0036dce0(u32 value);
extern u32 r4u_callee_00373b1c(void *object);
extern u32 r4u_data_00258d48;
extern u32 r4u_data_00363720;
extern u32 r4u_data_0041eddc;
extern u32 r4u_data_004f2fdc;
extern u32 r4u_func_00259d38;
extern u32 r4u_func_0025a0c8;
extern u32 r4u_func_0025b8f0;
extern u32 r4u_func_0025bc4c;
extern u32 r4u_func_0025cbbc[];
extern u64 r4u_callee_0036283c(u32 value, u32 value2, u32 value3, u32 value4);
extern u64 r4u_callee_0036b1b8(u32 value, u32 value2);
extern u64 r4u_callee_0036c2b4(u32 value, u32 value2, u32 value3, u32 value4);
extern u64 r4u_callee_0036c8c4(u32 value, u32 value2, u32 value3, u32 value4);
extern GT_PTR32(u8) r4u_tbl_0048aa94[];
extern GT_PTR32(u8) r4u_tbl_0048abe8[];
extern GT_PTR32(u8) r4u_tbl_004b4688[];
extern GT_PTR32(u8) r4u_tbl_004c7870[];
extern GT_PTR32(u8) r4u_tbl_004c7980[];
extern GT_PTR32(u8) r4u_tbl_004ce468[];
extern GT_PTR32(u8) r4u_tbl_004ce578[];
extern GT_PTR32(u8) r4u_tbl_004ce868[];
extern GT_PTR32(u8) r4u_tbl_004ce890[];
extern GT_PTR32(u8) r4u_tbl_004ce8b8[];
extern GT_PTR32(u8) r4u_tbl_004ce908[];
extern GT_PTR32(u8) r4u_tbl_004cf638[];
extern GT_PTR32(u8) r4u_tbl_004d08e0[];
extern u8 r4u_arru8_004ac160[];
extern u8 r4u_arru8_004f2f14[];
extern u8 r4u_arru8_004f2f24[];
extern u8 r4u_arru8_004fb120[];
extern u8 r4u_arru8_004fb270[];
extern u8 r4u_arru8_004fb288[];
extern u8 r4u_arru8_00570fd0[];
extern u8 r4u_arru8_00570fdc[];
extern u8 r4u_callee_002594f4(void * value);
extern u8 r4u_code_00258f88[];
extern u8 r4u_code_00258fac[];
extern u8 r4u_code_00259184[];
extern u8 r4u_code_00259720[];
extern u8 r4u_code_00259744[];
extern u8 r4u_code_002598e0[];
extern u8 r4u_code_0025b244[];
extern u8 r4u_code_0025b388[];
extern u8 r4u_code_0025b3ac[];
extern u8 r4u_code_0025b50c[];
extern u8 r4u_code_0025ca84[];
extern u8 r4u_code_0025cbe0[];
extern u8 r4u_code_0025d438[];
extern u8 r4u_code_0025d5e4[];
extern u8 r4u_code_0025d608[];
extern u8 r4u_code_0025d614[];
extern u8 r4u_code_0025e170[];
extern u8 r4u_code_00260e14[];
extern u8 r4u_str_004ac008[];
extern u8 r4u_str_004ac080[];
extern u8 r4u_str_004ac088[];
extern u8 r4u_str_004ac0b4[];
extern u8 r4u_str_004ac0e8[];
extern u8 r4u_str_004ac0f0[];
extern u8 r4u_str_004ac0f8[];
extern u8 r4u_str_004ac100[];
extern u8 r4u_str_004ac12c[];
extern u8 r4u_str_004ac168[];
extern u8 r4u_str_004ac17c[];
extern u8 r4u_str_004ac1d8[];
extern u8 r4u_str_004ac214[];
extern u8 r4u_str_004ac284[];
extern u8 r4u_str_004ac2d0[];
extern u8 r4u_u8_004fb20c;
extern u8 r4u_u8_004fb270;
extern GT_PTR32(u8) r4u_arru8ptr_0048abc4[];
extern GT_PTR32(u8) r4u_arru8ptr_0048ad18[];
extern void * r4u_callee2_00257c20(u32 value, u32 value2);
extern void * r4u_callee2_00258b28(void);
extern void * r4u_callee_00257c14(u32 value);
extern void * r4u_callee_00257c88(void);
extern void * r4u_callee_0025cbf4(s32 value);
extern void * r4u_callee_0025d58c(s32 value);
extern void * r4u_callee_0025d5c4(s32 value);
extern void * r4u_callee_002a7540(void *object);
extern void * r4u_callee_0035e344(s32 value);
extern void * r4u_callee_0041acc0(void *object, s32 *object2);
extern void * r4u_callee_0041ad14(void *object, s32 *object2);
extern void * r4u_callee_0041aeec(void *object, void *object2, s32 *object3);
extern GT_PTR32(void) r4u_ptr_0048abc4;
extern GT_PTR32(void) r4u_ptr_0048ad18;
extern void r4u_callee2_00257930(void *object);
extern u32 r4u_callee2_002579ec(void *object);
extern void r4u_callee2_00257a08(s32 value);
extern void r4u_callee2_00257a78(s32 *object, s32 *object2);
extern void r4u_callee2_00257ab8(void *object, s32 *object2);
extern void r4u_callee2_00259ee8(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee2_0025cd90(void *object, u32 value2);
extern void r4u_callee2_0025d58c(void *object);
extern void r4u_callee2_0025dc18(void *object, void *);
extern void r4u_callee2_0028e114(u32 *object, void *object2, u32 value3, u32 value4, void *object5, void *object6);
extern void r4u_callee2_00331254(u32 value, u32 value2, u32 value3);
extern u64 r4u_callee2_0036ae80(s32 value, u32 value2);
extern void r4u_callee2_0041b510(void *object);
extern void r4u_callee3_00257930(void);
extern void r4u_callee3_00257ab8(void *object, void *object2);
extern void r4u_callee3_00259ee8(void *object, u32 value2, u32 value3, u32 value4);
extern void r4u_callee3_00331254(void *object, u32 value2);
extern void r4u_callee_00257828(void *object);
extern void r4u_callee_002578b8(void);
extern void r4u_callee_00257930(s32 *object);
extern u32 r4u_callee_002579ec(s32 *object);
extern void r4u_callee_00257a08(void *object);
extern void r4u_callee_00257a78(s32 *object, void *object2);
extern u32 r4u_callee_00257ab8(s32 *object, void *object2);
extern void r4u_callee_00257ad8(void *object, s32 value2);
extern void r4u_callee_00257b5c(void *object);
extern void r4u_callee_00257b7c(void *object);
extern void r4u_callee_002597a0(u32 value, u64);
extern void r4u_callee_002598d4(s32 value, u32 value2, u32 value3, u32 value4);
extern void r4u_callee_00259cf8(void *object, u32);
extern void r4u_callee_00259ee8(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_0025b3f8(u32 *object, u32 value2);
extern void r4u_callee_0025b504(s32 value, u32 value2);
extern void r4u_callee_0025b8b0(void *object, void *source_slot);
extern void r4u_callee_0025ba8c(void *object, u32 value2);
extern void r4u_callee_0025cd90(void *object, void *);
extern void r4u_callee_0025ce10(u32 *object);
extern void r4u_callee_0025d018(u32 *object, s32 value2);
extern void r4u_callee_0025d444(s32 value, void *object2);
extern void r4u_callee_0025d5d4(void *object, u32 value2);
extern void r4u_callee_0025dc18(void *object, u32 value2);
extern void r4u_callee_0025de3c(s32 value, void *object2);
extern void r4u_callee_0025e9fc(u32 *object);
extern void r4u_callee_002601f4(s32 value, u32 *object2, u32 value3, void *object4);
extern void r4u_callee_00260754(u32 *object, u32 value2, u32 value3);
extern void r4u_callee_00260a00(u32 *object, u32 value2, u32 value3);
extern void r4u_callee_00260d64(u32 *object);
extern void r4u_callee_00265654(u32 value, void *object2);
extern void r4u_callee_0026572c(void *object, s32 *object2);
extern void r4u_callee_00265d68(void *object);
extern void r4u_callee_0026623c(void *object, s32 *object2);
extern void r4u_callee_0026eb94(s32 value);
extern void r4u_callee_00271d04(void *object, void *);
extern void r4u_callee_00272aa0(void *object);
extern void r4u_callee_00272acc(void *source_object);
extern void r4u_callee_00273ff8(void *source);
extern u32 r4u_callee_002740b0(void *object);
extern void r4u_callee_002742d8(void *source_object, void *source);
extern void r4u_callee_002763d4(void *source, void *input);
extern void r4u_callee_0028e114(u32 *object, void *object2, u32 value3, void *object4, void *object5, void *object6);
extern void r4u_callee_00293a6c(void *object, u8 value2);
extern void r4u_callee_0029a138(void *object, void *object2);
extern void r4u_callee_0029a20c(void *object, u32 value2, void *object3);
extern void r4u_callee_0029a848(void *object);
extern void r4u_callee_0029ff44(s32 value, u32 *object2);
extern void r4u_callee_002a0294(u32 *object);
extern void r4u_callee_002a75dc(void *object);
extern void r4u_callee_003168e4(u32 *object, void *object2, u32 value3);
extern void r4u_callee_003304e0(void *object);
extern void r4u_callee_0033057c(void *object);
extern void r4u_callee_00331254(void *object, u32 value2, u32 value3);
extern void r4u_callee_00358078(s32 *object, s32 value2);
extern void r4u_callee_00360494(u8 *object);
extern u64 r4u_callee_0036d328(u32 value, u32 value2, u32 value3, u32 value4);
extern void r4u_callee_0038142c(void *object, void *object2);
extern void r4u_callee_00381eb8(void *object, void *object2, void *object3);
extern void r4u_callee_003838e8(void *object, void *object2, void *object3, void *object4);
extern void r4u_callee_0038450c(void *object, void *object2, u32 value3);
extern void r4u_callee_00384f44(s32 *object, s32 *object2);
extern void r4u_callee_00386004(void *object, void *object2, u32 value3);
extern void r4u_callee_0041b298(void *object, void *object2, void *object3);
extern void r4u_callee_0041b4c8(void *object, void *object2, void *object3);
extern void r4u_callee_0041b510(u32 *object);
extern void r4u_callee_0041bbc4(u32 value, void *object2, void *object3);
extern void r4u_callee_0041eddc(void *object, u32 value2);

R4uObj_00258ca8_object *r4u_thread_00258ca8(R4uObj_00258ca8_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, u32 value7, u32 value8);
R4uObj_00259888_value2 *r4u_thread_00259888(R4uObj_00259888_value2 *value, R4uObj_00259888_value2 *value2);
R4uObj_0025b4c0_value *r4u_thread_0025b4c0(R4uObj_0025b4c0_value *value, R4uObj_0025b4c0_value *value2);
float r4u_thread_00259950(R4uObj_00259950_value *value);
float r4u_thread_0025b570(R4uObj_0025b570_value *value);
s32 r4u_thread_00258c40(void);
u32 *r4u_thread_00260008(u32 *object, u32 value2, void *value3, u32 value4, u32 value5, u32 value6);
u32 r4u_thread_00258c88(void);
u32 r4u_thread_00259454(R4uObj_00259454_value *value);
u32 r4u_thread_0025950c(s32 *object);
u32 r4u_thread_0025b2f0(u32 value, R4uObj_0025b2f0_object2 *object2, u32 value3, u32 value4);
u32 r4u_thread_0025cb2c(u32 value, R4uObj_0025cb2c_object2 *object2, u32 value3, u32 value4);
u32 r4u_thread_002600ec(R4uObj_002600ec_value *value, u8 *object2);
u8 *r4u_thread_00260d88(void);
u32 r4u_thread_002594f4(R4uObj_002594f4_value *value);
u32 r4u_thread_002598f4(R4uObj_002598f4_value *value);
u32 r4u_thread_0025b51c(R4uObj_0025b51c_value *value);
void *r4u_thread_00258b28(void);
void *r4u_thread_00259f58(void *value, u32 value2, R4uObj_00259f58_object3 *object3);
void *r4u_thread_00259fd0(void *value, R4uObj_00259fd0_value2 *value2);
void *r4u_thread_0025b250(void *value, void *object2);
void *r4u_thread_0025baec(void *value, u32 value2, R4uObj_0025baec_object3 *object3);
void *r4u_thread_0025bb60(void *value, R4uObj_0025bb60_value2 *value2);
void *r4u_thread_0025ca90(void *value, R4uObj_0025ca90_value2 *value2);
void *r4u_thread_0025e22c(void *value, R4uObj_0025e22c_value2 *value2);
void *r4u_thread_002607a0(u32 value, u32 value2);
void *r4u_thread_00260a4c(u32 value, u32 value2);
void fn_str_hthreadgroup_0025cbfc(s32 value, s32 value2);
u32 fn_str_hthreadgroup_0025cfb0(u32 *object, void *object2);
u32 fn_str_hthreadgroup_0025d1c0(u8 *object, void *object2);
void fn_str_hthreadgroup_0025d4a8(u32 value, u32 value2, s32 value3, u32 value4);
void fn_str_hvariable_00259060(s32 value, s32 value2);
void r4u_thread_00258c14(void *value);
void r4u_thread_00258c60(u32 value);
void r4u_thread_00258eb8(u32 value, u32 value2, u32 value3, u32 value4, u32 value5);
void r4u_thread_002593c4(R4uObj_002593c4_object *object);
void r4u_thread_00259460(R4uObj_00259460_value *value, void *value2);
void r4u_thread_002594a0(R4uObj_002594a0_value *value, void *value2);
void r4u_thread_00259544(R4uObj_00259544_object *object);
void r4u_thread_002595a0(R4uObj_002595a0_object *object, void *value2);
void r4u_thread_002595ec(R4uObj_002595ec_object *object, void *value2);
void r4u_thread_00259638(R4uObj_00259638_object *object);
void r4u_thread_00259684(R4uObj_00259684_object *object);
void r4u_thread_002596d0(R4uObj_002596d0_value *value);
void r4u_thread_00259750(R4uObj_00259750_object *object, u32 value2, u32 value3, u32 value4);
void r4u_thread_002597f0(R4uObj_002597f0_object *object, R4uObj_002597f0_value2 *value2);
void r4u_thread_0025983c(R4uObj_0025983c_object *object, R4uObj_0025983c_value2 *value2);
void r4u_thread_002598d4(R4uObj_002598d4_value *value, u32 value2, u32 value3, u32 value4);
u64 r4u_thread_002599d4(R4uObj_002599d4_value *value);
void r4u_thread_00259b74(s32 value, s32 value2);
void r4u_thread_00259bf0(R4uObj_00259bf0_value *value, R4uObj_00259bf0_object2 *object2);
void r4u_thread_00259d38(u32 value, u32 value2, s32 value3, R4uObj_00259d38_object4 *object4);
u32 r4u_thread_00259e78(void *value, u32 value2, u32 value3, u32 value4);
u32 r4u_thread_0025a018(void *value);
void r4u_thread_0025a070(void *value);
u32 r4u_thread_0025a164(u32 value, u8 *object2, u32 value3, R4uObj_0025a164_object4 *object4);
u32 r4u_thread_0025a1fc(u32 value, u8 *object2, u32 value3, R4uObj_0025a1fc_object4 *object4);
u32 r4u_thread_0025a294(u32 value, u8 *object2, u32 value3, R4uObj_0025a294_object4 *object4);
u32 r4u_thread_0025a338(R4uObj_0025a338_value *value, u8 *object2, u32 value3, R4uObj_0025a338_object4 *object4);
u32 r4u_thread_0025a40c(R4uObj_0025a40c_value *value, u8 *object2, u32 value3, R4uObj_0025a40c_object4 *object4);
u32 r4u_thread_0025a4e0(R4uObj_0025a4e0_value *value, u8 *object2, u32 value3, R4uObj_0025a4e0_object4 *object4);
u32 r4u_thread_0025a680(R4uObj_0025a680_value *value, u8 *object2, u32 value3, R4uObj_0025a680_object4 *object4);
u32 r4u_thread_0025a71c(R4uObj_0025a71c_value *value, u8 *object2, u32 value3, R4uObj_0025a71c_object4 *object4);
u32 r4u_thread_0025a7bc(R4uObj_0025a7bc_value *value, u8 *object2, u32 value3, R4uObj_0025a7bc_object4 *object4);
u32 r4u_thread_0025a86c(R4uObj_0025a86c_value *value, u8 *object2, u32 value3, R4uObj_0025a86c_object4 *object4);
u32 r4u_thread_0025a91c(R4uObj_0025a91c_value *value, u8 *object2, u32 value3, R4uObj_0025a91c_object4 *object4);
u32 r4u_thread_0025a9cc(R4uObj_0025a9cc_value *value, u8 *object2, u32 value3, R4uObj_0025a9cc_object4 *object4);
u32 r4u_thread_0025aa7c(R4uObj_0025aa7c_value *value, u8 *object2);
u32 r4u_thread_0025aacc(R4uObj_0025aacc_value *value, u8 *object2);
u32 r4u_thread_0025ab24(R4uObj_0025ab24_value *value, u8 *object2);
u32 r4u_thread_0025ab6c(R4uObj_0025ab6c_value *value, u8 *object2);
u32 r4u_thread_0025abcc(R4uObj_0025abcc_value *value, u8 *object2);
u32 r4u_thread_0025ac30(R4uObj_0025ac30_value *value, u8 *object2);
u32 r4u_thread_0025ac90(R4uObj_0025ac90_value *value, u8 *object2);
u32 r4u_thread_0025acf4(u32 value, u8 *object2, u32 value3, R4uObj_0025acf4_object4 *object4);
u32 r4u_thread_0025ad84(u32 value, u8 *object2, u32 value3, R4uObj_0025ad84_object4 *object4);
u32 r4u_thread_0025ae14(u32 value, u8 *object2, u32 value3, R4uObj_0025ae14_object4 *object4);
u32 r4u_thread_0025aea4(u32 value, u8 *object2, u32 value3, R4uObj_0025aea4_object4 *object4);
u32 r4u_thread_0025af7c(u32 value, u8 *object2, u32 value3, R4uObj_0025af7c_object4 *object4);
u32 r4u_thread_0025b054(R4uObj_0025b054_value *value, u8 *object2);
void r4u_thread_0025b0a4(R4uObj_0025b0a4_object *object);
void r4u_thread_0025b5a0(R4uObj_0025b5a0_value *value);
void r4u_thread_0025b5e4(R4uObj_0025b5e4_value *value, R4uObj_0025b5e4_value *value2);
void r4u_thread_0025b730(s32 value, s32 value2);
void r4u_thread_0025b7ac(R4uObj_0025b7ac_value *value, R4uObj_0025b7ac_object2 *object2);
void r4u_thread_0025b8f0(u32 value, u32 value2, s32 value3, R4uObj_0025b8f0_object4 *object4);
u32 r4u_thread_0025ba2c(void *value, u32 value2);
void r4u_thread_0025ba8c(void *value, u32 value2);
u32 r4u_thread_0025bba4(void *value);
void r4u_thread_0025bbf8(void *value);
u32 r4u_thread_0025bce8(R4uObj_0025bce8_value *value, u8 *object2, u32 value3, R4uObj_0025bce8_object4 *object4);
u32 r4u_thread_0025bd68(R4uObj_0025bd68_value *value, u8 *object2, u32 value3, R4uObj_0025bd68_object4 *object4);
u32 r4u_thread_0025bde8(R4uObj_0025bde8_value *value, u8 *object2, u32 value3, R4uObj_0025bde8_object4 *object4);
u32 r4u_thread_0025be6c(R4uObj_0025be6c_value *value, u8 *object2, u32 value3, R4uObj_0025be6c_object4 *object4);
u32 r4u_thread_0025bf2c(R4uObj_0025bf2c_value *value, u8 *object2, u32 value3, R4uObj_0025bf2c_object4 *object4);
u32 r4u_thread_0025bfe8(R4uObj_0025bfe8_value *value, u8 *object2, u32 value3, R4uObj_0025bfe8_object4 *object4);
u32 r4u_thread_0025c0e4(R4uObj_0025c0e4_value *value, u8 *object2, u32 value3, R4uObj_0025c0e4_object4 *object4);
u32 r4u_thread_0025c168(R4uObj_0025c168_value *value, u8 *object2, u32 value3, R4uObj_0025c168_object4 *object4);
u32 r4u_thread_0025c1ec(R4uObj_0025c1ec_value *value, u8 *object2, u32 value3, R4uObj_0025c1ec_object4 *object4);
u32 r4u_thread_0025c26c(R4uObj_0025c26c_value *value, u8 *object2, u32 value3, R4uObj_0025c26c_object4 *object4);
u32 r4u_thread_0025c2f0(R4uObj_0025c2f0_value *value, u8 *object2, u32 value3, R4uObj_0025c2f0_object4 *object4);
u32 r4u_thread_0025c370(R4uObj_0025c370_value *value, u8 *object2, u32 value3, R4uObj_0025c370_object4 *object4);
u32 r4u_thread_0025c3f4(R4uObj_0025c3f4_value *value, u8 *object2);
u32 r4u_thread_0025c43c(R4uObj_0025c43c_value *value, u8 *object2);
u32 r4u_thread_0025c484(R4uObj_0025c484_value *value, u8 *object2);
u32 r4u_thread_0025c4cc(R4uObj_0025c4cc_value *value, u8 *object2);
u32 r4u_thread_0025c520(R4uObj_0025c520_value *value, u8 *object2);
u32 r4u_thread_0025c574(R4uObj_0025c574_value *value, u8 *object2);
u32 r4u_thread_0025c5c8(R4uObj_0025c5c8_value *value, u8 *object2);
u32 r4u_thread_0025c61c(R4uObj_0025c61c_value *value, u8 *object2, u32 value3, R4uObj_0025c61c_object4 *object4);
u32 r4u_thread_0025c69c(R4uObj_0025c69c_value *value, u8 *object2, u32 value3, R4uObj_0025c69c_object4 *object4);
u32 r4u_thread_0025c71c(R4uObj_0025c71c_value *value, u8 *object2, u32 value3, R4uObj_0025c71c_object4 *object4);
u32 r4u_thread_0025c79c(R4uObj_0025c79c_value *value, u8 *object2, u32 value3, R4uObj_0025c79c_object4 *object4);
u32 r4u_thread_0025c81c(R4uObj_0025c81c_value *value, u8 *object2, u32 value3, R4uObj_0025c81c_object4 *object4);
u32 r4u_thread_0025c89c(R4uObj_0025c89c_value *value, u8 *object2);
void r4u_thread_0025c8e4(R4uObj_0025c8e4_object *object);
void r4u_thread_0025ce10(R4uObj_0025ce10_object *object);
void r4u_thread_0025ce5c(R4uObj_0025ce5c_value *value);
u32 r4u_thread_0025ced0(void *value);
u32 r4u_thread_0025d240(R4uObj_0025d240_object *object);
u32 r4u_thread_0025d280(R4uObj_0025d280_object *object);
void r4u_thread_0025d2c0(R4uObj_0025d2c0_object *object);
void r4u_thread_0025d444(s32 value, void *value2);
void r4u_thread_0025d52c(R4uObj_0025d52c_object *object);
void r4u_thread_0025d9fc(s32 value, s32 value2);
u32 r4u_thread_0025eb48(void *value);
void r4u_thread_0025eb98(R4uObj_0025eb98_object *object);
void r4u_thread_0025f97c(R4uObj_0025f97c_object *object);
void r4u_thread_0025fa6c(R4uObj_0025fa6c_object *object);
void r4u_thread_0025fb5c(R4uObj_0025fb5c_object *object);
u32 r4u_thread_00260198(void *value, void *object2);
void r4u_thread_002601f4(R4uObj_002601f4_value *value, R4uObj_002601f4_object2 *object2, u32 value3, u32 value4);
void r4u_thread_002602c8(u32 value, u32 value2, s32 value3, void *value4);
void r4u_thread_00260340(u32 value, u32 value2, s32 value3, void *value4);
void r4u_thread_002604fc(R4uObj_002604fc_object *object, u8 value2, void *value3);
void r4u_thread_00260c38(R4uObj_00260c38_object *object);
void r4u_thread_00260ca4(R4uObj_00260ca4_object *object, u32 value2);
void r4u_thread_00260d1c(R4uObj_00260d1c_object *object);
void r4u_thread_00260d64(R4uObj_00260d64_object *object);
void r4u_thread_00260e04(R4uObj_00260e04_object *object);
void r4u_thread_00260e60(R4uObj_00260e60_object *object, void *object2);

#endif
