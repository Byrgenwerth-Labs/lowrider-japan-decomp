// 1strtbl.c -- the people at the edge of the street, area by area: where they stand, and which trick each of them wants to see.  The names: O an
// adult, K a child; M a man, W a woman; H and B two kinds of them; the area and a number; then the trick. JudgeBit has a digit for each trick and in
// it a bit for how often it has to be done: 0x0000F all four wheels, 0x000F0 the front, 0x00F00 the rear, 0x0F000 the sides, 0xF0000 front and rear
// in turns. A pylon of the training wants any of them.

#include "common.h"

static void GetKindCountOfStrBlock(int *Count, StSTROBJ **Block);
static void GetKindCountOfCpTable(int *Count, StSTRCP *CP);
static StSTROBJ PYLON_1_F = { 15, 0, 0x11111 };
static StSTROBJ PYLON_1_R = { 15, 0, 0x11111 };
static StSTROBJ PYLON_1_FB = { 15, 0, 0x11111 };
static StSTROBJ PYLON_1_S = { 15, 0, 0x11111 };
static StSTROBJ O_M_H_1_0_F = { 0, 1, 0x10 };
static StSTROBJ O_M_B_1_1_F = { 1, 2, 0x10 };
static StSTROBJ O_M_H_1_2_F = { 2, 1, 0x10 };
static StSTROBJ O_M_H_1_3_F = { 3, 1, 0x10 };
static StSTROBJ O_M_B_1_4_F = { 4, 2, 0x10 };
static StSTROBJ O_M_H_1_5_F = { 5, 1, 0x10 };
static StSTROBJ K_M_B_1_6_F = { 6, 0, 0x10 };
static StSTROBJ K_M_B_1_7_F = { 7, 0, 0x10 };
static StSTROBJ K_M_B_1_8_F = { 8, 0, 0x10 };
static StSTROBJ K_M_B_1_9_F = { 9, 0, 0x10 };
static StSTROBJ O_W_H_1_10_F = { 10, 3, 0x10 };
static StSTROBJ O_W_B_1_11_F = { 11, 4, 0x10 };
static StSTROBJ O_W_B_1_12_F = { 12, 4, 0x10 };
static StSTROBJ O_W_B_1_13_F = { 13, 4, 0x10 };
static StSTROBJ O_W_B_1_14_F = { 14, 4, 0x10 };
static StSTROBJ O_M_H_1_0_R = { 0, 1, 0x100 };
static StSTROBJ O_M_B_1_1_R = { 1, 2, 0x100 };
static StSTROBJ O_M_H_1_2_R = { 2, 1, 0x100 };
static StSTROBJ O_M_H_1_3_R = { 3, 1, 0x100 };
static StSTROBJ O_M_B_1_4_R = { 4, 2, 0x100 };
static StSTROBJ O_M_H_1_5_R = { 5, 1, 0x100 };
static StSTROBJ K_M_B_1_6_R = { 6, 0, 0x100 };
static StSTROBJ K_M_B_1_7_R = { 7, 0, 0x100 };
static StSTROBJ K_M_B_1_8_R = { 8, 0, 0x100 };
static StSTROBJ K_M_B_1_9_R = { 9, 0, 0x100 };
static StSTROBJ O_W_H_1_10_R = { 10, 3, 0x100 };
static StSTROBJ O_W_B_1_11_R = { 11, 4, 0x100 };
static StSTROBJ O_W_B_1_12_R = { 12, 4, 0x100 };
static StSTROBJ O_W_B_1_13_R = { 13, 4, 0x100 };
static StSTROBJ O_W_B_1_14_R = { 14, 4, 0x100 };
static StSTROBJ O_M_H_1_0_FB = { 0, 1, 0x10000 };
static StSTROBJ O_M_B_1_1_FB = { 1, 2, 0x10000 };
static StSTROBJ O_M_H_1_2_FB = { 2, 1, 0x10000 };
static StSTROBJ O_M_H_1_3_FB = { 3, 1, 0x10000 };
static StSTROBJ O_M_B_1_4_FB = { 4, 2, 0x10000 };
static StSTROBJ O_M_H_1_5_FB = { 5, 1, 0x10000 };
static StSTROBJ K_M_B_1_6_FB = { 6, 0, 0x10000 };
static StSTROBJ K_M_B_1_7_FB = { 7, 0, 0x10000 };
static StSTROBJ K_M_B_1_8_FB = { 8, 0, 0x10000 };
static StSTROBJ K_M_B_1_9_FB = { 9, 0, 0x10000 };
static StSTROBJ O_W_H_1_10_FB = { 10, 3, 0x10000 };
static StSTROBJ O_W_B_1_11_FB = { 11, 4, 0x10000 };
static StSTROBJ O_W_B_1_12_FB = { 12, 4, 0x10000 };
static StSTROBJ O_W_B_1_13_FB = { 13, 4, 0x10000 };
static StSTROBJ O_W_B_1_14_FB = { 14, 4, 0x10000 };
static StSTROBJ O_M_H_1_0_S = { 0, 1, 0x1000 };
static StSTROBJ O_M_B_1_1_S = { 1, 2, 0x1000 };
static StSTROBJ O_M_H_1_2_S = { 2, 1, 0x1000 };
static StSTROBJ O_M_H_1_3_S = { 3, 1, 0x1000 };
static StSTROBJ O_M_B_1_4_S = { 4, 2, 0x1000 };
static StSTROBJ O_M_H_1_5_S = { 5, 1, 0x1000 };
static StSTROBJ K_M_B_1_6_S = { 6, 0, 0x1000 };
static StSTROBJ K_M_B_1_7_S = { 7, 0, 0x1000 };
static StSTROBJ K_M_B_1_8_S = { 8, 0, 0x1000 };
static StSTROBJ K_M_B_1_9_S = { 9, 0, 0x1000 };
static StSTROBJ O_W_H_1_10_S = { 10, 3, 0x1000 };
static StSTROBJ O_W_B_1_11_S = { 11, 4, 0x1000 };
static StSTROBJ O_W_B_1_12_S = { 12, 4, 0x1000 };
static StSTROBJ O_W_B_1_13_S = { 13, 4, 0x1000 };
static StSTROBJ O_W_B_1_14_S = { 14, 4, 0x1000 };
static StSTROBJ O_M_H_2_0_F = { 0, 1, 0x10 };
static StSTROBJ O_M_B_2_1_F = { 1, 2, 0x10 };
static StSTROBJ O_M_B_2_2_F = { 2, 2, 0x10 };
static StSTROBJ K_M_B_2_3_F = { 3, 0, 0x10 };
static StSTROBJ K_M_B_2_4_F = { 4, 0, 0x10 };
static StSTROBJ O_M_B_2_5_F = { 5, 2, 0x10 };
static StSTROBJ O_M_B_2_6_F = { 6, 2, 0x10 };
static StSTROBJ O_M_B_2_7_F = { 7, 2, 0x10 };
static StSTROBJ O_M_B_2_8_F = { 8, 2, 0x10 };
static StSTROBJ K_M_B_2_9_F = { 9, 0, 0x10 };
static StSTROBJ O_W_B_2_10_F = { 10, 4, 0x10 };
static StSTROBJ O_W_H_2_11_F = { 11, 3, 0x10 };
static StSTROBJ O_W_B_2_12_F = { 12, 4, 0x10 };
static StSTROBJ O_W_B_2_13_F = { 13, 4, 0x10 };
static StSTROBJ O_W_H_2_14_F = { 14, 3, 0x10 };
static StSTROBJ O_M_H_2_0_R = { 0, 1, 0x100 };
static StSTROBJ O_M_B_2_1_R = { 1, 2, 0x100 };
static StSTROBJ O_M_B_2_2_R = { 2, 2, 0x100 };
static StSTROBJ K_M_B_2_3_R = { 3, 0, 0x100 };
static StSTROBJ K_M_B_2_4_R = { 4, 0, 0x100 };
static StSTROBJ O_M_B_2_5_R = { 5, 2, 0x100 };
static StSTROBJ O_M_B_2_6_R = { 6, 2, 0x100 };
static StSTROBJ O_M_B_2_7_R = { 7, 2, 0x100 };
static StSTROBJ O_M_B_2_8_R = { 8, 2, 0x100 };
static StSTROBJ K_M_B_2_9_R = { 9, 0, 0x100 };
static StSTROBJ O_W_B_2_10_R = { 10, 4, 0x100 };
static StSTROBJ O_W_H_2_11_R = { 11, 3, 0x100 };
static StSTROBJ O_W_B_2_12_R = { 12, 4, 0x100 };
static StSTROBJ O_W_B_2_13_R = { 13, 4, 0x100 };
static StSTROBJ O_W_H_2_14_R = { 14, 3, 0x100 };
static StSTROBJ O_M_H_2_0_FB = { 0, 1, 0x10000 };
static StSTROBJ O_M_B_2_1_FB = { 1, 2, 0x10000 };
static StSTROBJ O_M_B_2_2_FB = { 2, 2, 0x10000 };
static StSTROBJ K_M_B_2_3_FB = { 3, 0, 0x10000 };
static StSTROBJ K_M_B_2_4_FB = { 4, 0, 0x10000 };
static StSTROBJ O_M_B_2_5_FB = { 5, 2, 0x10000 };
static StSTROBJ O_M_B_2_6_FB = { 6, 2, 0x10000 };
static StSTROBJ O_M_B_2_7_FB = { 7, 2, 0x10000 };
static StSTROBJ O_M_B_2_8_FB = { 8, 2, 0x10000 };
static StSTROBJ K_M_B_2_9_FB = { 9, 0, 0x10000 };
static StSTROBJ O_W_B_2_10_FB = { 10, 4, 0x10000 };
static StSTROBJ O_W_H_2_11_FB = { 11, 3, 0x10000 };
static StSTROBJ O_W_B_2_12_FB = { 12, 4, 0x10000 };
static StSTROBJ O_W_B_2_13_FB = { 13, 4, 0x10000 };
static StSTROBJ O_W_H_2_14_FB = { 14, 3, 0x10000 };
static StSTROBJ O_M_H_2_0_S = { 0, 1, 0x1000 };
static StSTROBJ O_M_B_2_1_S = { 1, 2, 0x1000 };
static StSTROBJ O_M_B_2_2_S = { 2, 2, 0x1000 };
static StSTROBJ K_M_B_2_3_S = { 3, 0, 0x1000 };
static StSTROBJ K_M_B_2_4_S = { 4, 0, 0x1000 };
static StSTROBJ O_M_B_2_5_S = { 5, 2, 0x1000 };
static StSTROBJ O_M_B_2_6_S = { 6, 2, 0x1000 };
static StSTROBJ O_M_B_2_7_S = { 7, 2, 0x1000 };
static StSTROBJ O_M_B_2_8_S = { 8, 2, 0x1000 };
static StSTROBJ K_M_B_2_9_S = { 9, 0, 0x1000 };
static StSTROBJ O_W_B_2_10_S = { 10, 4, 0x1000 };
static StSTROBJ O_W_H_2_11_S = { 11, 3, 0x1000 };
static StSTROBJ O_W_B_2_12_S = { 12, 4, 0x1000 };
static StSTROBJ O_W_B_2_13_S = { 13, 4, 0x1000 };
static StSTROBJ O_W_H_2_14_S = { 14, 3, 0x1000 };
static StSTROBJ O_M_H_3_0_F = { 0, 1, 0x10 };
static StSTROBJ O_M_B_3_1_F = { 1, 2, 0x10 };
static StSTROBJ O_M_B_3_2_F = { 2, 2, 0x10 };
static StSTROBJ O_M_H_3_3_F = { 3, 1, 0x10 };
static StSTROBJ K_M_B_3_4_F = { 4, 0, 0x10 };
static StSTROBJ O_M_B_3_5_F = { 5, 2, 0x10 };
static StSTROBJ O_M_B_3_6_F = { 6, 2, 0x10 };
static StSTROBJ O_M_B_3_7_F = { 7, 2, 0x10 };
static StSTROBJ O_W_H_3_8_F = { 8, 1, 0x10 };
static StSTROBJ O_W_B_3_9_F = { 9, 4, 0x10 };
static StSTROBJ O_W_B_3_10_F = { 10, 3, 0x10 };
static StSTROBJ O_W_H_3_11_F = { 11, 3, 0x10 };
static StSTROBJ O_W_H_3_12_F = { 12, 3, 0x10 };
static StSTROBJ O_W_H_3_13_F = { 13, 3, 0x10 };
static StSTROBJ O_W_H_3_14_F = { 14, 3, 0x10 };
static StSTROBJ O_M_H_3_0_R = { 0, 1, 0x100 };
static StSTROBJ O_M_B_3_1_R = { 1, 2, 0x100 };
static StSTROBJ O_M_B_3_2_R = { 2, 2, 0x100 };
static StSTROBJ O_M_H_3_3_R = { 3, 1, 0x100 };
static StSTROBJ K_M_B_3_4_R = { 4, 0, 0x100 };
static StSTROBJ O_M_B_3_5_R = { 5, 2, 0x100 };
static StSTROBJ O_M_B_3_6_R = { 6, 2, 0x100 };
static StSTROBJ O_M_B_3_7_R = { 7, 2, 0x100 };
static StSTROBJ O_W_H_3_8_R = { 8, 1, 0x100 };
static StSTROBJ O_W_B_3_9_R = { 9, 4, 0x100 };
static StSTROBJ O_W_B_3_10_R = { 10, 3, 0x100 };
static StSTROBJ O_W_H_3_11_R = { 11, 3, 0x100 };
static StSTROBJ O_W_H_3_12_R = { 12, 3, 0x100 };
static StSTROBJ O_W_H_3_13_R = { 13, 3, 0x100 };
static StSTROBJ O_W_H_3_14_R = { 14, 3, 0x100 };
static StSTROBJ O_M_H_3_0_FB = { 0, 1, 0x10000 };
static StSTROBJ O_M_B_3_1_FB = { 1, 2, 0x10000 };
static StSTROBJ O_M_B_3_2_FB = { 2, 2, 0x10000 };
static StSTROBJ O_M_H_3_3_FB = { 3, 1, 0x10000 };
static StSTROBJ K_M_B_3_4_FB = { 4, 0, 0x10000 };
static StSTROBJ O_M_B_3_5_FB = { 5, 2, 0x10000 };
static StSTROBJ O_M_B_3_6_FB = { 6, 2, 0x10000 };
static StSTROBJ O_M_B_3_7_FB = { 7, 2, 0x10000 };
static StSTROBJ O_W_H_3_8_FB = { 8, 1, 0x10000 };
static StSTROBJ O_W_B_3_9_FB = { 9, 4, 0x10000 };
static StSTROBJ O_W_B_3_10_FB = { 10, 3, 0x10000 };
static StSTROBJ O_W_H_3_11_FB = { 11, 3, 0x10000 };
static StSTROBJ O_W_H_3_12_FB = { 12, 3, 0x10000 };
static StSTROBJ O_W_H_3_13_FB = { 13, 3, 0x10000 };
static StSTROBJ O_W_H_3_14_FB = { 14, 3, 0x10000 };
static StSTROBJ O_M_H_3_0_S = { 0, 1, 0x1000 };
static StSTROBJ O_M_B_3_1_S = { 1, 2, 0x1000 };
static StSTROBJ O_M_B_3_2_S = { 2, 2, 0x1000 };
static StSTROBJ O_M_H_3_3_S = { 3, 1, 0x1000 };
static StSTROBJ K_M_B_3_4_S = { 4, 0, 0x1000 };
static StSTROBJ O_M_B_3_5_S = { 5, 2, 0x1000 };
static StSTROBJ O_M_B_3_6_S = { 6, 2, 0x1000 };
static StSTROBJ O_M_B_3_7_S = { 7, 2, 0x1000 };
static StSTROBJ O_W_H_3_8_S = { 8, 1, 0x1000 };
static StSTROBJ O_W_B_3_9_S = { 9, 4, 0x1000 };
static StSTROBJ O_W_B_3_10_S = { 10, 3, 0x1000 };
static StSTROBJ O_W_H_3_11_S = { 11, 3, 0x1000 };
static StSTROBJ O_W_H_3_12_S = { 12, 3, 0x1000 };
static StSTROBJ O_W_H_3_13_S = { 13, 3, 0x1000 };
static StSTROBJ O_W_H_3_14_S = { 14, 3, 0x1000 };
static StSTROBJ O_M_H_3_0_4W = { 0, 1, 0x1 };
static StSTROBJ O_M_B_3_1_4W = { 1, 2, 0x1 };
static StSTROBJ O_M_B_3_2_4W = { 2, 2, 0x1 };
static StSTROBJ O_M_H_3_3_4W = { 3, 1, 0x1 };
static StSTROBJ K_M_B_3_4_4W = { 4, 0, 0x1 };
static StSTROBJ O_M_B_3_5_4W = { 5, 2, 0x1 };
static StSTROBJ O_M_B_3_6_4W = { 6, 2, 0x1 };
static StSTROBJ O_M_B_3_7_4W = { 7, 2, 0x1 };
static StSTROBJ O_W_H_3_8_4W = { 8, 1, 0x1 };
static StSTROBJ O_W_B_3_9_4W = { 9, 4, 0x1 };
static StSTROBJ O_W_B_3_10_4W = { 10, 3, 0x1 };
static StSTROBJ O_W_H_3_11_4W = { 11, 3, 0x1 };
static StSTROBJ O_W_H_3_12_4W = { 12, 3, 0x1 };
static StSTROBJ O_W_H_3_13_4W = { 13, 3, 0x1 };
static StSTROBJ O_W_H_3_14_4W = { 14, 3, 0x1 };
static StSTROBJ O_M_H_3_0_MIX = { 0, 1, 0x10 };
static StSTROBJ O_M_B_3_1_MIX = { 1, 2, 0x10 };
static StSTROBJ O_M_B_3_2_MIX = { 2, 2, 0x10 };
static StSTROBJ O_M_H_3_3_MIX = { 3, 1, 0x10 };
static StSTROBJ K_M_B_3_4_MIX = { 4, 0, 0x10 };
static StSTROBJ O_M_B_3_5_MIX = { 5, 2, 0x10 };
static StSTROBJ O_M_B_3_6_MIX = { 6, 2, 0x10 };
static StSTROBJ O_M_B_3_7_MIX = { 7, 2, 0x100 };
static StSTROBJ O_W_H_3_8_MIX = { 8, 1, 0x100 };
static StSTROBJ O_W_B_3_9_MIX = { 9, 4, 0x100 };
static StSTROBJ O_W_B_3_10_MIX = { 10, 3, 0x100 };
static StSTROBJ O_W_H_3_11_MIX = { 11, 3, 0x100 };
static StSTROBJ O_W_H_3_12_MIX = { 12, 3, 0x100 };
static StSTROBJ O_W_H_3_13_MIX = { 13, 3, 0x100 };
static StSTROBJ O_W_H_3_14_MIX = { 14, 3, 0x100 };
static StSTROBJ O_M_B_4_0_F_R = { 0, 2, 0x10 };
static StSTROBJ O_M_B_4_1_F_R = { 1, 2, 0x100 };
static StSTROBJ O_M_B_4_2_F_R = { 2, 2, 0x10 };
static StSTROBJ O_M_B_4_3_F_R = { 3, 2, 0x100 };
static StSTROBJ O_M_B_4_4_F_R = { 4, 2, 0x10 };
static StSTROBJ O_M_B_4_5_F_R = { 5, 2, 0x100 };
static StSTROBJ O_M_B_4_6_F_R = { 6, 2, 0x10 };
static StSTROBJ O_M_B_4_7_F_R = { 7, 2, 0x100 };
static StSTROBJ O_M_B_4_8_F_R = { 8, 2, 0x10 };
static StSTROBJ K_M_B_4_9_F_R = { 9, 0, 0x100 };
static StSTROBJ K_M_B_4_10_F_R = { 10, 0, 0x10 };
static StSTROBJ O_W_H_4_11_F_R = { 11, 3, 0x100 };
static StSTROBJ O_W_H_4_12_F_R = { 12, 3, 0x10 };
static StSTROBJ O_W_H_4_13_F_R = { 13, 3, 0x100 };
static StSTROBJ O_M_B_4_0_F_S = { 0, 2, 0x10 };
static StSTROBJ O_M_B_4_1_F_S = { 1, 2, 0x1000 };
static StSTROBJ O_M_B_4_2_F_S = { 2, 2, 0x10 };
static StSTROBJ O_M_B_4_3_F_S = { 3, 2, 0x1000 };
static StSTROBJ O_M_B_4_4_F_S = { 4, 2, 0x10 };
static StSTROBJ O_M_B_4_5_F_S = { 5, 2, 0x1000 };
static StSTROBJ O_M_B_4_6_F_S = { 6, 2, 0x10 };
static StSTROBJ O_M_B_4_7_F_S = { 7, 2, 0x1000 };
static StSTROBJ O_M_B_4_8_F_S = { 8, 2, 0x10 };
static StSTROBJ K_M_B_4_9_F_S = { 9, 0, 0x1000 };
static StSTROBJ K_M_B_4_10_F_S = { 10, 0, 0x10 };
static StSTROBJ O_W_H_4_11_F_S = { 11, 3, 0x1000 };
static StSTROBJ O_W_H_4_12_F_S = { 12, 3, 0x10 };
static StSTROBJ O_W_H_4_13_F_S = { 13, 3, 0x1000 };
static StSTROBJ O_M_B_4_0_R_FB = { 0, 2, 0x100 };
static StSTROBJ O_M_B_4_1_R_FB = { 1, 2, 0x10000 };
static StSTROBJ O_M_B_4_2_R_FB = { 2, 2, 0x100 };
static StSTROBJ O_M_B_4_3_R_FB = { 3, 2, 0x10000 };
static StSTROBJ O_M_B_4_4_R_FB = { 4, 2, 0x100 };
static StSTROBJ O_M_B_4_5_R_FB = { 5, 2, 0x10000 };
static StSTROBJ O_M_B_4_6_R_FB = { 6, 2, 0x100 };
static StSTROBJ O_M_B_4_7_R_FB = { 7, 2, 0x10000 };
static StSTROBJ O_M_B_4_8_R_FB = { 8, 2, 0x100 };
static StSTROBJ K_M_B_4_9_R_FB = { 9, 0, 0x10000 };
static StSTROBJ K_M_B_4_10_R_FB = { 10, 0, 0x100 };
static StSTROBJ O_W_H_4_11_R_FB = { 11, 3, 0x10000 };
static StSTROBJ O_W_H_4_12_R_FB = { 12, 3, 0x100 };
static StSTROBJ O_W_H_4_13_R_FB = { 13, 3, 0x10000 };
static StSTROBJ O_M_B_4_0_R_S = { 0, 2, 0x100 };
static StSTROBJ O_M_B_4_1_R_S = { 1, 2, 0x1000 };
static StSTROBJ O_M_B_4_2_R_S = { 2, 2, 0x100 };
static StSTROBJ O_M_B_4_3_R_S = { 3, 2, 0x1000 };
static StSTROBJ O_M_B_4_4_R_S = { 4, 2, 0x100 };
static StSTROBJ O_M_B_4_5_R_S = { 5, 2, 0x1000 };
static StSTROBJ O_M_B_4_6_R_S = { 6, 2, 0x100 };
static StSTROBJ O_M_B_4_7_R_S = { 7, 2, 0x1000 };
static StSTROBJ O_M_B_4_8_R_S = { 8, 2, 0x100 };
static StSTROBJ K_M_B_4_9_R_S = { 9, 0, 0x1000 };
static StSTROBJ K_M_B_4_10_R_S = { 10, 0, 0x100 };
static StSTROBJ O_W_H_4_11_R_S = { 11, 3, 0x1000 };
static StSTROBJ O_W_H_4_12_R_S = { 12, 3, 0x100 };
static StSTROBJ O_W_H_4_13_R_S = { 13, 3, 0x1000 };
static StSTROBJ O_M_B_4_0_4W = { 0, 2, 0x1 };
static StSTROBJ O_M_B_4_1_4W = { 1, 2, 0x1 };
static StSTROBJ O_M_B_4_2_4W = { 2, 2, 0x1 };
static StSTROBJ O_M_B_4_3_4W = { 3, 2, 0x1 };
static StSTROBJ O_M_B_4_4_4W = { 4, 2, 0x1 };
static StSTROBJ O_M_B_4_5_4W = { 5, 2, 0x1 };
static StSTROBJ O_M_B_4_6_4W = { 6, 2, 0x1 };
static StSTROBJ O_M_B_4_7_4W = { 7, 2, 0x1 };
static StSTROBJ O_M_B_4_8_4W = { 8, 2, 0x1 };
static StSTROBJ K_M_B_4_9_4W = { 9, 0, 0x1 };
static StSTROBJ K_M_B_4_10_4W = { 10, 0, 0x1 };
static StSTROBJ O_W_H_4_11_4W = { 11, 3, 0x1 };
static StSTROBJ O_W_H_4_12_4W = { 12, 3, 0x1 };
static StSTROBJ O_W_H_4_13_4W = { 13, 3, 0x1 };
static StSTROBJ O_M_B_4_0_MIX = { 0, 2, 0x10 };
static StSTROBJ O_M_B_4_1_MIX = { 1, 2, 0x100 };
static StSTROBJ O_M_B_4_2_MIX = { 2, 2, 0x10000 };
static StSTROBJ O_M_B_4_3_MIX = { 3, 2, 0x1000 };
static StSTROBJ O_M_B_4_4_MIX = { 4, 2, 0x10 };
static StSTROBJ O_M_B_4_5_MIX = { 5, 2, 0x100 };
static StSTROBJ O_M_B_4_6_MIX = { 6, 2, 0x10000 };
static StSTROBJ O_M_B_4_7_MIX = { 7, 2, 0x1000 };
static StSTROBJ O_M_B_4_8_MIX = { 8, 2, 0x1 };
static StSTROBJ K_M_B_4_9_MIX = { 9, 0, 0x10 };
static StSTROBJ K_M_B_4_10_MIX = { 10, 0, 0x100 };
static StSTROBJ O_W_H_4_11_MIX = { 11, 3, 0x10000 };
static StSTROBJ O_W_H_4_12_MIX = { 12, 3, 0x1000 };
static StSTROBJ O_W_H_4_13_MIX = { 13, 3, 0x1000 };
static StSTROBJ D_DOG = { 14, 0, 0x2 };
static StSTROBJ O_M_H_5_0_MIX1 = { 0, 1, 0x10 };
static StSTROBJ O_M_B_5_1_MIX1 = { 1, 2, 0x10 };
static StSTROBJ O_M_H_5_2_MIX1 = { 2, 1, 0x10 };
static StSTROBJ K_M_B_5_3_MIX1 = { 3, 0, 0x10 };
static StSTROBJ K_M_B_5_4_MIX1 = { 4, 0, 0x10 };
static StSTROBJ O_M_B_5_5_MIX1 = { 5, 2, 0x100 };
static StSTROBJ O_M_B_5_6_MIX1 = { 6, 2, 0x100 };
static StSTROBJ O_M_B_5_7_MIX1 = { 7, 2, 0x1000 };
static StSTROBJ O_M_B_5_8_MIX1 = { 8, 2, 0x1000 };
static StSTROBJ K_M_B_5_9_MIX1 = { 9, 0, 0x10000 };
static StSTROBJ O_W_H_5_10_MIX1 = { 10, 3, 0x10000 };
static StSTROBJ O_W_B_5_11_MIX1 = { 11, 4, 0x10 };
static StSTROBJ O_W_H_5_12_MIX1 = { 12, 3, 0x100 };
static StSTROBJ O_W_B_5_13_MIX1 = { 13, 4, 0x1000 };
static StSTROBJ O_W_B_5_14_MIX1 = { 14, 4, 0x1 };
static StSTROBJ O_M_H_5_0_MIX2 = { 0, 1, 0x10 };
static StSTROBJ O_M_B_5_1_MIX2 = { 1, 2, 0x10 };
static StSTROBJ O_M_H_5_2_MIX2 = { 2, 1, 0x100 };
static StSTROBJ K_M_B_5_3_MIX2 = { 3, 0, 0x100 };
static StSTROBJ K_M_B_5_4_MIX2 = { 4, 0, 0x100 };
static StSTROBJ O_M_B_5_5_MIX2 = { 5, 2, 0x100 };
static StSTROBJ O_M_B_5_6_MIX2 = { 6, 2, 0x1000 };
static StSTROBJ O_M_B_5_7_MIX2 = { 7, 2, 0x1000 };
static StSTROBJ O_M_B_5_8_MIX2 = { 8, 2, 0x10000 };
static StSTROBJ K_M_B_5_9_MIX2 = { 9, 0, 0x10000 };
static StSTROBJ O_W_H_5_10_MIX2 = { 10, 3, 0x1000 };
static StSTROBJ O_W_B_5_11_MIX2 = { 11, 4, 0x10000 };
static StSTROBJ O_W_H_5_12_MIX2 = { 12, 3, 0x10000 };
static StSTROBJ O_W_B_5_13_MIX2 = { 13, 4, 0x10 };
static StSTROBJ O_W_B_5_14_MIX2 = { 14, 4, 0x1 };
static StSTROBJ O_M_H_5_0_MIX3 = { 0, 1, 0x10 };
static StSTROBJ O_M_B_5_1_MIX3 = { 1, 2, 0x10 };
static StSTROBJ O_M_H_5_2_MIX3 = { 2, 1, 0x100 };
static StSTROBJ K_M_B_5_3_MIX3 = { 3, 0, 0x100 };
static StSTROBJ K_M_B_5_4_MIX3 = { 4, 0, 0x1000 };
static StSTROBJ O_M_B_5_5_MIX3 = { 5, 2, 0x1000 };
static StSTROBJ O_M_B_5_6_MIX3 = { 6, 2, 0x1000 };
static StSTROBJ O_M_B_5_7_MIX3 = { 7, 2, 0x1000 };
static StSTROBJ O_M_B_5_8_MIX3 = { 8, 2, 0x1000 };
static StSTROBJ K_M_B_5_9_MIX3 = { 9, 0, 0x10000 };
static StSTROBJ O_W_H_5_10_MIX3 = { 10, 3, 0x10000 };
static StSTROBJ O_W_B_5_11_MIX3 = { 11, 4, 0x10000 };
static StSTROBJ O_W_H_5_12_MIX3 = { 12, 3, 0x100 };
static StSTROBJ O_W_B_5_13_MIX3 = { 13, 4, 0x10 };
static StSTROBJ O_W_B_5_14_MIX3 = { 14, 4, 0x1 };
static StSTROBJ O_M_H_5_0_MIX4 = { 0, 1, 0x10 };
static StSTROBJ O_M_B_5_1_MIX4 = { 1, 2, 0x10 };
static StSTROBJ O_M_H_5_2_MIX4 = { 2, 1, 0x100 };
static StSTROBJ K_M_B_5_3_MIX4 = { 3, 0, 0x100 };
static StSTROBJ K_M_B_5_4_MIX4 = { 4, 0, 0x1000 };
static StSTROBJ O_M_B_5_5_MIX4 = { 5, 2, 0x1000 };
static StSTROBJ O_M_B_5_6_MIX4 = { 6, 2, 0x10000 };
static StSTROBJ O_M_B_5_7_MIX4 = { 7, 2, 0x10000 };
static StSTROBJ O_M_B_5_8_MIX4 = { 8, 2, 0x10000 };
static StSTROBJ K_M_B_5_9_MIX4 = { 9, 0, 0x10000 };
static StSTROBJ O_W_H_5_10_MIX4 = { 10, 3, 0x10000 };
static StSTROBJ O_W_B_5_11_MIX4 = { 11, 4, 0x1000 };
static StSTROBJ O_W_H_5_12_MIX4 = { 12, 3, 0x10 };
static StSTROBJ O_W_B_5_13_MIX4 = { 13, 4, 0x100 };
static StSTROBJ O_W_B_5_14_MIX4 = { 14, 4, 0x1 };
static StSTROBJ O_M_H_5_0_MIX5 = { 0, 1, 0x10 };
static StSTROBJ O_M_B_5_1_MIX5 = { 1, 2, 0x100 };
static StSTROBJ O_M_H_5_2_MIX5 = { 2, 1, 0x1 };
static StSTROBJ K_M_B_5_3_MIX5 = { 3, 0, 0x1000 };
static StSTROBJ K_M_B_5_4_MIX5 = { 4, 0, 0x10000 };
static StSTROBJ O_M_B_5_5_MIX5 = { 5, 2, 0x10 };
static StSTROBJ O_M_B_5_6_MIX5 = { 6, 2, 0x100 };
static StSTROBJ O_M_B_5_7_MIX5 = { 7, 2, 0x1 };
static StSTROBJ O_M_B_5_8_MIX5 = { 8, 2, 0x1000 };
static StSTROBJ K_M_B_5_9_MIX5 = { 9, 0, 0x10000 };
static StSTROBJ O_W_H_5_10_MIX5 = { 10, 3, 0x10 };
static StSTROBJ O_W_B_5_11_MIX5 = { 11, 4, 0x100 };
static StSTROBJ O_W_H_5_12_MIX5 = { 12, 3, 0x1 };
static StSTROBJ O_W_B_5_13_MIX5 = { 13, 4, 0x1000 };
static StSTROBJ O_W_B_5_14_MIX5 = { 14, 4, 0x10000 };
static StSTROBJ *PYLON_F[] = { &PYLON_1_F, NULL };
static StSTROBJ *PYLON_R[] = { &PYLON_1_R, NULL };
static StSTROBJ *PYLON_FB[] = { &PYLON_1_FB, NULL };
static StSTROBJ *PYLON_S[] = { &PYLON_1_S, NULL };
static StSTROBJ *BLOCK1_2_1_F[] = { &K_M_B_1_7_F, &O_M_H_1_0_F, NULL };
static StSTROBJ *BLOCK1_2_2_F[] = { &O_M_H_1_2_F, &K_M_B_1_8_F, NULL };
static StSTROBJ *BLOCK1_3_1_F[] = { &K_M_B_1_9_F, &O_M_H_1_5_F, &O_W_B_1_12_F, NULL };
static StSTROBJ *BLOCK1_3_2_F[] = { &K_M_B_1_8_F, &O_W_B_1_14_F, &O_W_B_1_11_F, NULL };
static StSTROBJ *BLOCK1_4_1_F[] = { &K_M_B_1_6_F, &K_M_B_1_7_F, &K_M_B_1_8_F, &K_M_B_1_9_F, NULL };
static StSTROBJ *BLOCK1_4_2_F[] = { &K_M_B_1_6_F, &K_M_B_1_7_F, &O_W_B_1_11_F, &O_W_B_1_13_F, NULL };
static StSTROBJ *BLOCK1_5_1_F[] = { &O_M_B_1_1_F, &K_M_B_1_8_F, &O_W_H_1_10_F, &O_W_B_1_13_F, &O_W_B_1_12_F, NULL };
static StSTROBJ *BLOCK1_5_2_F[] = { &K_M_B_1_7_F, &K_M_B_1_9_F, &O_M_B_1_4_F, &O_M_H_1_3_F, &O_W_B_1_14_F, NULL };
static StSTROBJ *BLOCK1_2_1_R[] = { &K_M_B_1_7_R, &O_M_H_1_0_R, NULL };
static StSTROBJ *BLOCK1_2_2_R[] = { &O_M_H_1_2_R, &K_M_B_1_8_R, NULL };
static StSTROBJ *BLOCK1_3_1_R[] = { &K_M_B_1_9_R, &O_M_H_1_5_R, &O_W_B_1_12_R, NULL };
static StSTROBJ *BLOCK1_3_2_R[] = { &K_M_B_1_8_R, &O_W_B_1_14_R, &O_W_B_1_11_R, NULL };
static StSTROBJ *BLOCK1_4_1_R[] = { &K_M_B_1_6_R, &K_M_B_1_7_R, &K_M_B_1_8_R, &K_M_B_1_9_R, NULL };
static StSTROBJ *BLOCK1_4_2_R[] = { &K_M_B_1_6_R, &K_M_B_1_7_R, &O_W_B_1_11_R, &O_W_B_1_13_R, NULL };
static StSTROBJ *BLOCK1_5_1_R[] = { &O_M_B_1_1_R, &K_M_B_1_8_R, &O_W_H_1_10_R, &O_W_B_1_13_R, &O_W_B_1_12_R, NULL };
static StSTROBJ *BLOCK1_5_2_R[] = { &K_M_B_1_7_R, &K_M_B_1_9_R, &O_M_B_1_4_R, &O_M_H_1_3_R, &O_W_B_1_14_R, NULL };
static StSTROBJ *BLOCK1_2_1_FB[] = { &K_M_B_1_7_FB, &O_M_H_1_0_FB, NULL };
static StSTROBJ *BLOCK1_2_2_FB[] = { &O_M_H_1_2_FB, &K_M_B_1_8_FB, NULL };
static StSTROBJ *BLOCK1_3_1_FB[] = { &K_M_B_1_9_FB, &O_M_H_1_5_FB, &O_W_B_1_12_FB, NULL };
static StSTROBJ *BLOCK1_3_2_FB[] = { &K_M_B_1_8_FB, &O_W_B_1_14_FB, &O_W_B_1_11_FB, NULL };
static StSTROBJ *BLOCK1_4_1_FB[] = { &K_M_B_1_6_FB, &K_M_B_1_7_FB, &K_M_B_1_8_FB, &K_M_B_1_9_FB, NULL };
static StSTROBJ *BLOCK1_4_2_FB[] = { &K_M_B_1_6_FB, &K_M_B_1_7_FB, &O_W_B_1_11_FB, &O_W_B_1_13_FB, NULL };
static StSTROBJ *BLOCK1_5_1_FB[] = { &O_M_B_1_1_FB, &K_M_B_1_8_FB, &O_W_H_1_10_FB, &O_W_B_1_13_FB, &O_W_B_1_12_FB, NULL };
static StSTROBJ *BLOCK1_5_2_FB[] = { &K_M_B_1_7_FB, &K_M_B_1_9_FB, &O_M_B_1_4_FB, &O_M_H_1_3_FB, &O_W_B_1_14_FB, NULL };
static StSTROBJ *BLOCK1_2_1_S[] = { &K_M_B_1_7_S, &O_M_H_1_0_S, NULL };
static StSTROBJ *BLOCK1_2_2_S[] = { &O_M_H_1_2_S, &K_M_B_1_8_S, NULL };
static StSTROBJ *BLOCK1_3_1_S[] = { &K_M_B_1_9_S, &O_M_H_1_5_S, &O_W_B_1_12_S, NULL };
static StSTROBJ *BLOCK1_3_2_S[] = { &K_M_B_1_8_S, &O_W_B_1_14_S, &O_W_B_1_11_S, NULL };
static StSTROBJ *BLOCK1_4_1_S[] = { &K_M_B_1_6_S, &K_M_B_1_7_S, &K_M_B_1_8_S, &K_M_B_1_9_S, NULL };
static StSTROBJ *BLOCK1_4_2_S[] = { &K_M_B_1_6_S, &K_M_B_1_7_S, &O_W_B_1_11_S, &O_W_B_1_13_S, NULL };
static StSTROBJ *BLOCK1_5_1_S[] = { &O_M_B_1_1_S, &K_M_B_1_8_S, &O_W_H_1_10_S, &O_W_B_1_13_S, &O_W_B_1_12_S, NULL };
static StSTROBJ *BLOCK1_5_2_S[] = { &K_M_B_1_7_S, &K_M_B_1_9_S, &O_M_B_1_4_S, &O_M_H_1_3_S, &O_W_B_1_14_S, NULL };
static StSTROBJ *BLOCK2_2_1_F[] = { &K_M_B_2_3_F, &O_W_B_2_12_F, NULL };
static StSTROBJ *BLOCK2_3_1_F[] = { &K_M_B_2_3_F, &O_M_B_2_7_F, &O_W_H_2_14_F, NULL };
static StSTROBJ *BLOCK2_3_2_F[] = { &O_M_B_2_1_F, &K_M_B_2_4_F, &K_M_B_2_9_F, NULL };
static StSTROBJ *BLOCK2_4_1_F[] = { &O_M_B_2_6_F, &K_M_B_2_9_F, &O_W_B_2_10_F, &O_W_H_2_14_F, NULL };
static StSTROBJ *BLOCK2_5_1_F[] = { &O_M_B_2_2_F, &O_M_B_2_8_F, &O_W_B_2_10_F, &O_W_B_2_12_F, &O_W_H_2_14_F, NULL };
static StSTROBJ *BLOCK2_5_2_F[] = { &O_M_H_2_0_F, &K_M_B_2_4_F, &O_M_B_2_5_F, &O_W_H_2_11_F, &O_W_B_2_13_F, NULL };
static StSTROBJ *BLOCK2_6_1_F[] = { &O_M_B_2_1_F, &O_M_B_2_6_F, &O_M_B_2_7_F, &O_M_B_2_8_F, &O_W_B_2_12_F, &O_W_B_2_13_F, NULL };
static StSTROBJ *BLOCK2_6_2_F[] = { &O_M_B_2_1_F, &K_M_B_2_3_F, &K_M_B_2_4_F, &K_M_B_2_9_F, &O_W_H_2_11_F, &O_W_B_2_12_F, NULL };
static StSTROBJ *BLOCK2_7_1_F[] = {
    &O_M_H_2_0_F, &O_M_B_2_2_F, &K_M_B_2_3_F, &O_M_B_2_5_F, &O_M_B_2_8_F, &O_W_B_2_10_F, &O_W_B_2_13_F, NULL
};
static StSTROBJ *BLOCK2_7_2_F[] = {
    &O_M_B_2_2_F, &K_M_B_2_3_F, &O_M_B_2_7_F, &K_M_B_2_9_F, &O_W_H_2_11_F, &O_W_B_2_12_F, &O_W_H_2_14_F, NULL
};
static StSTROBJ *BLOCK2_2_1_R[] = { &K_M_B_2_3_R, &O_W_B_2_12_R, NULL };
static StSTROBJ *BLOCK2_3_1_R[] = { &K_M_B_2_3_R, &O_M_B_2_7_R, &O_W_H_2_14_R, NULL };
static StSTROBJ *BLOCK2_3_2_R[] = { &O_M_B_2_1_R, &K_M_B_2_4_R, &K_M_B_2_9_R, NULL };
static StSTROBJ *BLOCK2_4_1_R[] = { &O_M_B_2_6_R, &K_M_B_2_9_R, &O_W_B_2_10_R, &O_W_H_2_14_R, NULL };
static StSTROBJ *BLOCK2_5_1_R[] = { &O_M_B_2_2_R, &O_M_B_2_8_R, &O_W_B_2_10_R, &O_W_B_2_12_R, &O_W_H_2_14_R, NULL };
static StSTROBJ *BLOCK2_5_2_R[] = { &O_M_H_2_0_R, &K_M_B_2_4_R, &O_M_B_2_5_R, &O_W_H_2_11_R, &O_W_B_2_13_R, NULL };
static StSTROBJ *BLOCK2_6_1_R[] = { &O_M_B_2_1_R, &O_M_B_2_6_R, &O_M_B_2_7_R, &O_M_B_2_8_R, &O_W_B_2_12_R, &O_W_B_2_13_R, NULL };
static StSTROBJ *BLOCK2_6_2_R[] = { &O_M_B_2_1_R, &K_M_B_2_3_R, &K_M_B_2_4_R, &K_M_B_2_9_R, &O_W_H_2_11_R, &O_W_B_2_12_R, NULL };
static StSTROBJ *BLOCK2_7_1_R[] = {
    &O_M_H_2_0_R, &O_M_B_2_2_R, &K_M_B_2_3_R, &O_M_B_2_5_R, &O_M_B_2_8_R, &O_W_B_2_10_R, &O_W_B_2_13_R, NULL
};
static StSTROBJ *BLOCK2_7_2_R[] = {
    &O_M_B_2_2_R, &K_M_B_2_3_R, &O_M_B_2_7_R, &K_M_B_2_9_R, &O_W_H_2_11_R, &O_W_B_2_12_R, &O_W_H_2_14_R, NULL
};
static StSTROBJ *BLOCK2_2_1_FB[] = { &K_M_B_2_3_FB, &O_W_B_2_12_FB, NULL };
static StSTROBJ *BLOCK2_3_1_FB[] = { &K_M_B_2_3_FB, &O_M_B_2_7_FB, &O_W_H_2_14_FB, NULL };
static StSTROBJ *BLOCK2_3_2_FB[] = { &O_M_B_2_1_FB, &K_M_B_2_4_FB, &K_M_B_2_9_FB, NULL };
static StSTROBJ *BLOCK2_4_1_FB[] = { &O_M_B_2_6_FB, &K_M_B_2_9_FB, &O_W_B_2_10_FB, &O_W_H_2_14_FB, NULL };
static StSTROBJ *BLOCK2_5_1_FB[] = { &O_M_B_2_2_FB, &O_M_B_2_8_FB, &O_W_B_2_10_FB, &O_W_B_2_12_FB, &O_W_H_2_14_FB, NULL };
static StSTROBJ *BLOCK2_5_2_FB[] = { &O_M_H_2_0_FB, &K_M_B_2_4_FB, &O_M_B_2_5_FB, &O_W_H_2_11_FB, &O_W_B_2_13_FB, NULL };
static StSTROBJ *BLOCK2_6_1_FB[] = { &O_M_B_2_1_FB, &O_M_B_2_6_FB, &O_M_B_2_7_FB, &O_M_B_2_8_FB, &O_W_B_2_12_FB, &O_W_B_2_13_FB, NULL };
static StSTROBJ *BLOCK2_6_2_FB[] = { &O_M_B_2_1_FB, &K_M_B_2_3_FB, &K_M_B_2_4_FB, &K_M_B_2_9_FB, &O_W_H_2_11_FB, &O_W_B_2_12_FB, NULL };
static StSTROBJ *BLOCK2_7_1_FB[] = {
    &O_M_H_2_0_FB, &O_M_B_2_2_FB, &K_M_B_2_3_FB, &O_M_B_2_5_FB, &O_M_B_2_8_FB, &O_W_B_2_10_FB, &O_W_B_2_13_FB,
    NULL
};
static StSTROBJ *BLOCK2_7_2_FB[] = {
    &O_M_B_2_2_FB, &K_M_B_2_3_FB, &O_M_B_2_7_FB, &K_M_B_2_9_FB, &O_W_H_2_11_FB, &O_W_B_2_12_FB, &O_W_H_2_14_FB,
    NULL
};
static StSTROBJ *BLOCK2_2_1_S[] = { &K_M_B_2_3_S, &O_W_B_2_12_S, NULL };
static StSTROBJ *BLOCK2_3_1_S[] = { &K_M_B_2_3_S, &O_M_B_2_7_S, &O_W_H_2_14_S, NULL };
static StSTROBJ *BLOCK2_3_2_S[] = { &O_M_B_2_1_S, &K_M_B_2_4_S, &K_M_B_2_9_S, NULL };
static StSTROBJ *BLOCK2_4_1_S[] = { &O_M_B_2_6_S, &K_M_B_2_9_S, &O_W_B_2_10_S, &O_W_H_2_14_S, NULL };
static StSTROBJ *BLOCK2_5_1_S[] = { &O_M_B_2_2_S, &O_M_B_2_8_S, &O_W_B_2_10_S, &O_W_B_2_12_S, &O_W_H_2_14_S, NULL };
static StSTROBJ *BLOCK2_5_2_S[] = { &O_M_H_2_0_S, &K_M_B_2_4_S, &O_M_B_2_5_S, &O_W_H_2_11_S, &O_W_B_2_13_S, NULL };
static StSTROBJ *BLOCK2_6_1_S[] = { &O_M_B_2_1_S, &O_M_B_2_6_S, &O_M_B_2_7_S, &O_M_B_2_8_S, &O_W_B_2_12_S, &O_W_B_2_13_S, NULL };
static StSTROBJ *BLOCK2_6_2_S[] = { &O_M_B_2_1_S, &K_M_B_2_3_S, &K_M_B_2_4_S, &K_M_B_2_9_S, &O_W_H_2_11_S, &O_W_B_2_12_S, NULL };
static StSTROBJ *BLOCK2_7_1_S[] = {
    &O_M_H_2_0_S, &O_M_B_2_2_S, &K_M_B_2_3_S, &O_M_B_2_5_S, &O_M_B_2_8_S, &O_W_B_2_10_S, &O_W_B_2_13_S, NULL
};
static StSTROBJ *BLOCK2_7_2_S[] = {
    &O_M_B_2_2_S, &K_M_B_2_3_S, &O_M_B_2_7_S, &K_M_B_2_9_S, &O_W_H_2_11_S, &O_W_B_2_12_S, &O_W_H_2_14_S, NULL
};
static StSTROBJ *BLOCK3_4_1_F[] = { &O_W_H_3_11_F, &O_W_H_3_12_F, &O_W_H_3_13_F, &O_W_H_3_14_F, NULL };
static StSTROBJ *BLOCK3_5_1_F[] = { &O_W_H_3_8_F, &O_W_H_3_12_F, &O_M_H_3_0_F, &O_M_B_3_5_F, &O_M_B_3_6_F, NULL };
static StSTROBJ *BLOCK3_5_2_F[] = { &O_W_B_3_10_F, &O_W_H_3_11_F, &O_M_B_3_1_F, &O_M_B_3_2_F, &O_M_B_3_6_F, NULL };
static StSTROBJ *BLOCK3_6_1_F[] = { &O_W_B_3_9_F, &O_M_H_3_0_F, &O_M_B_3_1_F, &O_M_B_3_7_F, &K_M_B_3_4_F, &O_M_H_3_3_F, NULL };
static StSTROBJ *BLOCK3_6_2_F[] = { &O_W_H_3_14_F, &O_M_B_3_5_F, &K_M_B_3_4_F, &O_M_B_3_6_F, &O_W_B_3_9_F, &O_M_H_3_3_F, NULL };
static StSTROBJ *BLOCK3_6_3_F[] = { &K_M_B_3_4_F, &O_M_B_3_5_F, &O_M_B_3_6_F, &O_M_B_3_7_F, &O_W_H_3_11_F, &O_W_H_3_12_F, NULL };
static StSTROBJ *BLOCK3_7_1_F[] = { &O_W_H_3_8_F, &O_W_H_3_13_F, &K_M_B_3_4_F, &O_M_B_3_1_F, &O_W_H_3_12_F, &O_M_H_3_0_F, NULL };
static StSTROBJ *BLOCK3_7_2_F[] = { &O_W_H_3_11_F, &O_W_H_3_14_F, &O_M_B_3_2_F, &O_M_H_3_3_F, &K_M_B_3_4_F, &O_M_B_3_5_F, NULL };
static StSTROBJ *BLOCK3_4_1_R[] = { &O_W_H_3_11_R, &O_W_H_3_12_R, &O_W_H_3_13_R, &O_W_H_3_14_R, NULL };
static StSTROBJ *BLOCK3_5_1_R[] = { &O_W_H_3_8_R, &O_W_H_3_12_R, &O_M_H_3_0_R, &O_M_B_3_5_R, &O_M_B_3_6_R, NULL };
static StSTROBJ *BLOCK3_5_2_R[] = { &O_W_B_3_10_R, &O_W_H_3_11_R, &O_M_B_3_1_R, &O_M_B_3_2_R, &O_M_B_3_6_R, NULL };
static StSTROBJ *BLOCK3_6_1_R[] = { &O_W_B_3_9_R, &O_M_H_3_0_R, &O_M_B_3_1_R, &O_M_B_3_7_R, &K_M_B_3_4_R, &O_M_H_3_3_R, NULL };
static StSTROBJ *BLOCK3_6_2_R[] = { &O_W_H_3_14_R, &O_M_B_3_5_R, &K_M_B_3_4_R, &O_M_B_3_6_R, &O_W_B_3_9_R, &O_M_H_3_3_R, NULL };
static StSTROBJ *BLOCK3_6_3_R[] = { &K_M_B_3_4_R, &O_M_B_3_5_R, &O_M_B_3_6_R, &O_M_B_3_7_R, &O_W_H_3_11_R, &O_W_H_3_12_R, NULL };
static StSTROBJ *BLOCK3_7_1_R[] = { &O_W_H_3_8_R, &O_W_H_3_13_R, &K_M_B_3_4_R, &O_M_B_3_1_R, &O_W_H_3_12_R, &O_M_H_3_0_R, NULL };
static StSTROBJ *BLOCK3_7_2_R[] = { &O_W_H_3_11_R, &O_W_H_3_14_R, &O_M_B_3_2_R, &O_M_H_3_3_R, &K_M_B_3_4_R, &O_M_B_3_5_R, NULL };
static StSTROBJ *BLOCK3_4_1_FB[] = { &O_W_H_3_11_FB, &O_W_H_3_12_FB, &O_W_H_3_13_FB, &O_W_H_3_14_FB, NULL };
static StSTROBJ *BLOCK3_5_1_FB[] = { &O_W_H_3_8_FB, &O_W_H_3_12_FB, &O_M_H_3_0_FB, &O_M_B_3_5_FB, &O_M_B_3_6_FB, NULL };
static StSTROBJ *BLOCK3_5_2_FB[] = { &O_W_B_3_10_FB, &O_W_H_3_11_FB, &O_M_B_3_1_FB, &O_M_B_3_2_FB, &O_M_B_3_6_FB, NULL };
static StSTROBJ *BLOCK3_6_1_FB[] = { &O_W_B_3_9_FB, &O_M_H_3_0_FB, &O_M_B_3_1_FB, &O_M_B_3_7_FB, &K_M_B_3_4_FB, &O_M_H_3_3_FB, NULL };
static StSTROBJ *BLOCK3_6_2_FB[] = { &O_W_H_3_14_FB, &O_M_B_3_5_FB, &K_M_B_3_4_FB, &O_M_B_3_6_FB, &O_W_B_3_9_FB, &O_M_H_3_3_FB, NULL };
static StSTROBJ *BLOCK3_6_3_FB[] = { &K_M_B_3_4_FB, &O_M_B_3_5_FB, &O_M_B_3_6_FB, &O_M_B_3_7_FB, &O_W_H_3_11_FB, &O_W_H_3_12_FB, NULL };
static StSTROBJ *BLOCK3_7_1_FB[] = { &O_W_H_3_8_FB, &O_W_H_3_13_FB, &K_M_B_3_4_FB, &O_M_B_3_1_FB, &O_W_H_3_12_FB, &O_M_H_3_0_FB, NULL };
static StSTROBJ *BLOCK3_7_2_FB[] = { &O_W_H_3_11_FB, &O_W_H_3_14_FB, &O_M_B_3_2_FB, &O_M_H_3_3_FB, &K_M_B_3_4_FB, &O_M_B_3_5_FB, NULL };
static StSTROBJ *BLOCK3_4_1_S[] = { &O_W_H_3_11_S, &O_W_H_3_12_S, &O_W_H_3_13_S, &O_W_H_3_14_S, NULL };
static StSTROBJ *BLOCK3_5_1_S[] = { &O_W_H_3_8_S, &O_W_H_3_12_S, &O_M_H_3_0_S, &O_M_B_3_5_S, &O_M_B_3_6_S, NULL };
static StSTROBJ *BLOCK3_5_2_S[] = { &O_W_B_3_10_S, &O_W_H_3_11_S, &O_M_B_3_1_S, &O_M_B_3_2_S, &O_M_B_3_6_S, NULL };
static StSTROBJ *BLOCK3_6_1_S[] = { &O_W_B_3_9_S, &O_M_H_3_0_S, &O_M_B_3_1_S, &O_M_B_3_7_S, &K_M_B_3_4_S, &O_M_H_3_3_S, NULL };
static StSTROBJ *BLOCK3_6_2_S[] = { &O_W_H_3_14_S, &O_M_B_3_5_S, &K_M_B_3_4_S, &O_M_B_3_6_S, &O_W_B_3_9_S, &O_M_H_3_3_S, NULL };
static StSTROBJ *BLOCK3_6_3_S[] = { &K_M_B_3_4_S, &O_M_B_3_5_S, &O_M_B_3_6_S, &O_M_B_3_7_S, &O_W_H_3_11_S, &O_W_H_3_12_S, NULL };
static StSTROBJ *BLOCK3_7_1_S[] = { &O_W_H_3_8_S, &O_W_H_3_13_S, &K_M_B_3_4_S, &O_M_B_3_1_S, &O_W_H_3_12_S, &O_M_H_3_0_S, NULL };
static StSTROBJ *BLOCK3_7_2_S[] = { &O_W_H_3_11_S, &O_W_H_3_14_S, &O_M_B_3_2_S, &O_M_H_3_3_S, &K_M_B_3_4_S, &O_M_B_3_5_S, NULL };
static StSTROBJ *BLOCK3_4_1_4W[] = { &O_W_H_3_11_4W, &O_W_H_3_12_4W, &O_W_H_3_13_4W, &O_W_H_3_14_4W, NULL };
static StSTROBJ *BLOCK3_5_1_4W[] = { &O_W_H_3_8_4W, &O_W_H_3_12_4W, &O_M_H_3_0_4W, &O_M_B_3_5_4W, &O_M_B_3_6_4W, NULL };
static StSTROBJ *BLOCK3_5_2_4W[] = { &O_W_B_3_10_4W, &O_W_H_3_11_4W, &O_M_B_3_1_4W, &O_M_B_3_2_4W, &O_M_B_3_6_4W, NULL };
static StSTROBJ *BLOCK3_6_1_4W[] = { &O_W_B_3_9_4W, &O_M_H_3_0_4W, &O_M_B_3_1_4W, &O_M_B_3_7_4W, &K_M_B_3_4_4W, &O_M_H_3_3_4W, NULL };
static StSTROBJ *BLOCK3_6_2_4W[] = { &O_W_H_3_14_4W, &O_M_B_3_5_4W, &K_M_B_3_4_4W, &O_M_B_3_6_4W, &O_W_B_3_9_4W, &O_M_H_3_3_4W, NULL };
static StSTROBJ *BLOCK3_6_3_4W[] = { &K_M_B_3_4_4W, &O_M_B_3_5_4W, &O_M_B_3_6_4W, &O_M_B_3_7_4W, &O_W_H_3_11_4W, &O_W_H_3_12_4W, NULL };
static StSTROBJ *BLOCK3_7_1_4W[] = { &O_W_H_3_8_4W, &O_W_H_3_13_4W, &K_M_B_3_4_4W, &O_M_B_3_1_4W, &O_W_H_3_12_4W, &O_M_H_3_0_4W, NULL };
static StSTROBJ *BLOCK3_7_2_4W[] = { &O_W_H_3_11_4W, &O_W_H_3_14_4W, &O_M_B_3_2_4W, &O_M_H_3_3_4W, &K_M_B_3_4_4W, &O_M_B_3_5_4W, NULL };
static StSTROBJ *BLOCK3_4_1_MIX[] = { &O_W_H_3_11_MIX, &O_W_H_3_12_MIX, &O_W_H_3_13_MIX, &O_W_H_3_14_MIX, NULL };
static StSTROBJ *BLOCK3_5_1_MIX[] = { &O_W_H_3_8_MIX, &O_W_H_3_12_MIX, &O_M_H_3_0_MIX, &O_M_B_3_5_MIX, &O_M_B_3_6_MIX, NULL };
static StSTROBJ *BLOCK3_5_2_MIX[] = { &O_W_B_3_10_MIX, &O_W_H_3_11_MIX, &O_M_B_3_1_MIX, &O_M_B_3_2_MIX, &O_M_B_3_6_MIX, NULL };
static StSTROBJ *BLOCK3_6_1_MIX[] = { &O_W_B_3_9_MIX, &O_M_H_3_0_MIX, &O_M_B_3_1_MIX, &O_M_B_3_7_MIX, &K_M_B_3_4_MIX, &O_M_H_3_3_MIX, NULL };
static StSTROBJ *BLOCK3_6_2_MIX[] = { &O_W_H_3_14_MIX, &O_M_B_3_5_MIX, &K_M_B_3_4_MIX, &O_M_B_3_6_MIX, &O_W_B_3_9_MIX, &O_M_H_3_3_MIX, NULL };
static StSTROBJ *BLOCK3_6_3_MIX[] = { &K_M_B_3_4_MIX, &O_M_B_3_5_MIX, &O_M_B_3_6_MIX, &O_M_B_3_7_MIX, &O_W_H_3_11_MIX, &O_W_H_3_12_MIX, NULL };
static StSTROBJ *BLOCK3_7_1_MIX[] = { &O_W_H_3_8_MIX, &O_W_H_3_13_MIX, &K_M_B_3_4_MIX, &O_M_B_3_1_MIX, &O_W_H_3_12_MIX, &O_M_H_3_0_MIX, NULL };
static StSTROBJ *BLOCK3_7_2_MIX[] = { &O_W_H_3_11_MIX, &O_W_H_3_14_MIX, &O_M_B_3_2_MIX, &O_M_H_3_3_MIX, &K_M_B_3_4_MIX, &O_M_B_3_5_MIX, NULL };
static StSTROBJ *BLOCK4_4_1_F_R[] = { &O_M_B_4_0_F_R, &O_M_B_4_2_F_R, &O_M_B_4_5_F_R, &K_M_B_4_10_F_R, NULL };
static StSTROBJ *BLOCK4_4_2_F_R[] = { &O_M_B_4_1_F_R, &K_M_B_4_9_F_R, &O_W_H_4_12_F_R, &O_W_H_4_13_F_R, NULL };
static StSTROBJ *BLOCK4_5_1_F_R[] = { &O_M_B_4_3_F_R, &O_M_B_4_6_F_R, &O_M_B_4_8_F_R, &O_W_H_4_11_F_R, &O_W_H_4_13_F_R, NULL };
static StSTROBJ *BLOCK4_6_1_F_R[] = { &O_M_B_4_0_F_R, &O_M_B_4_1_F_R, &O_M_B_4_5_F_R, &O_M_B_4_6_F_R, &O_M_B_4_8_F_R, &O_W_H_4_11_F_R, NULL };
static StSTROBJ *BLOCK4_6_2_F_R[] = { &O_M_B_4_1_F_R, &O_M_B_4_3_F_R, &O_M_B_4_5_F_R, &O_M_B_4_7_F_R, &K_M_B_4_9_F_R, &O_W_H_4_12_F_R, NULL };
static StSTROBJ *BLOCK4_6_3_F_R[] = { &O_M_B_4_0_F_R, &O_M_B_4_2_F_R, &O_M_B_4_4_F_R, &O_M_B_4_8_F_R, &K_M_B_4_10_F_R, &O_W_H_4_13_F_R, NULL };
static StSTROBJ *BLOCK4_6_4_F_R[] = { &O_M_B_4_4_F_R, &O_M_B_4_5_F_R, &K_M_B_4_9_F_R, &K_M_B_4_10_F_R, &O_W_H_4_12_F_R, &O_W_H_4_13_F_R, NULL };
static StSTROBJ *BLOCK4_7_1_F_R[] = {
    &O_M_B_4_0_F_R, &O_M_B_4_2_F_R, &O_M_B_4_5_F_R, &O_M_B_4_6_F_R, &K_M_B_4_9_F_R, &O_W_H_4_11_F_R,
    &O_W_H_4_12_F_R, NULL
};
static StSTROBJ *BLOCK4_7_2_F_R[] = {
    &O_M_B_4_1_F_R, &O_M_B_4_3_F_R, &O_M_B_4_7_F_R, &O_M_B_4_8_F_R, &K_M_B_4_10_F_R, &O_W_H_4_11_F_R,
    &O_W_H_4_13_F_R, NULL
};
static StSTROBJ *BLOCK4_4_1_F_S[] = { &O_M_B_4_0_F_S, &O_M_B_4_2_F_S, &O_M_B_4_5_F_S, &K_M_B_4_10_F_S, NULL };
static StSTROBJ *BLOCK4_4_2_F_S[] = { &O_M_B_4_1_F_S, &K_M_B_4_9_F_S, &O_W_H_4_12_F_S, &O_W_H_4_13_F_S, NULL };
static StSTROBJ *BLOCK4_5_1_F_S[] = { &O_M_B_4_3_F_S, &O_M_B_4_6_F_S, &O_M_B_4_8_F_S, &O_W_H_4_11_F_S, &O_W_H_4_13_F_S, NULL };
static StSTROBJ *BLOCK4_6_1_F_S[] = { &O_M_B_4_0_F_S, &O_M_B_4_1_F_S, &O_M_B_4_5_F_S, &O_M_B_4_6_F_S, &O_M_B_4_8_F_S, &O_W_H_4_11_F_S, NULL };
static StSTROBJ *BLOCK4_6_2_F_S[] = { &O_M_B_4_1_F_S, &O_M_B_4_3_F_S, &O_M_B_4_5_F_S, &O_M_B_4_7_F_S, &K_M_B_4_9_F_S, &O_W_H_4_12_F_S, NULL };
static StSTROBJ *BLOCK4_6_3_F_S[] = { &O_M_B_4_0_F_S, &O_M_B_4_2_F_S, &O_M_B_4_4_F_S, &O_M_B_4_8_F_S, &K_M_B_4_10_F_S, &O_W_H_4_13_F_S, NULL };
static StSTROBJ *BLOCK4_6_4_F_S[] = { &O_M_B_4_4_F_S, &O_M_B_4_5_F_S, &K_M_B_4_9_F_S, &K_M_B_4_10_F_S, &O_W_H_4_12_F_S, &O_W_H_4_13_F_S, NULL };
static StSTROBJ *BLOCK4_7_1_F_S[] = {
    &O_M_B_4_0_F_S, &O_M_B_4_2_F_S, &O_M_B_4_5_F_S, &O_M_B_4_6_F_S, &K_M_B_4_9_F_S, &O_W_H_4_11_F_S,
    &O_W_H_4_12_F_S, NULL
};
static StSTROBJ *BLOCK4_7_2_F_S[] = {
    &O_M_B_4_1_F_S, &O_M_B_4_3_F_S, &O_M_B_4_7_F_S, &O_M_B_4_8_F_S, &K_M_B_4_10_F_S, &O_W_H_4_11_F_S,
    &O_W_H_4_13_F_S, NULL
};
static StSTROBJ *BLOCK4_4_1_R_FB[] = { &O_M_B_4_0_R_FB, &O_M_B_4_2_R_FB, &O_M_B_4_5_R_FB, &K_M_B_4_10_R_FB, NULL };
static StSTROBJ *BLOCK4_4_2_R_FB[] = { &O_M_B_4_1_R_FB, &K_M_B_4_9_R_FB, &O_W_H_4_12_R_FB, &O_W_H_4_13_R_FB, NULL };
static StSTROBJ *BLOCK4_5_1_R_FB[] = { &O_M_B_4_3_R_FB, &O_M_B_4_6_R_FB, &O_M_B_4_8_R_FB, &O_W_H_4_11_R_FB, &O_W_H_4_13_R_FB, NULL };
static StSTROBJ *BLOCK4_6_1_R_FB[] = {
    &O_M_B_4_0_R_FB, &O_M_B_4_1_R_FB, &O_M_B_4_5_R_FB, &O_M_B_4_6_R_FB, &O_M_B_4_8_R_FB, &O_W_H_4_11_R_FB, NULL
};
static StSTROBJ *BLOCK4_6_2_R_FB[] = {
    &O_M_B_4_1_R_FB, &O_M_B_4_3_R_FB, &O_M_B_4_5_R_FB, &O_M_B_4_7_R_FB, &K_M_B_4_9_R_FB, &O_W_H_4_12_R_FB, NULL
};
static StSTROBJ *BLOCK4_6_3_R_FB[] = {
    &O_M_B_4_0_R_FB, &O_M_B_4_2_R_FB, &O_M_B_4_4_R_FB, &O_M_B_4_8_R_FB, &K_M_B_4_10_R_FB, &O_W_H_4_13_R_FB, NULL
};
static StSTROBJ *BLOCK4_6_4_R_FB[] = {
    &O_M_B_4_4_R_FB, &O_M_B_4_5_R_FB, &K_M_B_4_9_R_FB, &K_M_B_4_10_R_FB, &O_W_H_4_12_R_FB, &O_W_H_4_13_R_FB, NULL
};
static StSTROBJ *BLOCK4_7_1_R_FB[] = {
    &O_M_B_4_0_R_FB, &O_M_B_4_2_R_FB, &O_M_B_4_5_R_FB, &O_M_B_4_6_R_FB, &K_M_B_4_9_R_FB, &O_W_H_4_11_R_FB,
    &O_W_H_4_12_R_FB, NULL
};
static StSTROBJ *BLOCK4_7_2_R_FB[] = {
    &O_M_B_4_1_R_FB, &O_M_B_4_3_R_FB, &O_M_B_4_7_R_FB, &O_M_B_4_8_R_FB, &K_M_B_4_10_R_FB, &O_W_H_4_11_R_FB,
    &O_W_H_4_13_R_FB, NULL
};
static StSTROBJ *BLOCK4_4_1_R_S[] = { &O_M_B_4_0_R_S, &O_M_B_4_2_R_S, &O_M_B_4_5_R_S, &K_M_B_4_10_R_S, NULL };
static StSTROBJ *BLOCK4_4_2_R_S[] = { &O_M_B_4_1_R_S, &K_M_B_4_9_R_S, &O_W_H_4_12_R_S, &O_W_H_4_13_R_S, NULL };
static StSTROBJ *BLOCK4_5_1_R_S[] = { &O_M_B_4_3_R_S, &O_M_B_4_6_R_S, &O_M_B_4_8_R_S, &O_W_H_4_11_R_S, &O_W_H_4_13_R_S, NULL };
static StSTROBJ *BLOCK4_6_1_R_S[] = { &O_M_B_4_0_R_S, &O_M_B_4_1_R_S, &O_M_B_4_5_R_S, &O_M_B_4_6_R_S, &O_M_B_4_8_R_S, &O_W_H_4_11_R_S, NULL };
static StSTROBJ *BLOCK4_6_2_R_S[] = { &O_M_B_4_1_R_S, &O_M_B_4_3_R_S, &O_M_B_4_5_R_S, &O_M_B_4_7_R_S, &K_M_B_4_9_R_S, &O_W_H_4_12_R_S, NULL };
static StSTROBJ *BLOCK4_6_3_R_S[] = { &O_M_B_4_0_R_S, &O_M_B_4_2_R_S, &O_M_B_4_4_R_S, &O_M_B_4_8_R_S, &K_M_B_4_10_R_S, &O_W_H_4_13_R_S, NULL };
static StSTROBJ *BLOCK4_6_4_R_S[] = { &O_M_B_4_4_R_S, &O_M_B_4_5_R_S, &K_M_B_4_9_R_S, &K_M_B_4_10_R_S, &O_W_H_4_12_R_S, &O_W_H_4_13_R_S, NULL };
static StSTROBJ *BLOCK4_7_1_R_S[] = {
    &O_M_B_4_0_R_S, &O_M_B_4_2_R_S, &O_M_B_4_5_R_S, &O_M_B_4_6_R_S, &K_M_B_4_9_R_S, &O_W_H_4_11_R_S,
    &O_W_H_4_12_R_S, NULL
};
static StSTROBJ *BLOCK4_7_2_R_S[] = {
    &O_M_B_4_1_R_S, &O_M_B_4_3_R_S, &O_M_B_4_7_R_S, &O_M_B_4_8_R_S, &K_M_B_4_10_R_S, &O_W_H_4_11_R_S,
    &O_W_H_4_13_R_S, NULL
};
static StSTROBJ *BLOCK4_4_1_4W[] = { &O_M_B_4_0_4W, &O_M_B_4_2_4W, &O_M_B_4_5_4W, &K_M_B_4_10_4W, NULL };
static StSTROBJ *BLOCK4_4_2_4W[] = { &O_M_B_4_1_4W, &K_M_B_4_9_4W, &O_W_H_4_12_4W, &O_W_H_4_13_4W, NULL };
static StSTROBJ *BLOCK4_5_1_4W[] = { &O_M_B_4_3_4W, &O_M_B_4_6_4W, &O_M_B_4_8_4W, &O_W_H_4_11_4W, &O_W_H_4_13_4W, NULL };
static StSTROBJ *BLOCK4_6_1_4W[] = { &O_M_B_4_0_4W, &O_M_B_4_1_4W, &O_M_B_4_5_4W, &O_M_B_4_6_4W, &O_M_B_4_8_4W, &O_W_H_4_11_4W, NULL };
static StSTROBJ *BLOCK4_6_2_4W[] = { &O_M_B_4_1_4W, &O_M_B_4_3_4W, &O_M_B_4_5_4W, &O_M_B_4_7_4W, &K_M_B_4_9_4W, &O_W_H_4_12_4W, NULL };
static StSTROBJ *BLOCK4_6_3_4W[] = { &O_M_B_4_0_4W, &O_M_B_4_2_4W, &O_M_B_4_4_4W, &O_M_B_4_8_4W, &K_M_B_4_10_4W, &O_W_H_4_13_4W, NULL };
static StSTROBJ *BLOCK4_6_4_4W[] = { &O_M_B_4_4_4W, &O_M_B_4_5_4W, &K_M_B_4_9_4W, &K_M_B_4_10_4W, &O_W_H_4_12_4W, &O_W_H_4_13_4W, NULL };
static StSTROBJ *BLOCK4_7_1_4W[] = {
    &O_M_B_4_0_4W, &O_M_B_4_2_4W, &O_M_B_4_5_4W, &O_M_B_4_6_4W, &K_M_B_4_9_4W, &O_W_H_4_11_4W, &O_W_H_4_12_4W,
    NULL
};
static StSTROBJ *BLOCK4_7_2_4W[] = {
    &O_M_B_4_1_4W, &O_M_B_4_3_4W, &O_M_B_4_7_4W, &O_M_B_4_8_4W, &K_M_B_4_10_4W, &O_W_H_4_11_4W, &O_W_H_4_13_4W,
    NULL
};
static StSTROBJ *BLOCK4_4_1_MIX[] = { &O_M_B_4_0_MIX, &O_M_B_4_2_MIX, &O_M_B_4_5_MIX, &K_M_B_4_10_MIX, NULL };
static StSTROBJ *BLOCK4_4_2_MIX[] = { &O_M_B_4_1_MIX, &K_M_B_4_9_MIX, &O_W_H_4_12_MIX, &O_W_H_4_13_MIX, NULL };
static StSTROBJ *BLOCK4_5_1_MIX[] = { &O_M_B_4_3_MIX, &O_M_B_4_6_MIX, &O_M_B_4_8_MIX, &O_W_H_4_11_MIX, &O_W_H_4_13_MIX, NULL };
static StSTROBJ *BLOCK4_6_1_MIX[] = { &O_M_B_4_0_MIX, &O_M_B_4_1_MIX, &O_M_B_4_5_MIX, &O_M_B_4_6_MIX, &O_M_B_4_8_MIX, &O_W_H_4_11_MIX, NULL };
static StSTROBJ *BLOCK4_6_2_MIX[] = { &O_M_B_4_1_MIX, &O_M_B_4_3_MIX, &O_M_B_4_5_MIX, &O_M_B_4_7_MIX, &K_M_B_4_9_MIX, &O_W_H_4_12_MIX, NULL };
static StSTROBJ *BLOCK4_6_3_MIX[] = { &O_M_B_4_0_MIX, &O_M_B_4_2_MIX, &O_M_B_4_4_MIX, &O_M_B_4_8_MIX, &K_M_B_4_10_MIX, &O_W_H_4_13_MIX, NULL };
static StSTROBJ *BLOCK4_6_4_MIX[] = { &O_M_B_4_4_MIX, &O_M_B_4_5_MIX, &K_M_B_4_9_MIX, &K_M_B_4_10_MIX, &O_W_H_4_12_MIX, &O_W_H_4_13_MIX, NULL };
static StSTROBJ *BLOCK4_7_1_MIX[] = {
    &O_M_B_4_0_MIX, &O_M_B_4_2_MIX, &O_M_B_4_5_MIX, &O_M_B_4_6_MIX, &K_M_B_4_9_MIX, &O_W_H_4_11_MIX,
    &O_W_H_4_12_MIX, NULL
};
static StSTROBJ *BLOCK4_7_2_MIX[] = {
    &O_M_B_4_1_MIX, &O_M_B_4_3_MIX, &O_M_B_4_7_MIX, &O_M_B_4_8_MIX, &K_M_B_4_10_MIX, &O_W_H_4_11_MIX,
    &O_W_H_4_13_MIX, NULL
};
static StSTROBJ *BLOCK4_D_DOG[] = { &D_DOG, NULL };
static StSTROBJ *BLOCK5_6_1_MIX1[] = {
    &O_M_H_5_0_MIX1, &K_M_B_5_3_MIX1, &K_M_B_5_4_MIX1, &O_M_B_5_7_MIX1, &K_M_B_5_9_MIX1, &O_W_B_5_11_MIX1, NULL
};
static StSTROBJ *BLOCK5_6_2_MIX1[] = {
    &O_M_H_5_0_MIX1, &O_M_H_5_2_MIX1, &K_M_B_5_4_MIX1, &O_M_B_5_5_MIX1, &O_M_B_5_8_MIX1, &O_W_H_5_12_MIX1, NULL
};
static StSTROBJ *BLOCK5_6_3_MIX1[] = {
    &O_M_B_5_1_MIX1, &K_M_B_5_3_MIX1, &O_M_B_5_5_MIX1, &O_M_B_5_6_MIX1, &K_M_B_5_9_MIX1, &O_W_H_5_12_MIX1, NULL
};
static StSTROBJ *BLOCK5_6_4_MIX1[] = {
    &O_M_B_5_1_MIX1, &O_M_H_5_2_MIX1, &O_M_B_5_5_MIX1, &O_W_H_5_10_MIX1, &O_W_B_5_11_MIX1, &O_W_B_5_13_MIX1, NULL
};
static StSTROBJ *BLOCK5_6_5_MIX1[] = {
    &O_M_H_5_2_MIX1, &O_M_B_5_5_MIX1, &O_M_B_5_8_MIX1, &K_M_B_5_9_MIX1, &O_W_B_5_13_MIX1, &O_W_B_5_14_MIX1, NULL
};
static StSTROBJ *BLOCK5_7_1_MIX1[] = {
    &O_M_H_5_0_MIX1, &O_M_B_5_1_MIX1, &O_M_H_5_2_MIX1, &K_M_B_5_3_MIX1, &O_M_B_5_5_MIX1, &O_M_B_5_6_MIX1,
    &O_M_B_5_7_MIX1, NULL
};
static StSTROBJ *BLOCK5_7_2_MIX1[] = {
    &O_M_B_5_1_MIX1, &K_M_B_5_3_MIX1, &O_M_B_5_7_MIX1, &K_M_B_5_9_MIX1, &O_W_H_5_10_MIX1, &O_W_B_5_11_MIX1,
    &O_W_H_5_12_MIX1, NULL
};
static StSTROBJ *BLOCK5_7_3_MIX1[] = {
    &K_M_B_5_3_MIX1, &K_M_B_5_4_MIX1, &O_M_B_5_8_MIX1, &K_M_B_5_9_MIX1, &O_W_H_5_12_MIX1, &O_W_B_5_13_MIX1,
    &O_W_B_5_14_MIX1, NULL
};
static StSTROBJ *BLOCK5_6_1_MIX2[] = {
    &O_M_H_5_0_MIX2, &K_M_B_5_3_MIX2, &K_M_B_5_4_MIX2, &O_M_B_5_7_MIX2, &K_M_B_5_9_MIX2, &O_W_B_5_11_MIX2, NULL
};
static StSTROBJ *BLOCK5_6_2_MIX2[] = {
    &O_M_H_5_0_MIX2, &O_M_H_5_2_MIX2, &K_M_B_5_4_MIX2, &O_M_B_5_5_MIX2, &O_M_B_5_8_MIX2, &O_W_H_5_12_MIX2, NULL
};
static StSTROBJ *BLOCK5_6_3_MIX2[] = {
    &O_M_B_5_1_MIX2, &K_M_B_5_3_MIX2, &O_M_B_5_5_MIX2, &O_M_B_5_6_MIX2, &K_M_B_5_9_MIX2, &O_W_H_5_12_MIX2, NULL
};
static StSTROBJ *BLOCK5_6_4_MIX2[] = {
    &O_M_B_5_1_MIX2, &O_M_H_5_2_MIX2, &O_M_B_5_5_MIX2, &O_W_H_5_10_MIX2, &O_W_B_5_11_MIX2, &O_W_B_5_13_MIX2, NULL
};
static StSTROBJ *BLOCK5_6_5_MIX2[] = {
    &O_M_H_5_2_MIX2, &O_M_B_5_5_MIX2, &O_M_B_5_8_MIX2, &K_M_B_5_9_MIX2, &O_W_B_5_13_MIX2, &O_W_B_5_14_MIX2, NULL
};
static StSTROBJ *BLOCK5_7_1_MIX2[] = {
    &O_M_H_5_0_MIX2, &O_M_B_5_1_MIX2, &O_M_H_5_2_MIX2, &K_M_B_5_3_MIX2, &O_M_B_5_5_MIX2, &O_M_B_5_6_MIX2,
    &O_M_B_5_7_MIX2, NULL
};
static StSTROBJ *BLOCK5_7_2_MIX2[] = {
    &O_M_B_5_1_MIX2, &K_M_B_5_3_MIX2, &O_M_B_5_7_MIX2, &K_M_B_5_9_MIX2, &O_W_H_5_10_MIX2, &O_W_B_5_11_MIX2,
    &O_W_H_5_12_MIX2, NULL
};
static StSTROBJ *BLOCK5_7_3_MIX2[] = {
    &K_M_B_5_3_MIX2, &K_M_B_5_4_MIX2, &O_M_B_5_8_MIX2, &K_M_B_5_9_MIX2, &O_W_H_5_12_MIX2, &O_W_B_5_13_MIX2,
    &O_W_B_5_14_MIX2, NULL
};
static StSTROBJ *BLOCK5_6_1_MIX3[] = {
    &O_M_H_5_0_MIX3, &K_M_B_5_3_MIX3, &K_M_B_5_4_MIX3, &O_M_B_5_7_MIX3, &K_M_B_5_9_MIX3, &O_W_B_5_11_MIX3, NULL
};
static StSTROBJ *BLOCK5_6_2_MIX3[] = {
    &O_M_H_5_0_MIX3, &O_M_H_5_2_MIX3, &K_M_B_5_4_MIX3, &O_M_B_5_5_MIX3, &O_M_B_5_8_MIX3, &O_W_H_5_12_MIX3, NULL
};
static StSTROBJ *BLOCK5_6_3_MIX3[] = {
    &O_M_B_5_1_MIX3, &K_M_B_5_3_MIX3, &O_M_B_5_5_MIX3, &O_M_B_5_6_MIX3, &K_M_B_5_9_MIX3, &O_W_H_5_12_MIX3, NULL
};
static StSTROBJ *BLOCK5_6_4_MIX3[] = {
    &O_M_B_5_1_MIX3, &O_M_H_5_2_MIX3, &O_M_B_5_5_MIX3, &O_W_H_5_10_MIX3, &O_W_B_5_11_MIX3, &O_W_B_5_13_MIX3, NULL
};
static StSTROBJ *BLOCK5_6_5_MIX3[] = {
    &O_M_H_5_2_MIX3, &O_M_B_5_5_MIX3, &O_M_B_5_8_MIX3, &K_M_B_5_9_MIX3, &O_W_B_5_13_MIX3, &O_W_B_5_14_MIX3, NULL
};
static StSTROBJ *BLOCK5_7_1_MIX3[] = {
    &O_M_H_5_0_MIX3, &O_M_B_5_1_MIX3, &O_M_H_5_2_MIX3, &K_M_B_5_3_MIX3, &O_M_B_5_5_MIX3, &O_M_B_5_6_MIX3,
    &O_M_B_5_7_MIX3, NULL
};
static StSTROBJ *BLOCK5_7_2_MIX3[] = {
    &O_M_B_5_1_MIX3, &K_M_B_5_3_MIX3, &O_M_B_5_7_MIX3, &K_M_B_5_9_MIX3, &O_W_H_5_10_MIX3, &O_W_B_5_11_MIX3,
    &O_W_H_5_12_MIX3, NULL
};
static StSTROBJ *BLOCK5_7_3_MIX3[] = {
    &K_M_B_5_3_MIX3, &K_M_B_5_4_MIX3, &O_M_B_5_8_MIX3, &K_M_B_5_9_MIX3, &O_W_H_5_12_MIX3, &O_W_B_5_13_MIX3,
    &O_W_B_5_14_MIX3, NULL
};
static StSTROBJ *BLOCK5_6_1_MIX4[] = {
    &O_M_H_5_0_MIX4, &K_M_B_5_3_MIX4, &K_M_B_5_4_MIX4, &O_M_B_5_7_MIX4, &K_M_B_5_9_MIX4, &O_W_B_5_11_MIX4, NULL
};
static StSTROBJ *BLOCK5_6_2_MIX4[] = {
    &O_M_H_5_0_MIX4, &O_M_H_5_2_MIX4, &K_M_B_5_4_MIX4, &O_M_B_5_5_MIX4, &O_M_B_5_8_MIX4, &O_W_H_5_12_MIX4, NULL
};
static StSTROBJ *BLOCK5_6_3_MIX4[] = {
    &O_M_B_5_1_MIX4, &K_M_B_5_3_MIX4, &O_M_B_5_5_MIX4, &O_M_B_5_6_MIX4, &K_M_B_5_9_MIX4, &O_W_H_5_12_MIX4, NULL
};
static StSTROBJ *BLOCK5_6_4_MIX4[] = {
    &O_M_B_5_1_MIX4, &O_M_H_5_2_MIX4, &O_M_B_5_5_MIX4, &O_W_H_5_10_MIX4, &O_W_B_5_11_MIX4, &O_W_B_5_13_MIX4, NULL
};
static StSTROBJ *BLOCK5_6_5_MIX4[] = {
    &O_M_H_5_2_MIX4, &O_M_B_5_5_MIX4, &O_M_B_5_8_MIX4, &K_M_B_5_9_MIX4, &O_W_B_5_13_MIX4, &O_W_B_5_14_MIX4, NULL
};
static StSTROBJ *BLOCK5_7_1_MIX4[] = {
    &O_M_H_5_0_MIX4, &O_M_B_5_1_MIX4, &O_M_H_5_2_MIX4, &K_M_B_5_3_MIX4, &O_M_B_5_5_MIX4, &O_M_B_5_6_MIX4,
    &O_M_B_5_7_MIX4, NULL
};
static StSTROBJ *BLOCK5_7_2_MIX4[] = {
    &O_M_B_5_1_MIX4, &K_M_B_5_3_MIX4, &O_M_B_5_7_MIX4, &K_M_B_5_9_MIX4, &O_W_H_5_10_MIX4, &O_W_B_5_11_MIX4,
    &O_W_H_5_12_MIX4, NULL
};
static StSTROBJ *BLOCK5_7_3_MIX4[] = {
    &K_M_B_5_3_MIX4, &K_M_B_5_4_MIX4, &O_M_B_5_8_MIX4, &K_M_B_5_9_MIX4, &O_W_H_5_12_MIX4, &O_W_B_5_13_MIX4,
    &O_W_B_5_14_MIX4, NULL
};
static StSTROBJ *BLOCK5_6_1_MIX5[] = {
    &O_M_H_5_0_MIX5, &K_M_B_5_3_MIX5, &K_M_B_5_4_MIX5, &O_M_B_5_7_MIX5, &K_M_B_5_9_MIX5, &O_W_B_5_11_MIX5, NULL
};
static StSTROBJ *BLOCK5_6_2_MIX5[] = {
    &O_M_H_5_0_MIX5, &O_M_H_5_2_MIX5, &K_M_B_5_4_MIX5, &O_M_B_5_5_MIX5, &O_M_B_5_8_MIX5, &O_W_H_5_12_MIX5, NULL
};
static StSTROBJ *BLOCK5_6_3_MIX5[] = {
    &O_M_B_5_1_MIX5, &K_M_B_5_3_MIX5, &O_M_B_5_5_MIX5, &O_M_B_5_6_MIX5, &K_M_B_5_9_MIX5, &O_W_H_5_12_MIX5, NULL
};
static StSTROBJ *BLOCK5_6_4_MIX5[] = {
    &O_M_B_5_1_MIX5, &O_M_H_5_2_MIX5, &O_M_B_5_5_MIX5, &O_W_H_5_10_MIX5, &O_W_B_5_11_MIX5, &O_W_B_5_13_MIX5, NULL
};
static StSTROBJ *BLOCK5_6_5_MIX5[] = {
    &O_M_H_5_2_MIX5, &O_M_B_5_5_MIX5, &O_M_B_5_8_MIX5, &K_M_B_5_9_MIX5, &O_W_B_5_13_MIX5, &O_W_B_5_14_MIX5, NULL
};
static StSTROBJ *BLOCK5_7_1_MIX5[] = {
    &O_M_H_5_0_MIX5, &O_M_B_5_1_MIX5, &O_M_H_5_2_MIX5, &K_M_B_5_3_MIX5, &O_M_B_5_5_MIX5, &O_M_B_5_6_MIX5,
    &O_M_B_5_7_MIX5, NULL
};
static StSTROBJ *BLOCK5_7_2_MIX5[] = {
    &O_M_B_5_1_MIX5, &K_M_B_5_3_MIX5, &O_M_B_5_7_MIX5, &K_M_B_5_9_MIX5, &O_W_H_5_10_MIX5, &O_W_B_5_11_MIX5,
    &O_W_H_5_12_MIX5, NULL
};
static StSTROBJ *BLOCK5_7_3_MIX5[] = {
    &K_M_B_5_3_MIX5, &K_M_B_5_4_MIX5, &O_M_B_5_8_MIX5, &K_M_B_5_9_MIX5, &O_W_H_5_12_MIX5, &O_W_B_5_13_MIX5,
    &O_W_B_5_14_MIX5, NULL
};
static StSTRCP Training[] = {
    { -10.0f, PYLON_F },
    { -20.0f, PYLON_F },
    { -30.0f, PYLON_F },
    { -40.0f, PYLON_F },
    { -50.0f, PYLON_F },
    { -60.0f, PYLON_R },
    { -70.0f, PYLON_R },
    { -80.0f, PYLON_R },
    { -90.0f, PYLON_R },
    { -100.0f, PYLON_F },
    { -102.0f, PYLON_F },
    { -110.0f, PYLON_F },
    { -112.0f, PYLON_F },
    { -120.0f, PYLON_F },
    { -122.0f, PYLON_F },
    { -130.0f, PYLON_F },
    { -132.0f, PYLON_F },
    { -140.0f, PYLON_R },
    { -142.0f, PYLON_R },
    { -150.0f, PYLON_R },
    { -152.0f, PYLON_R },
    { -160.0f, PYLON_R },
    { -162.0f, PYLON_R },
    { -170.0f, PYLON_R },
    { -172.0f, PYLON_R },
    { -180.0f, PYLON_FB },
    { -182.0f, PYLON_FB },
    { -190.0f, PYLON_S },
    { -192.0f, PYLON_S },
    { -1.0f, NULL }
};
static StSTRCP Area1[] = {
    { -8.0f, BLOCK1_3_1_F },
    { -20.0f, BLOCK1_4_1_F },
    { -30.0f, BLOCK1_5_1_F },
    { -34.0f, BLOCK1_5_2_F },
    { -42.0f, BLOCK1_3_2_R },
    { -50.0f, BLOCK1_3_1_R },
    { -57.0f, BLOCK1_2_1_R },
    { -65.0f, BLOCK1_5_2_R },
    { -72.0f, BLOCK1_4_1_F },
    { -76.0f, BLOCK1_3_2_F },
    { -80.0f, BLOCK1_3_1_F },
    { -88.0f, BLOCK1_2_1_F },
    { -90.0f, BLOCK1_5_1_F },
    { -102.0f, BLOCK1_2_1_F },
    { -110.0f, BLOCK1_3_1_R },
    { -115.0f, BLOCK1_2_1_R },
    { -118.0f, BLOCK1_3_1_R },
    { -124.0f, BLOCK1_2_1_R },
    { -130.0f, BLOCK1_5_1_R },
    { -142.0f, BLOCK1_4_1_FB },
    { -150.0f, BLOCK1_3_2_FB },
    { -153.0f, BLOCK1_2_1_FB },
    { -157.0f, BLOCK1_5_1_FB },
    { -162.0f, BLOCK1_4_1_FB },
    { -170.0f, BLOCK1_3_1_S },
    { -174.0f, BLOCK1_2_1_S },
    { -178.0f, BLOCK1_5_1_S },
    { -185.0f, BLOCK1_3_2_S },
    { -190.0f, BLOCK1_5_2_S },
    { -1.0f, NULL }
};
static StSTRCP Area2[] = {
    { -7.0f, BLOCK2_6_1_F },
    { -11.0f, BLOCK2_5_2_F },
    { -15.0f, BLOCK2_7_1_F },
    { -19.0f, BLOCK2_6_1_F },
    { -23.0f, BLOCK2_5_1_R },
    { -27.0f, BLOCK2_6_1_R },
    { -31.0f, BLOCK2_5_2_R },
    { -42.0f, BLOCK2_6_2_FB },
    { -46.0f, BLOCK2_5_1_FB },
    { -50.0f, BLOCK2_7_2_FB },
    { -54.0f, BLOCK2_6_2_FB },
    { -66.0f, BLOCK2_7_1_S },
    { -70.0f, BLOCK2_5_2_S },
    { -76.0f, BLOCK2_6_1_S },
    { -80.0f, BLOCK2_6_2_S },
    { -84.0f, BLOCK2_4_1_R },
    { -88.0f, BLOCK2_5_1_R },
    { -92.0f, BLOCK2_5_1_R },
    { -96.0f, BLOCK2_5_2_R },
    { -100.0f, BLOCK2_3_1_R },
    { -105.0f, BLOCK2_6_2_S },
    { -112.0f, BLOCK2_7_2_S },
    { -115.0f, BLOCK2_5_1_S },
    { -118.0f, BLOCK2_6_2_S },
    { -125.0f, BLOCK2_2_1_FB },
    { -132.0f, BLOCK2_7_2_FB },
    { -135.0f, BLOCK2_3_2_FB },
    { -142.0f, BLOCK2_4_1_FB },
    { -145.0f, BLOCK2_3_1_FB },
    { -158.0f, BLOCK2_4_1_F },
    { -167.0f, BLOCK2_6_1_F },
    { -178.0f, BLOCK2_7_2_R },
    { -182.0f, BLOCK2_7_1_R },
    { -186.0f, BLOCK2_5_2_R },
    { -193.0f, BLOCK2_5_1_F },
    { -196.0f, BLOCK2_6_2_F },
    { -199.0f, BLOCK2_7_1_F },
    { -1.0f, NULL }
};
static StSTRCP Area3[] = {
    { -8.0f, BLOCK3_7_1_R },
    { -12.0f, BLOCK3_6_2_R },
    { -15.0f, BLOCK3_5_2_R },
    { -22.0f, BLOCK3_4_1_MIX },
    { -25.0f, BLOCK3_5_1_MIX },
    { -33.0f, BLOCK3_6_1_S },
    { -38.0f, BLOCK3_6_2_S },
    { -43.0f, BLOCK3_4_1_F },
    { -46.0f, BLOCK3_6_1_F },
    { -50.0f, BLOCK3_5_2_F },
    { -53.0f, BLOCK3_7_2_F },
    { -58.0f, BLOCK3_5_1_FB },
    { -61.0f, BLOCK3_6_2_FB },
    { -64.0f, BLOCK3_4_1_FB },
    { -67.0f, BLOCK3_5_1_FB },
    { -78.0f, BLOCK3_5_2_4W },
    { -84.0f, BLOCK3_6_1_4W },
    { -90.0f, BLOCK3_5_1_FB },
    { -94.0f, BLOCK3_4_1_FB },
    { -98.0f, BLOCK3_6_1_FB },
    { -105.0f, BLOCK3_7_2_R },
    { -110.0f, BLOCK3_5_2_R },
    { -118.0f, BLOCK3_6_2_MIX },
    { -122.0f, BLOCK3_7_2_MIX },
    { -128.0f, BLOCK3_6_1_4W },
    { -140.0f, BLOCK3_4_1_F },
    { -143.0f, BLOCK3_6_2_F },
    { -146.0f, BLOCK3_5_1_F },
    { -155.0f, BLOCK3_6_1_R },
    { -160.0f, BLOCK3_6_3_4W },
    { -168.0f, BLOCK3_4_1_4W },
    { -173.0f, BLOCK3_6_2_MIX },
    { -176.0f, BLOCK3_7_1_MIX },
    { -182.0f, BLOCK3_6_1_S },
    { -186.0f, BLOCK3_5_2_S },
    { -190.0f, BLOCK3_6_2_S },
    { -195.0f, BLOCK3_7_1_S },
    { -1.0f, NULL }
};
static StSTRCP Area4[] = {
    { -16.0f, BLOCK4_6_1_F_R },
    { -20.0f, BLOCK4_7_2_F_R },
    { -24.0f, BLOCK4_6_3_F_R },
    { -28.0f, BLOCK4_6_4_F_R },
    { -32.0f, BLOCK4_6_2_F_R },
    { -35.0f, BLOCK4_7_1_F_R },
    { -50.0f, BLOCK4_6_3_R_S },
    { -53.0f, BLOCK4_7_2_R_S },
    { -56.0f, BLOCK4_6_2_R_S },
    { -65.0f, BLOCK4_6_1_R_FB },
    { -70.0f, BLOCK4_6_4_R_S },
    { -73.0f, BLOCK4_6_3_MIX },
    { -85.0f, BLOCK4_7_1_F_S },
    { -88.0f, BLOCK4_6_3_F_S },
    { -91.0f, BLOCK4_6_2_F_S },
    { -94.0f, BLOCK4_4_1_R_FB },
    { -97.0f, BLOCK4_7_2_R_FB },
    { -100.0f, BLOCK4_5_1_R_FB },
    { -105.0f, BLOCK4_D_DOG },
    { -108.0f, BLOCK4_6_1_4W },
    { -125.0f, BLOCK4_6_3_R_S },
    { -129.0f, BLOCK4_7_1_R_S },
    { -133.0f, BLOCK4_6_4_R_S },
    { -141.0f, BLOCK4_7_2_4W },
    { -152.0f, BLOCK4_6_3_F_R },
    { -156.0f, BLOCK4_4_2_F_R },
    { -159.0f, BLOCK4_7_1_F_R },
    { -162.0f, BLOCK4_6_2_F_S },
    { -166.0f, BLOCK4_6_1_F_S },
    { -170.0f, BLOCK4_6_4_F_S },
    { -180.0f, BLOCK4_5_1_MIX },
    { -184.0f, BLOCK4_4_1_F_S },
    { -190.0f, BLOCK4_6_1_R_FB },
    { -195.0f, BLOCK4_7_2_MIX },
    { -1.0f, NULL }
};
static StSTRCP Area5[] = {
    { -8.0f, BLOCK5_6_3_MIX1 },
    { -12.0f, BLOCK5_7_1_MIX2 },
    { -16.0f, BLOCK5_6_4_MIX3 },
    { -20.0f, BLOCK5_6_5_MIX4 },
    { -24.0f, BLOCK5_7_2_MIX5 },
    { -28.0f, BLOCK5_6_2_MIX1 },
    { -32.0f, BLOCK5_6_3_MIX2 },
    { -36.0f, BLOCK5_6_1_MIX3 },
    { -40.0f, BLOCK5_6_5_MIX4 },
    { -44.0f, BLOCK5_7_2_MIX5 },
    { -48.0f, BLOCK5_6_3_MIX1 },
    { -52.0f, BLOCK5_6_1_MIX2 },
    { -56.0f, BLOCK5_7_3_MIX3 },
    { -60.0f, BLOCK5_6_5_MIX4 },
    { -64.0f, BLOCK5_7_2_MIX5 },
    { -68.0f, BLOCK5_6_2_MIX1 },
    { -72.0f, BLOCK5_6_5_MIX2 },
    { -76.0f, BLOCK5_6_4_MIX3 },
    { -80.0f, BLOCK5_7_1_MIX4 },
    { -84.0f, BLOCK5_6_3_MIX5 },
    { -88.0f, BLOCK5_6_2_MIX1 },
    { -92.0f, BLOCK5_7_3_MIX2 },
    { -96.0f, BLOCK5_6_4_MIX3 },
    { -100.0f, BLOCK5_6_5_MIX4 },
    { -104.0f, BLOCK5_7_2_MIX5 },
    { -108.0f, BLOCK5_6_1_MIX1 },
    { -112.0f, BLOCK5_6_2_MIX2 },
    { -116.0f, BLOCK5_6_4_MIX3 },
    { -120.0f, BLOCK5_6_5_MIX4 },
    { -124.0f, BLOCK5_6_2_MIX5 },
    { -128.0f, BLOCK5_6_3_MIX1 },
    { -132.0f, BLOCK5_6_1_MIX2 },
    { -136.0f, BLOCK5_6_4_MIX3 },
    { -140.0f, BLOCK5_6_5_MIX4 },
    { -144.0f, BLOCK5_6_1_MIX5 },
    { -148.0f, BLOCK5_7_2_MIX1 },
    { -152.0f, BLOCK5_6_3_MIX2 },
    { -156.0f, BLOCK5_6_4_MIX3 },
    { -160.0f, BLOCK5_6_5_MIX4 },
    { -164.0f, BLOCK5_7_3_MIX5 },
    { -168.0f, BLOCK5_6_2_MIX1 },
    { -172.0f, BLOCK5_7_1_MIX2 },
    { -176.0f, BLOCK5_6_4_MIX3 },
    { -180.0f, BLOCK5_6_5_MIX4 },
    { -184.0f, BLOCK5_6_1_MIX5 },
    { -188.0f, BLOCK5_6_3_MIX1 },
    { -192.0f, BLOCK5_6_5_MIX2 },
    { -196.0f, BLOCK5_7_3_MIX3 },
    { -1.0f, NULL }
};
static float AREAR_SCORE_RATE[] = { 3.0f, 2.8f, 1.6f, 1.4f, 1.1f, 1.0f, 1.0f };

