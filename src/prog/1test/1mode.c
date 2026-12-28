// 1mode.c -- the modes of a car: how its springs stand, how strong its hydraulics are, and which corrections help the player
//
// SUS_NORMAL_10 turns a spring by 10 degrees. AdjusterLen is in metres; JyuushinnOff moves the centre of gravity up or down and forwards or backwards.

#include "common.h"

static sceVu0FVECTOR SUS_NORMAL_00 = { 0.0f };
static sceVu0FVECTOR SUS_NORMAL_01 = { 1.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_02 = { 2.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_03 = { 3.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_04 = { 4.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_05 = { 5.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_06 = { 6.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_07 = { 7.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_08 = { 8.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_09 = { 9.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_10 = { 10.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_11 = { 11.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_12 = { 12.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_13 = { 13.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_14 = { 14.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_15 = { 15.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_16 = { 16.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_17 = { 17.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_18 = { 18.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_19 = { 19.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_20 = { 20.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_21 = { 21.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_22 = { 22.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_23 = { 23.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_24 = { 24.0 * M_PI / 180.0 };
static sceVu0FVECTOR SUS_NORMAL_25 = { 25.0 * M_PI / 180.0 };
StMODEPAR MODE_BASE_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 }, { 0.0f }, { 0.0f },
    { 0.5f, 0.5f, 0.5f, 0.5f }, 0.0f, 0
};
StMODEPAR MODE_BASE_UNLIM = {
    { 1.0f, 0.9f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_18, &SUS_NORMAL_18 },
    { 0.0f, 0.0f, 0.9f, 0.9f }, { -0.0f, -1.5f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_BASE_FHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_20, &SUS_NORMAL_20 },
    { 0.0f, 0.0f, 0.8f, 0.8f }, { -0.0f, -0.5f }, { 1.9f, 1.9f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_BASE_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_BASE_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 5.0f, 4
};
StMODEPAR MODE_BASE_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 7.2f, 16
};
StMODEPAR MODE_BASE_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.4f, 1.4f, 1.4f, 1.4f }, 7.2f, 8
};
StMODEPAR MODE_BASE_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 }, { 0.0f, 0.2f, 0.2f },
    { 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 24.0f, 64
};
StMODEPAR MODE_BASE_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.0f, 0.0f, 0.2f }, { 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 24.0f, 32
};
StMODEPAR MODE_BASE_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.15f, 0.15f, 0.5f, 0.5f }, { -0.2f, -1.2f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_BASE_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.08f, 0.08f }, { -0.2f, 0.9f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 7.2f, 8
};
StMODEPAR MODE_BASE_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_BASE_RHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_20, &SUS_NORMAL_20 },
    { 0.0f, 0.0f, 0.8f, 0.8f }, { -0.0f, -0.5f }, { 1.9f, 1.9f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_BASE_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 }, { 0.0f }, { 0.0f },
    { 0.5f, 0.5f, 0.5f, 0.5f }, 0.0f, 0
};
StMODEPAR MODE_BASE_ROWND = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 }, { 0.0f }, { 0.0f },
    { 0.5f, 0.5f, 0.5f, 0.5f }, 0.0f, 0
};
StMODEPAR MODE_BASE_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.25f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 7.2f, 16
};
StMODEPAR MODE_BASE_CANDLESTICK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 }, { 0.0f }, { 0.0f },
    { 0.5f, 0.5f, 0.5f, 0.5f }, 0.0f, 0
};
StMODEPAR MODE_B22_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.2f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_B22_UNLIM = {
    { 1.0f, 1.0f, 0.68f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 1.05f, 1.05f }, { 1.0f, -0.85f }, { 2.2f, 2.2f }, 0.0f, 0
};
StMODEPAR MODE_B22_FHOP = {
    { 1.0f, 1.0f, 0.68f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 1.05f, 1.05f }, { 1.0f, -0.7f }, { 2.3f, 2.3f }, 7.2f, 8
};
StMODEPAR MODE_B22_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.2f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_B22_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.0f }, { 1.6f, 1.6f, 1.6f, 1.6f }, 5.0f, 4
};
StMODEPAR MODE_B22_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.5f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 7.2f, 16
};
StMODEPAR MODE_B22_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.35f, 0.35f }, { 0.3f }, { 1.6f, 1.6f, 1.6f, 1.6f }, 7.2f, 8
};
StMODEPAR MODE_B22_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.25f, 0.25f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_B22_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.25f, 0.25f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_B22_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.25f, 0.25f, 0.65f, 0.65f }, { 0.6f, -1.0f }, { 1.1f, 1.1f, 0.9f, 0.9f }, 7.2f, 8
};
StMODEPAR MODE_B22_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.35f, 0.35f, 0.25f, 0.25f }, { 0.6f, 0.85f }, { 0.9f, 0.9f, 1.1f, 1.1f }, 7.2f, 8
};
StMODEPAR MODE_B22_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_B22_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.45f, 0.45f, 0.25f, 0.25f }, { 0.3f, 0.5f }, { 0.0f, 0.0f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_B22_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.2f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_B22_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.6f }, { 0.85f, 0.85f, 0.85f, 0.85f }, 0.0f, 0
};
StMODEPAR MODE_B22_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.2f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 7.2f, 16
};
StMODEPAR MODE_B22_CANDLESTICK = {
    { 1.0f, 1.0f, 0.68f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.3f, 0.3f, 1.3f, 1.3f }, { 0.9f, -0.6f }, { 1.8f, 1.8f }, 0.0f, 0
};
StMODEPAR MODE_C15_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_C15_UNLIM = {
    { 1.0f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 1.2f, 1.2f }, { 1.2f, -0.95f }, { 2.1f, 2.1f }, 0.0f, 0
};
StMODEPAR MODE_C15_FHOP = {
    { 1.0f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 1.2f, 1.2f }, { 1.2f, -0.8f }, { 2.3f, 2.3f }, 7.2f, 8
};
StMODEPAR MODE_C15_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.5f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 0.0f, 0
};
StMODEPAR MODE_C15_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.65f, 1.65f, 1.65f, 1.65f }, 5.0f, 4
};
StMODEPAR MODE_C15_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.5f }, { 1.4f, 1.4f, 1.4f, 1.4f }, 7.2f, 16
};
StMODEPAR MODE_C15_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.3f, 0.3f }, { 0.3f }, { 2.3f, 2.3f, 2.3f, 2.3f }, 7.2f, 8
};
StMODEPAR MODE_C15_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.0f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_C15_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.0f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_C15_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 0.6f, 0.6f }, { 0.5f, -1.0f }, { 1.4f, 1.4f, 1.1f, 1.1f }, 7.2f, 8
};
StMODEPAR MODE_C15_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.1f, 0.1f }, { 0.7f, 0.95f }, { 1.2f, 1.2f, 1.5f, 1.5f }, 7.2f, 8
};
StMODEPAR MODE_C15_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_C15_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.35f, 0.35f, 0.3f, 0.3f }, { 0.0f, 0.5f }, { 0.0f, 0.0f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_C15_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.0f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_C15_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 1.0f, -0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_C15_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.2f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 7.2f, 16
};
StMODEPAR MODE_C15_CANDLESTICK = {
    { 1.0f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_12, &SUS_NORMAL_12 },
    { 0.3f, 0.3f, 1.5f, 1.5f }, { 0.9f, -0.8f }, { 2.6f, 2.6f }, 0.0f, 0
};
StMODEPAR MODE_C31_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.2f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_C31_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 1.0f, 1.0f }, { 1.0f, -0.75f }, { 2.4f, 2.4f }, 0.0f, 0
};
StMODEPAR MODE_C31_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 1.0f, 1.0f }, { 1.0f, -0.6f }, { 2.5f, 2.5f }, 7.2f, 8
};
StMODEPAR MODE_C31_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.2f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_C31_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 5.0f, 4
};
StMODEPAR MODE_C31_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 7.2f, 16
};
StMODEPAR MODE_C31_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 7.2f, 8
};
StMODEPAR MODE_C31_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.3f, 0.0f, 0.0f, 1.3f }, 24.0f, 64
};
StMODEPAR MODE_C31_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 0.0f, 1.3f, 1.3f }, 24.0f, 32
};
StMODEPAR MODE_C31_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 0.6f, 0.6f }, { 0.55f, -0.7f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_C31_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.1f, 0.1f }, { 0.55f, 0.55f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_C31_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_C31_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.4f, 0.4f, 0.2f, 0.2f }, { 0.3f, 0.4f }, { 0.0f, 0.0f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_C31_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.2f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_C31_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.6f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_C31_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 0.95f, 0.95f, 0.95f, 0.95f }, 7.2f, 16
};
StMODEPAR MODE_C31_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 1.3f, 1.3f }, { 1.0f, -0.6f }, { 2.0f, 2.0f }, 0.0f, 0
};
StMODEPAR MODE_D21_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_D21_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 1.0f, 1.0f }, { 1.0f, -0.85f }, { 2.2f, 2.2f }, 0.0f, 0
};
StMODEPAR MODE_D21_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 1.0f, 1.0f }, { 1.0f, -0.7f }, { 2.3f, 2.3f }, 7.2f, 8
};
StMODEPAR MODE_D21_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_D21_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.6f, 1.6f, 1.6f, 1.6f }, 5.0f, 4
};
StMODEPAR MODE_D21_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 7.2f, 16
};
StMODEPAR MODE_D21_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.2f, 0.2f }, { 0.3f, -0.25f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 8
};
StMODEPAR MODE_D21_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.7f, 0.0f, 0.0f, 1.7f }, 24.0f, 64
};
StMODEPAR MODE_D21_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 0.0f, 1.7f, 1.7f }, 24.0f, 32
};
StMODEPAR MODE_D21_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.5f, 0.5f }, { 0.5f, -0.9f }, { 1.3f, 1.3f, 1.1f, 1.1f }, 7.2f, 8
};
StMODEPAR MODE_D21_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.25f, 0.25f, 0.15f, 0.15f }, { 0.5f, 0.75f }, { 1.1f, 1.1f, 1.3f, 1.3f }, 7.2f, 8
};
StMODEPAR MODE_D21_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_D21_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.4f, 0.4f, 0.1f, 0.1f }, { 0.4f, 0.4f }, { 0.0f, 0.0f, 1.85f, 1.85f }, 7.2f, 8
};
StMODEPAR MODE_D21_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_D21_ROWND = {
    { 0.95f, 0.95f, 0.95f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.7f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_D21_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 7.2f, 16
};
StMODEPAR MODE_D21_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.25f, 0.25f, 1.2f, 1.2f }, { 0.9f, -0.4f }, { 2.0f, 2.0f }, 0.0f, 0
};
StMODEPAR MODE_DEVIL_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 0.0f, 0
};
StMODEPAR MODE_DEVIL_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 1.1f, 1.1f }, { 1.2f, -0.95f }, { 2.0f, 2.0f }, 0.0f, 0
};
StMODEPAR MODE_DEVIL_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 1.1f, 1.1f }, { 1.2f, -0.8f }, { 2.1f, 2.1f }, 7.2f, 8
};
StMODEPAR MODE_DEVIL_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_DEVIL_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.5f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 5.0f, 4
};
StMODEPAR MODE_DEVIL_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.6f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 7.2f, 16
};
StMODEPAR MODE_DEVIL_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.3f, 0.3f }, { 0.3f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 8
};
StMODEPAR MODE_DEVIL_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_DEVIL_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_DEVIL_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.15f, 0.15f, 0.7f, 0.7f }, { 0.6f, -0.9f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_DEVIL_SHRINPBACK = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.15f, 0.15f }, { 0.7f, 0.95f }, { 1.0f, 1.0f, 1.3f, 1.3f }, 7.2f, 8
};
StMODEPAR MODE_DEVIL_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_DEVIL_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.15f, 0.15f }, { 0.3f, 0.4f }, { 0.0f, 0.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_DEVIL_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 0.0f, 0
};
StMODEPAR MODE_DEVIL_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.7f, 0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_DEVIL_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 16
};
StMODEPAR MODE_DEVIL_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.2f, 0.2f, 1.4f, 1.4f }, { 1.0f, -0.7f }, { 2.4f, 2.4f }, 0.0f, 0
};
StMODEPAR MODE_GANG_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_GANG_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 1.2f, 1.2f }, { 1.2f, -0.55f }, { 2.5f, 2.5f }, 0.0f, 0
};
StMODEPAR MODE_GANG_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 1.2f, 1.2f }, { 1.2f, -0.4f }, { 2.6f, 2.6f }, 7.2f, 8
};
StMODEPAR MODE_GANG_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.4f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_GANG_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.6f, 1.6f, 1.6f, 1.6f }, 5.0f, 4
};
StMODEPAR MODE_GANG_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.6f }, { 1.3f, 1.3f, 1.3f, 1.3f }, 7.2f, 16
};
StMODEPAR MODE_GANG_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.2f, 0.2f }, { 0.3f }, { 2.0f, 2.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_GANG_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.1f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_GANG_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.1f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_GANG_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.4f, 0.4f }, { 0.6f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_GANG_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.05f, 0.05f }, { 0.5f, 0.85f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_GANG_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_GANG_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.1f, 0.1f }, { 0.3f, 0.3f }, { 0.0f, 0.0f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_GANG_STREET = {
    { 0.9f, 1.0f, 0.8f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f, -0.1f }, { 1.3f, 1.3f, 1.3f, 1.3f }, 0.0f, 0
};
StMODEPAR MODE_GANG_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.6f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_GANG_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 7.2f, 16
};
StMODEPAR MODE_GANG_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_12, &SUS_NORMAL_12 },
    { 0.2f, 0.2f, 1.3f, 1.3f }, { 0.9f, -0.6f }, { 2.2f, 2.2f }, 0.0f, 0
};
StMODEPAR MODE_IMP58_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 0.0f, 0
};
StMODEPAR MODE_IMP58_UNLIM = {
    { 1.0f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 1.25f, 1.25f }, { 1.4f, -0.8f }, { 2.5f, 2.5f }, 0.0f, 0
};
StMODEPAR MODE_IMP58_FHOP = {
    { 1.0f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.2f, 0.2f, 1.25f, 1.25f }, { 1.2f, -0.65f }, { 2.8f, 2.8f }, 7.2f, 8
};
StMODEPAR MODE_IMP58_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 0.0f, 0
};
StMODEPAR MODE_IMP58_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_IMP58_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.55f }, { 1.3f, 1.3f, 1.3f, 1.3f }, 7.2f, 16
};
StMODEPAR MODE_IMP58_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 0.4f, 0.4f }, { 0.3f, -0.1f }, { 2.0f, 2.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP58_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_03, &SUS_NORMAL_03 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.1f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_IMP58_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_03, &SUS_NORMAL_03 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.1f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_IMP58_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.05f, 0.05f, 0.7f, 0.7f }, { 0.5f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP58_SHRINPBACK = {
    { 1.0f, 1.0f, 1.1f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_03, &SUS_NORMAL_03 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.5f, 0.85f }, { 1.1f, 1.1f, 1.3f, 1.3f }, 7.2f, 8
};
StMODEPAR MODE_IMP58_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_IMP58_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.3f, 0.3f, 0.1f, 0.1f }, { 0.3f, 0.5f }, { 0.0f, 0.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP58_STREET = {
    { 0.9f, 1.0f, 0.75f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.5f, -0.1f }, { 1.6f, 1.6f, 1.6f, 1.6f }, 0.0f, 0
};
StMODEPAR MODE_IMP58_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.7f, 0.15f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_IMP58_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 7.2f, 16
};
StMODEPAR MODE_IMP58_CANDLESTICK = {
    { 1.0f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.2f, 0.2f, 1.3f, 1.3f }, { 1.0f, -0.6f }, { 2.3f, 2.3f }, 0.0f, 0
};
StMODEPAR MODE_IMP59_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_IMP59_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.25f, 0.25f, 1.3f, 1.3f }, { 1.3f, -0.9f }, { 2.5f, 2.5f }, 0.0f, 0
};
StMODEPAR MODE_IMP59_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.25f, 0.25f, 1.3f, 1.3f }, { 1.3f, -0.75f }, { 2.6f, 2.6f }, 7.2f, 8
};
StMODEPAR MODE_IMP59_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f, -0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_IMP59_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.9f, 1.9f, 1.9f, 1.9f }, 5.0f, 4
};
StMODEPAR MODE_IMP59_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.3f, 1.3f, 1.3f, 1.3f }, 7.2f, 16
};
StMODEPAR MODE_IMP59_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.4f, 0.4f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 7.2f, 8
};
StMODEPAR MODE_IMP59_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.3f, 0.3f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_IMP59_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.3f, 0.3f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_IMP59_BUNNYHOP = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.25f, 0.25f, 0.7f, 0.7f }, { 0.6f, -0.9f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP59_SHRINPBACK = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.7f, 0.75f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_IMP59_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_IMP59_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.4f, 0.4f, 0.2f, 0.2f }, { 0.3f, 0.3f }, { 0.0f, 0.0f, 2.1f, 2.1f }, 7.2f, 8
};
StMODEPAR MODE_IMP59_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_IMP59_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.7f, 0.15f }, { 0.85f, 0.85f, 0.85f, 0.85f }, 0.0f, 0
};
StMODEPAR MODE_IMP59_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.4f, 1.4f, 1.4f, 1.4f }, 7.2f, 16
};
StMODEPAR MODE_IMP59_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.25f, 0.25f, 1.4f, 1.4f }, { 1.0f, -0.6f }, { 2.5f, 2.5f }, 0.0f, 0
};
StMODEPAR MODE_MIMP59_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 }, { 0.0f },
    { 0.1f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_MIMP59_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 1.1f, 1.1f }, { 1.2f, -0.95f }, { 2.25f, 2.25f }, 0.0f, 0
};
StMODEPAR MODE_MIMP59_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 1.1f, 1.1f }, { 1.2f, -0.8f }, { 2.35f, 2.35f }, 7.2f, 8
};
StMODEPAR MODE_MIMP59_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.2f }, { 1.1f, 1.1f, 1.1f, 1.1f }, 0.0f, 0
};
StMODEPAR MODE_MIMP59_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_MIMP59_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 16
};
StMODEPAR MODE_MIMP59_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.3f, 0.3f }, { 0.3f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 8
};
StMODEPAR MODE_MIMP59_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.1f, 0.05f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_MIMP59_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.1f, 0.05f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_MIMP59_BUNNYHOP = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.6f, 0.6f }, { 0.5f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_MIMP59_SHRINPBACK = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.5f, 0.85f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_MIMP59_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_MIMP59_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.45f, 0.45f, 0.25f, 0.25f }, { 0.3f, 0.35f }, { 0.0f, 0.0f, 2.1f, 2.1f }, 7.2f, 8
};
StMODEPAR MODE_MIMP59_STREET = {
    { 0.9f, 1.0f, 0.65f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f, -0.1f }, { 1.6f, 1.6f, 1.6f, 1.6f }, 0.0f, 0
};
StMODEPAR MODE_MIMP59_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.65f, 0.15f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_MIMP59_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.4f, 1.4f, 1.4f, 1.4f }, 7.2f, 16
};
StMODEPAR MODE_MIMP59_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.25f, 0.25f, 1.4f, 1.4f }, { 0.9f, -0.6f }, { 2.3f, 2.3f }, 0.0f, 0
};
StMODEPAR MODE_IMP61_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_IMP61_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.15f, 0.15f, 1.2f, 1.2f }, { 1.4f, -0.95f }, { 1.6f, 1.6f }, 0.0f, 0
};
StMODEPAR MODE_IMP61_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_12, &SUS_NORMAL_12 },
    { 0.15f, 0.15f, 1.15f, 1.15f }, { 1.2f, -0.8f }, { 1.8f, 1.8f }, 7.2f, 8
};
StMODEPAR MODE_IMP61_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.5f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_IMP61_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_IMP61_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.25f, 1.25f, 1.25f, 1.25f }, 7.2f, 16
};
StMODEPAR MODE_IMP61_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.25f, 0.25f }, { 0.3f }, { 2.2f, 2.2f, 2.2f, 2.2f }, 7.2f, 8
};
StMODEPAR MODE_IMP61_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_IMP61_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_IMP61_BUNNYHOP = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.6f, 0.6f }, { 0.6f, -1.1f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP61_SHRINPBACK = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.6f, 0.95f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_IMP61_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_IMP61_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.4f, 0.4f, 0.2f, 0.2f }, { 0.3f, 0.5f }, { 0.0f, 0.0f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_IMP61_STREET = {
    { 0.9f, 1.0f, 0.8f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f, -0.1f }, { 1.5f, 1.5f, 1.5f, 1.5f }, 0.0f, 0
};
StMODEPAR MODE_IMP61_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.6f, 0.15f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_IMP61_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 7.2f, 16
};
StMODEPAR MODE_IMP61_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.25f, 0.25f, 1.4f, 1.4f }, { 1.0f, -0.7f }, { 2.1f, 2.1f }, 0.0f, 0
};
StMODEPAR MODE_IMP62_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_IMP62_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_02, &SUS_NORMAL_02 },
    { 0.1f, 0.1f, 1.0f, 1.0f }, { 1.2f, -0.95f }, { 2.4f, 2.4f }, 0.0f, 0
};
StMODEPAR MODE_IMP62_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 1.0f, 1.0f }, { 1.2f, -0.8f }, { 2.5f, 2.5f }, 7.2f, 8
};
StMODEPAR MODE_IMP62_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_IMP62_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_IMP62_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.5f, 1.5f, 1.5f, 1.5f }, 7.2f, 16
};
StMODEPAR MODE_IMP62_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.2f, 0.2f }, { 0.3f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 8
};
StMODEPAR MODE_IMP62_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_IMP62_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_IMP62_BUNNYHOP = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 0.65f, 0.65f }, { 0.5f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP62_SHRINPBACK = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.6f, 0.85f }, { 1.0f, 1.0f, 1.3f, 1.3f }, 7.2f, 8
};
StMODEPAR MODE_IMP62_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_IMP62_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.35f, 0.35f, 0.15f, 0.15f }, { 0.3f, 0.4f }, { 0.0f, 0.0f, 2.1f, 2.1f }, 7.2f, 8
};
StMODEPAR MODE_IMP62_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_IMP62_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.6f, 0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_IMP62_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.4f, 1.4f, 1.4f, 1.4f }, 7.2f, 16
};
StMODEPAR MODE_IMP62_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.15f, 0.15f, 1.3f, 1.3f }, { 1.0f, -0.6f }, { 2.45f, 2.45f }, 0.0f, 0
};
StMODEPAR MODE_IMP63_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_IMP63_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 1.1f, 1.1f }, { 1.2f, -0.95f }, { 2.2f, 2.2f }, 0.0f, 0
};
StMODEPAR MODE_IMP63_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 1.1f, 1.1f }, { 1.2f, -0.8f }, { 2.3f, 2.3f }, 7.2f, 8
};
StMODEPAR MODE_IMP63_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_IMP63_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.9f, 1.9f, 1.9f, 1.9f }, 5.0f, 4
};
StMODEPAR MODE_IMP63_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 7.2f, 16
};
StMODEPAR MODE_IMP63_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 7.2f, 8
};
StMODEPAR MODE_IMP63_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_IMP63_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_IMP63_BUNNYHOP = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.65f, 0.65f }, { 0.6f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP63_SHRINPBACK = {
    { 1.0f, 1.0f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.6f, 0.85f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_IMP63_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_IMP63_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.1f, 0.1f }, { 0.3f, 0.4f }, { 0.0f, 0.0f, 2.1f, 2.1f }, 7.2f, 8
};
StMODEPAR MODE_IMP63_STREET = {
    { 0.9f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f, -0.1f }, { 1.5f, 1.5f, 1.5f, 1.5f }, 0.0f, 0
};
StMODEPAR MODE_IMP63_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.6f, 0.15f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_IMP63_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.2f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 7.2f, 16
};
StMODEPAR MODE_IMP63_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_12, &SUS_NORMAL_12 },
    { 0.25f, 0.25f, 1.3f, 1.3f }, { 1.0f, -0.7f }, { 2.3f, 2.3f }, 0.0f, 0
};
StMODEPAR MODE_IMP64_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.3f, -0.1f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_IMP64_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 1.05f, 1.05f }, { 1.2f, -0.95f }, { 2.35f, 2.35f }, 0.0f, 0
};
StMODEPAR MODE_IMP64_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 1.05f, 1.05f }, { 1.2f, -0.8f }, { 2.45f, 2.45f }, 7.2f, 8
};
StMODEPAR MODE_IMP64_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_IMP64_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_IMP64_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.5f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 7.2f, 16
};
StMODEPAR MODE_IMP64_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.4f, 0.4f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 7.2f, 8
};
StMODEPAR MODE_IMP64_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.0f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_IMP64_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.0f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_IMP64_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 0.65f, 0.65f }, { 0.6f, -1.0f }, { 1.3f, 1.3f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_IMP64_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.15f, 0.15f }, { 0.6f, 0.85f }, { 1.0f, 1.0f, 1.3f, 1.3f }, 7.2f, 8
};
StMODEPAR MODE_IMP64_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_IMP64_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.35f, 0.35f, 0.15f, 0.15f }, { 0.3f, 0.4f }, { 0.0f, 0.0f, 2.1f, 2.1f }, 7.2f, 8
};
StMODEPAR MODE_IMP64_STREET = {
    { 0.9f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f, -0.1f }, { 1.5f, 1.5f, 1.5f, 1.5f }, 0.0f, 0
};
StMODEPAR MODE_IMP64_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.55f, 0.2f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_IMP64_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.15f, 1.15f, 1.15f, 1.15f }, 7.2f, 16
};
StMODEPAR MODE_IMP64_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_17, &SUS_NORMAL_17 },
    { 0.2f, 0.2f, 1.45f, 1.45f }, { 1.0f, -0.7f }, { 2.25f, 2.25f }, 0.0f, 0
};
StMODEPAR MODE_JLOW_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.2f, -0.1f }, { 0.85f, 0.85f, 0.85f, 0.85f }, 0.0f, 0
};
StMODEPAR MODE_JLOW_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 1.0f, 1.0f }, { 1.3f, -0.8f }, { 1.9f, 1.9f }, 0.0f, 0
};
StMODEPAR MODE_JLOW_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_12, &SUS_NORMAL_12 },
    { 0.25f, 0.25f, 1.1f, 1.1f }, { 1.2f, -0.4f }, { 2.2f, 2.2f }, 7.2f, 8
};
StMODEPAR MODE_JLOW_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_JLOW_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_JLOW_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.3f, 1.3f, 1.3f, 1.3f }, 7.2f, 16
};
StMODEPAR MODE_JLOW_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 2.0f, 2.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_JLOW_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_JLOW_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_JLOW_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.6f, 0.6f }, { 0.5f, -0.8f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_JLOW_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.1f, 0.1f }, { 0.4f, 0.65f }, { 1.1f, 1.1f, 1.3f, 1.3f }, 7.2f, 8
};
StMODEPAR MODE_JLOW_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_JLOW_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.4f, 0.4f, 0.1f, 0.1f }, { 0.3f, 0.4f }, { 0.0f, 0.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_JLOW_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.2f, -0.1f }, { 0.85f, 0.85f, 0.85f, 0.85f }, 0.0f, 0
};
StMODEPAR MODE_JLOW_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.6f }, { 0.8f, 0.8f, 0.8f, 0.8f }, 0.0f, 0
};
StMODEPAR MODE_JLOW_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 7.2f, 16
};
StMODEPAR MODE_JLOW_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.3f, 0.3f, 1.25f, 1.25f }, { 1.0f, -0.5f }, { 2.0f, 2.0f }, 0.0f, 0
};
StMODEPAR MODE_MARKV_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_MARKV_UNLIM = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 1.15f, 1.15f }, { 1.2f, -0.95f }, { 2.4f, 2.4f }, 0.0f, 0
};
StMODEPAR MODE_MARKV_FHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 1.15f, 1.15f }, { 1.2f, -0.8f }, { 2.55f, 2.55f }, 7.2f, 8
};
StMODEPAR MODE_MARKV_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.2f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 0.0f, 0
};
StMODEPAR MODE_MARKV_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 1.9f, 1.9f, 1.9f, 1.9f }, 5.0f, 4
};
StMODEPAR MODE_MARKV_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.5f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 16
};
StMODEPAR MODE_MARKV_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.35f, 0.35f }, { 0.3f }, { 1.9f, 1.9f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_MARKV_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.25f, 0.25f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_MARKV_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.25f, 0.25f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_MARKV_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.65f, 0.65f }, { 0.6f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_MARKV_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.1f, 0.1f }, { 0.6f, 0.85f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_MARKV_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_MARKV_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.45f, 0.45f, 0.2f, 0.2f }, { 0.0f, 0.3f }, { 0.0f, 0.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_MARKV_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_MARKV_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.25f, 0.25f }, { 0.6f, 0.1f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_MARKV_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.15f }, { 1.6f, 1.6f, 1.6f, 1.6f }, 7.2f, 16
};
StMODEPAR MODE_MARKV_CANDLESTICK = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_15, &SUS_NORMAL_15 },
    { 0.35f, 0.35f, 1.3f, 1.3f }, { 0.9f, -0.6f }, { 2.3f, 2.3f }, 0.0f, 0
};
StMODEPAR MODE_MONTE_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_MONTE_UNLIM = {
    { 1.0f, 1.0f, 0.65f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 1.15f, 1.15f }, { 1.2f, -0.95f }, { 2.5f, 2.5f }, 0.0f, 0
};
StMODEPAR MODE_MONTE_FHOP = {
    { 1.0f, 1.0f, 0.65f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 1.15f, 1.15f }, { 1.2f, -0.8f }, { 2.6f, 2.6f }, 7.2f, 8
};
StMODEPAR MODE_MONTE_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.0f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_MONTE_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_MONTE_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 16
};
StMODEPAR MODE_MONTE_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.3f, 0.3f, 0.4f, 0.4f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 7.2f, 8
};
StMODEPAR MODE_MONTE_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.25f, 0.25f }, { 0.5f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_MONTE_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.25f, 0.25f, 0.25f, 0.25f }, { 0.5f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_MONTE_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.5f, 0.5f }, { 0.5f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_MONTE_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.5f, 0.85f }, { 1.0f, 1.0f, 1.2f, 1.2f }, 7.2f, 8
};
StMODEPAR MODE_MONTE_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_MONTE_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.4f, 0.4f, 0.1f, 0.1f }, { 0.3f, 0.3f }, { 0.0f, 0.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_MONTE_STREET = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_MONTE_ROWND = {
    { 0.9f, 0.9f, 0.9f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.2f, 0.2f }, { 0.8f, 0.25f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_MONTE_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.5f, 1.5f, 1.5f, 1.5f }, 7.2f, 16
};
StMODEPAR MODE_MONTE_CANDLESTICK = {
    { 1.0f, 1.0f, 0.65f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_10, &SUS_NORMAL_10 },
    { 0.35f, 0.35f, 1.35f, 1.35f }, { 1.0f, -0.6f }, { 2.5f, 2.5f }, 0.0f, 0
};
StMODEPAR MODE_TOUN_NOR = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f },
    { 0.0f, -0.1f }, { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0
};
StMODEPAR MODE_TOUN_UNLIM = {
    { 1.0f, 1.0f, 0.65f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 1.0f, 1.0f }, { 1.2f, -0.95f }, { 2.5f, 2.5f }, 0.0f, 0
};
StMODEPAR MODE_TOUN_FHOP = {
    { 1.0f, 1.0f, 0.65f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 1.0f, 1.0f }, { 1.2f, -0.8f }, { 2.6f, 2.6f }, 7.2f, 8
};
StMODEPAR MODE_TOUN_LIFT = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.2f }, { 1.2f, 1.2f, 1.2f, 1.2f }, 0.0f, 0
};
StMODEPAR MODE_TOUN_LIFT_SUIHEI = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.3f }, { 1.8f, 1.8f, 1.8f, 1.8f }, 5.0f, 4
};
StMODEPAR MODE_TOUN_LIFT_ROLL = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.5f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 7.2f, 16
};
StMODEPAR MODE_TOUN_LIFT_PITCH = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.25f, 0.25f }, { 0.3f }, { 1.9f, 1.9f, 1.9f, 1.9f }, 7.2f, 8
};
StMODEPAR MODE_TOUN_LIFT_RTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 1.5f, 0.0f, 0.0f, 1.5f }, 24.0f, 64
};
StMODEPAR MODE_TOUN_LIFT_LTAIKAKU = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.3f }, { 0.0f, 1.5f, 1.5f }, 24.0f, 32
};
StMODEPAR MODE_TOUN_BUNNYHOP = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.45f, 0.45f }, { 0.5f, -1.0f }, { 1.2f, 1.2f, 1.0f, 1.0f }, 7.2f, 8
};
StMODEPAR MODE_TOUN_SHRINPBACK = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.2f, 0.2f, 0.1f, 0.1f }, { 0.6f, 0.75f }, { 1.1f, 1.1f, 1.3f, 1.3f }, 7.2f, 8
};
StMODEPAR MODE_TOUN_TRANSFORM = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 }, { 0.0f }, { 0.0f },
    { 1.0f, 1.0f, 1.0f, 1.0f }, 8.0f, 2
};
StMODEPAR MODE_TOUN_RHOP = {
    { 1.0f, 1.0f, 0.6f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.35f, 0.35f, 0.15f, 0.15f }, { 0.3f, 0.3f }, { 0.0f, 0.0f, 2.0f, 2.0f }, 7.2f, 8
};
StMODEPAR MODE_TOUN_STREET = {
    { 0.9f, 1.0f, 0.7f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_05, &SUS_NORMAL_05 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.5f, -0.1f }, { 1.7f, 1.7f, 1.7f, 1.7f }, 0.0f, 0
};
StMODEPAR MODE_TOUN_ROWND = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.15f, 0.15f, 0.15f, 0.15f }, { 0.7f, 0.05f }, { 0.9f, 0.9f, 0.9f, 0.9f }, 0.0f, 0
};
StMODEPAR MODE_TOUN_SIDEKOKE = {
    { 1.0f, 1.0f, 1.0f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_00 },
    { 0.1f, 0.1f, 0.1f, 0.1f }, { 0.15f }, { 1.55f, 1.55f, 1.55f, 1.55f }, 7.2f, 16
};
StMODEPAR MODE_TOUN_CANDLESTICK = {
    { 1.0f, 1.0f, 0.65f }, { &SUS_NORMAL_00, &SUS_NORMAL_00, &SUS_NORMAL_12, &SUS_NORMAL_12 },
    { 0.3f, 0.3f, 1.3f, 1.3f }, { 1.0f, -0.65f }, { 2.5f, 2.5f }, 0.0f, 0
};
