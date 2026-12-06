/*
 * sensor_sim.h
 *
 *  Created on: Dec 5, 2026
 *      Author: Ebrar Kurtoglu
 */

#ifndef SENSOR_SIM_H
#define SENSOR_SIM_H

#include <stdint.h>

void SensorSim_GetSample(uint32_t tick, uint16_t *smoke_raw,
                         uint16_t *temp_raw, uint8_t *reset_req);

#endif /* SENSOR_SIM_H */
