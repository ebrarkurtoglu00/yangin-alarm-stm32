/* PC senaryo testi: fire_logic + sensor_sim.
 * Derleme:
 *       firmware/yangin_alarm/Core/Inc test/pc_test.c \
 *       firmware/yangin_alarm/Core/Src/fire_logic.c \
 *       firmware/yangin_alarm/Core/Src/sensor_sim.c -o pc_test
 */
#include <stdio.h>
#include "fire_logic.h"
#include "sensor_sim.h"

static const SystemState_t expected[] =
{
    STATE_NORMAL, STATE_NORMAL, STATE_NORMAL,                 /* 1) normal ortam        */
    STATE_NORMAL, STATE_NORMAL,                               /* 2) tek sicrama         */
    STATE_NORMAL, STATE_NORMAL, STATE_ALARM, STATE_ALARM,     /* 3) gercek duman        */
    STATE_ALARM,                                              /* 4) kosul surerken reset*/
    STATE_ALARM, STATE_ALARM,                                 /* 5) alarm kilitli       */
    STATE_NORMAL, STATE_NORMAL,                               /* 6) reset               */
    STATE_FAULT, STATE_FAULT,                                 /* 7) sicaklik kopuk      */
    STATE_FAULT,                                              /* 8) duman kisa devre    */
    STATE_NORMAL,                                             /* 9) duzeldi             */
    STATE_FAULT, STATE_FAULT, STATE_FAULT, STATE_ALARM,       /* 10) alarm oncelikli    */
    STATE_FAULT,                                              /* 11) reset, ariza surer */
    STATE_NORMAL,                                             /* 12) her sey normal     */
};
#define STEPS  (sizeof(expected) / sizeof(expected[0]))

int main(void)
{
    FireSystem_t fire;
    unsigned fail = 0;
    FireLogic_Init(&fire);
    printf("PC testi: fire_logic + sensor_sim (%u adim)\n\n", (unsigned)STEPS);
    for (uint32_t t = 0; t < STEPS; t++)
    {
        uint16_t smoke_raw, temp_raw; uint8_t reset_req;
        SensorSim_GetSample(t, &smoke_raw, &temp_raw, &reset_req);
        FireLogic_Update(&fire, smoke_raw, temp_raw);
        if (reset_req) FireLogic_ResetRequest(&fire);
        int ok = (fire.state == expected[t]);
        if (!ok) fail++;
        printf("[%2lu s] Duman: ", (unsigned long)t);
        if (fire.smoke_fault) printf("ARIZA "); else printf("%3u %% ", fire.smoke_pct);
        printf("| Sicaklik: ");
        if (fire.temp_fault) printf("ARIZA  "); else printf("%2d.%d C ", fire.temp_c_x10/10, fire.temp_c_x10%10);
        printf("| %s| Durum: %-6s | Beklenen: %-6s %s\n", reset_req ? "RESET " : "      ",
               FireLogic_StateName(fire.state), FireLogic_StateName(expected[t]), ok ? "[OK]" : "[HATA]");
    }
    printf("\nSonuc: %u/%u adim basarili\n", (unsigned)(STEPS - fail), (unsigned)STEPS);
    return fail ? 1 : 0;
}
