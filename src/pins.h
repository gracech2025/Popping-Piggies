#pragma once
// =============================================================================
//  pins.h — EVERY pin number in the project lives in this one file.
//
//  The ESP32 pins below come from the team's hand-labelled ESP32-S3-DevKitC-1
//  pinout diagram. They have not been checked on the real board yet.
// =============================================================================

#include <stdint.h>

// -----------------------------------------------------------------------------
//  ESP32 GPIO pins
// -----------------------------------------------------------------------------

// Both pin expanders (MCP23017) share ONE I2C bus. They have different
// addresses, so the ESP32 can talk to each chip separately over the same 2 wires.
#define I2C_PORT        0
#define I2C_SCL_GPIO    13
#define I2C_SDA_GPIO    14
#define EXP1_ADDR       0x20   // pin expander 1 (A0-A2 tied to GND)
#define EXP2_ADDR       0x21   // pin expander 2 (A0 tied high)

// Speaker: ESP32 -> PCM5102A DAC (I2S) -> TPA3110 amplifier -> speakers
// TO CHECK: if the board's module is a WROOM-2 (N16R8V), GPIO 47/48 may run at
// 1.8 V, which the DAC may not read. GPIO 48 also drives the board's RGB LED,
// so that LED may flicker while sound plays (harmless).
#define AUDIO_BCK_GPIO  48   // bit clock          (DAC pin "BCK")
#define AUDIO_DIN_GPIO  47   // audio data         (DAC pin "DIN")
#define AUDIO_LCK_GPIO  21   // left/right clock   (DAC pin "LCK", a.k.a. WS)

// HUB75 LED display: 13 pins, through 74AHCT245 level shifters.
// Not used by the code yet (the LED display branch isn't merged).
//   "Hub75 Right" group (8 pins): GPIO 4, 5, 6, 7, 15, 16, 17, 18
//   "Hub75 Left" group (5 pins):  GPIO 8, 9, 10, 11, 12
// Labelled on the diagram so far:
#define HUB75_OE_GPIO   4
#define HUB75_R1_GPIO   18
#define HUB75_LAT_GPIO  8
#define HUB75_D_GPIO    9
#define HUB75_G1_GPIO   12
// Still to assign (on the schematic these groups carry these signals):
//   Right: B1, R2, B2, A, C, CLK -> GPIO 5, 6, 7, 15, 16, 17 (order unknown)
//   Left:  B, G2                 -> GPIO 10, 11 (order unknown)

// -----------------------------------------------------------------------------
//  Pin expander pins
//  Each expander has 16 pins, numbered 0-15 here:
//    0-7  = GPA0-GPA7
//    8-15 = GPB0-GPB7
// -----------------------------------------------------------------------------

#define EXP1  0   // which expander (used in the tables below)
#define EXP2  1
#define NUM_EXPANDERS 2

// ---- Doors (motors) ----
// Each door motor is driven by 2 pins on a DRV8833 motor driver (IN1 and IN2):
//   IN1=1, IN2=0 -> open     IN1=0, IN2=1 -> close     both 0 -> stop
// If a door moves the wrong way, swap its IN1 and IN2 numbers below.
typedef struct {
    const char *name;   // motor label on the schematic
    uint8_t expander;   // EXP1 or EXP2
    uint8_t in1;        // expander pin 0-15
    uint8_t in2;        // expander pin 0-15
} door_pins_t;

#define NUM_DOORS 9

// Taken from the schematic (pin expander side). There is no M9 on the schematic.
// WARNING (hardware): M10's driver is controlled through IN3/IN4, but M10 is
// wired to OUT1/OUT2, so M10 won't move until that wiring is fixed.
#define DOOR_PINS_TABLE {          \
    /* name   expander  IN1  IN2 */ \
    { "M1",   EXP1,      5,   6 },  /* GPA5, GPA6 */ \
    { "M2",   EXP1,      7,   8 },  /* GPA7, GPB0 */ \
    { "M3",   EXP1,     11,  12 },  /* GPB3, GPB4 */ \
    { "M4",   EXP1,      9,  10 },  /* GPB1, GPB2 */ \
    { "M5",   EXP2,      2,   3 },  /* GPA2, GPA3 */ \
    { "M6",   EXP2,      0,   1 },  /* GPA0, GPA1 */ \
    { "M7",   EXP2,      6,   7 },  /* GPA6, GPA7 */ \
    { "M8",   EXP2,      4,   5 },  /* GPA4, GPA5 */ \
    { "M10",  EXP1,     13,  14 },  /* GPB5, GPB6 */ \
}

// ---- Break beams ----
// 5 IR break-beam receivers on expander 1, GPA0-GPA4 (BB_RX1-BB_RX5).
// A receiver pin reads 1 normally and 0 when the beam is broken.
// Only one door is open at a time, so ANY broken beam counts as a hit.
#define NUM_BEAMS      5
#define BEAM_EXPANDER  EXP1
#define BEAM_PIN_MASK  0x001F   // bits 0-4 = GPA0-GPA4

// ---- LED strips (not used by the code yet) ----
//   Expander 1: pin 15 (GPB7) = LS9
//   Expander 2: pins 8-15 (GPB0-GPB7) = LS8, LS10, LS11, LS12, LS13, LS14, LS16, LS15

// ---- Which expander pins are inputs ----
// 1 = input, 0 = output. Everything that isn't a beam is an output (starts LOW = off).
#define EXP1_INPUT_MASK  BEAM_PIN_MASK
#define EXP2_INPUT_MASK  0x0000
