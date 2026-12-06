/*
 * sensor_sim.c
 *
 *  Created on: Dec 5, 2026
 *      Author: Ebrar Kurtoglu
 */

#include "sensor_sim.h"

/* Fiziksel degerden ham ADC degerine cevirim (fire_logic ile ayni olcek) */
#define SMOKE(p)   (50 + (p) * 40)     /* %p duman      */
#define TEMP(c)    (50 + (c) * 40)     /* c derece      */
#define OPEN       4095                /* sensor kopuk  */
#define SHORT      0                   /* kisa devre    */

typedef struct
{
    uint16_t smoke_raw;
    uint16_t temp_raw;
    uint8_t  reset_req;    /* 1 = bu saniyede butona basildi */
} SimStep_t;

static const SimStep_t sim_table[] =
{
    /* 1) Normal ortam -> NORMAL */
    { SMOKE(10), TEMP(24), 0 },
    { SMOKE(11), TEMP(24), 0 },
    { SMOKE(10), TEMP(25), 0 },

    /* 2) Tek seferlik sicrama -> alarm OLMAMALI */
    { SMOKE(80), TEMP(25), 0 },
    { SMOKE(12), TEMP(25), 0 },

    /* 3) Gercek duman -> 3. olcumde ALARM */
    { SMOKE(65), TEMP(26), 0 },
    { SMOKE(70), TEMP(27), 0 },
    { SMOKE(75), TEMP(28), 0 },
    { SMOKE(78), TEMP(29), 0 },

    /* 4) Duman surerken butona basildi -> ALARM'da KALMALI */
    { SMOKE(76), TEMP(29), 1 },

    /* 5) Duman temizlendi, buton yok -> ALARM kilitli kalir */
    { SMOKE(20), TEMP(27), 0 },
    { SMOKE(12), TEMP(26), 0 },

    /* 6) Butona basildi -> NORMAL */
    { SMOKE(11), TEMP(25), 1 },
    { SMOKE(10), TEMP(25), 0 },

    /* 7) Sicaklik sensoru koptu -> FAULT */
    { SMOKE(10), OPEN,     0 },
    { SMOKE(10), OPEN,     0 },

    /* 8) Duman sensoru kisa devre -> FAULT */
    { SHORT,     TEMP(25), 0 },

    /* 9) Sensorler duzeldi -> NORMAL */
    { SMOKE(10), TEMP(25), 0 },

    /* 10) Duman arizali + sicaklik yukseliyor -> ALARM (alarm oncelikli) */
    { SHORT,     TEMP(50), 0 },
    { SHORT,     TEMP(60), 0 },
    { SHORT,     TEMP(63), 0 },
    { SHORT,     TEMP(66), 0 },

    /* 11) Sicaklik dustu, butona basildi -> duman hala arizali: FAULT */
    { SHORT,     TEMP(40), 1 },

    /* 12) Her sey duzeldi -> NORMAL, senaryo basa doner */
    { SMOKE(10), TEMP(25), 0 },
};

#define SIM_STEPS  (sizeof(sim_table) / sizeof(sim_table[0]))

void SensorSim_GetSample(uint32_t tick, uint16_t *smoke_raw,
                         uint16_t *temp_raw, uint8_t *reset_req)
{
    const SimStep_t *step = &sim_table[tick % SIM_STEPS];

    *smoke_raw = step->smoke_raw;
    *temp_raw  = step->temp_raw;
    *reset_req = step->reset_req;
}
