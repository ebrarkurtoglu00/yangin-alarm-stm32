/*
 * fire_logic.c
 *
 *  Created on: Dec 5, 2026
 *      Author: Ebrar Kurtoglu
 */

#include "fire_logic.h"

/* ---- Yardimci fonksiyonlar (sadece bu dosyada kullanilir) ---- */

static uint8_t IsValid(uint16_t raw)
{
    return (raw >= ADC_VALID_MIN) && (raw <= ADC_VALID_MAX);
}

static uint8_t RawToSmokePct(uint16_t raw)
{
    /* 50 -> %0, 4050 -> %100 (dogrusal) */
    return (uint8_t)(((uint32_t)(raw - ADC_VALID_MIN) * 100U) /
                     (ADC_VALID_MAX - ADC_VALID_MIN));
}

static int16_t RawToTempX10(uint16_t raw)
{
    /* 50 -> 0.0 C, 4050 -> 100.0 C (dogrusal), sonuc x10 */
    return (int16_t)(((uint32_t)(raw - ADC_VALID_MIN) * 1000U) /
                     (ADC_VALID_MAX - ADC_VALID_MIN));
}

static uint8_t IsOverThreshold(const FireSystem_t *sys)
{
    uint8_t smoke_over = (!sys->smoke_fault) && (sys->smoke_pct >= SMOKE_ALARM_PCT);
    uint8_t temp_over  = (!sys->temp_fault)  && (sys->temp_c_x10 >= TEMP_ALARM_C_X10);
    return smoke_over || temp_over;
}

static uint8_t AnyFault(const FireSystem_t *sys)
{
    return sys->smoke_fault || sys->temp_fault;
}

/* ---- Disariya acik fonksiyonlar ---- */

void FireLogic_Init(FireSystem_t *sys)
{
    *sys = (FireSystem_t){0};     /* tum alanlari sifirla */
    sys->state = STATE_NORMAL;
}

void FireLogic_Update(FireSystem_t *sys, uint16_t smoke_raw, uint16_t temp_raw)
{
    /* 1) Ham degerleri kaydet, gecerlilik kontrolu */
    sys->smoke_raw   = smoke_raw;
    sys->temp_raw    = temp_raw;
    sys->smoke_fault = !IsValid(smoke_raw);
    sys->temp_fault  = !IsValid(temp_raw);

    /* 2) Gecerli olanlari fiziksel birime cevir */
    sys->smoke_pct  = sys->smoke_fault ? 0 : RawToSmokePct(smoke_raw);
    sys->temp_c_x10 = sys->temp_fault  ? 0 : RawToTempX10(temp_raw);

    /* 3) Art arda esik asimi sayaci */
    if (IsOverThreshold(sys))
    {
        if (sys->over_count < ALARM_CONFIRM_COUNT)
        {
            sys->over_count++;
        }
    }
    else
    {
        sys->over_count = 0;
    }

    /* 4) Durum gecisleri */
    switch (sys->state)
    {
        case STATE_NORMAL:
        case STATE_FAULT:
            if (sys->over_count >= ALARM_CONFIRM_COUNT)
            {
                sys->state = STATE_ALARM;
            }
            else if (AnyFault(sys))
            {
                sys->state = STATE_FAULT;
            }
            else
            {
                sys->state = STATE_NORMAL;
            }
            break;

        case STATE_ALARM:
            /* Alarm kilitli: sadece buton ile cikilir */
            break;

        default:
            sys->state = STATE_FAULT;   /* beklenmeyen durum: guvenli tarafa gec */
            break;
    }
}

void FireLogic_ResetRequest(FireSystem_t *sys)
{
    if (sys->state != STATE_ALARM)
    {
        return;                 /* alarm yoksa sifirlanacak bir sey yok */
    }

    if (IsOverThreshold(sys))
    {
        return;                 /* kosul suruyor: alarmda kal */
    }

    sys->over_count = 0;
    sys->state = AnyFault(sys) ? STATE_FAULT : STATE_NORMAL;
}

const char *FireLogic_StateName(SystemState_t state)
{
    switch (state)
    {
        case STATE_NORMAL: return "NORMAL";
        case STATE_ALARM:  return "ALARM";
        case STATE_FAULT:  return "FAULT";
        default:           return "UNKNOWN";
    }
}
