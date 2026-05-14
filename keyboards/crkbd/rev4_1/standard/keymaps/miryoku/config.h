// Copyright 2026 adamalj
// Maps the 40-key Miryoku layout onto the 46-key Corne v4.1 standard
// (LAYOUT_split_3x6_3_ex2). The six extra outer keys are bound to KC_NO
// per the Miryoku convention; rebind them via process_record_user if you
// want them active.

#pragma once

#define XXX KC_NO

#define LAYOUT_miryoku( \
      K00,  K01,  K02,  K03,  K04,                K05,  K06,  K07,  K08,  K09, \
      K10,  K11,  K12,  K13,  K14,                K15,  K16,  K17,  K18,  K19, \
      K20,  K21,  K22,  K23,  K24,                K25,  K26,  K27,  K28,  K29, \
      N30,  N31,  K32,  K33,  K34,                K35,  K36,  K37,  N38,  N39 \
) \
LAYOUT_split_3x6_3_ex2( \
XXX,  K00,  K01,  K02,  K03,  K04,  XXX,    XXX,  K05,  K06,  K07,  K08,  K09,  XXX, \
XXX,  K10,  K11,  K12,  K13,  K14,  XXX,    XXX,  K15,  K16,  K17,  K18,  K19,  XXX, \
XXX,  K20,  K21,  K22,  K23,  K24,                K25,  K26,  K27,  K28,  K29,  XXX, \
                  K32,  K33,  K34,                K35,  K36,  K37 \
)