/*
================
GetAreaScoreRate

Returns by how much the points for a trick are multiplied in an area
================
*/
float GetAreaScoreRate(int AreaNum)
{
    return AREAR_SCORE_RATE[AreaNum];
}

/*
================
GetNobjOfStrBlock

Returns how many people a group has
================
*/
int GetNobjOfStrBlock(StSTROBJ **Block)
{
    int ii;

    ii = 0;
    while (*Block) {
        Block++;
        ii++;
    }
    return ii;
}

/*
================
GetGalTableOfAreaNum

Returns the groups of people of an area
================
*/
StSTRCP *GetGalTableOfAreaNum(int AreaNum)
{
    static StSTRCP *CPTABLE[8] = { Training, Area1, Area2, Area3, Area4, Area5, Area1, Area1 };
    return CPTABLE[AreaNum];
}

/*
================
GetNobjOfGalleryTable

Returns how many people all groups of a table have
================
*/
int GetNobjOfGalleryTable(StSTRCP *Table)
{
    int count;

    count = 0;
    while (Table->Block) {
        count += GetNobjOfStrBlock(Table->Block);
        Table++;
    }
    return count;
}

/*
================
GetNcpOfGalleryTable

Returns how many groups a table has
================
*/
int GetNcpOfGalleryTable(StSTRCP *Table)
{
    int count;

    count = 0;
    while (Table->Block) {
        Table++;
        count++;
    }
    return count;
}

