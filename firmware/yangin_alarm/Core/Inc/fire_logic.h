/*
 * fire_logic.h
 *
 *  Created on: Dec 5, 2026
 *      Author: Ebrar Kurtoglu
 */

#ifndef FIRE_LOGIC_H
#define FIRE_LOGIC_H

#include <stdint.h>

/* ---- Esik degerleri ---- */
#define ADC_VALID_MIN          50     /* altinda: kisa devre        */
#define ADC_VALID_MAX          4050   /* ustunde: sensor kopuk      */
#define SMOKE_ALARM_PCT        60     /* duman alarm esigi (%)      */
#define TEMP_ALARM_C_X10       570    /* sicaklik esigi: 57.0 C     */
#define ALARM_CONFIRM_COUNT    3      /* art arda olcum sayisi      */

/* ---- Sistem durumlari ---- */
typedef enum
{
    STATE_NORMAL = 0,
    STATE_ALARM,
    STATE_FAULT
} SystemState_t;

/* ---- Sistemin tum bilgileri ---- */
typedef struct
{
    uint16_t smoke_raw;      /* ham ADC degeri (0-4095) */
    uint16_t temp_raw;
    uint8_t  smoke_pct;      /* duman, % olarak         */
    int16_t  temp_c_x10;     /* sicaklik x10            */
    uint8_t  smoke_fault;    /* 1 = sensor arizali      */
    uint8_t  temp_fault;
    uint8_t  over_count;     /* art arda esik asim sayaci */
    SystemState_t state;
} FireSystem_t;

void FireLogic_Init(FireSystem_t *sys);
void FireLogic_Update(FireSystem_t *sys, uint16_t smoke_raw, uint16_t temp_raw);
void FireLogic_ResetRequest(FireSystem_t *sys);
const char *FireLogic_StateName(SystemState_t state);

#endif /* FIRE_LOGIC_H */