/*
================
GetNcpOfAreaNum

Returns how many groups an area has. Nothing in the game calls it.
================
*/
int GetNcpOfAreaNum(int AreaNum)
{
    StSTRCP *Table = GetGalTableOfAreaNum(AreaNum);    // our name

    return GetNcpOfGalleryTable(Table);
}

/*
================
GetNobjOfAreaNum

Returns how many people an area has
================
*/
int GetNobjOfAreaNum(int AreaNum)
{
    StSTRCP *Table = GetGalTableOfAreaNum(AreaNum);    // our name

    return GetNobjOfGalleryTable(Table);
}

/*
================
GetKindCountOfStrBlock

Counts the people of a group by their kind: children in Count[0], women in Count[1], the two kinds of men in Count[2] and Count[3]
================
*/
static void GetKindCountOfStrBlock(int *Count, StSTROBJ **Block)
{
    int ii;

    ii = 0;
    while (Block[ii]) {
        switch (Block[ii]->JudgeKindNum) {
        case 0:
            Count[0]++;
            break;
        case 1:
            Count[2]++;
            break;
        case 2:
            Count[3]++;
            break;
        case 3:
        case 4:
            Count[1]++;
            break;
        }
        ii++;
    }
}

/*
================
GetKindCountOfCpTable

The same for all groups of a table
================
*/
static void GetKindCountOfCpTable(int *Count, StSTRCP *CP)
{
    while (CP->Block) {
        GetKindCountOfStrBlock(Count, CP->Block);
        CP++;
    }
}

/*
================
GetKindCountOfArea

The same for an area. Count has to be empty.
================
*/
void GetKindCountOfArea(int *Count, int AreaNum)
{
    StSTRCP *Table = GetGalTableOfAreaNum(AreaNum);    // our name

    GetKindCountOfCpTable(Count, Table);
}
