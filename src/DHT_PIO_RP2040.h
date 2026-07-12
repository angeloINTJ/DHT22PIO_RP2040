/**
 * @file DHT_PIO_RP2040.h
 * @brief Convenience header — includes the complete DHT_PIO_RP2040 library.
 *
 * Hardware-accelerated DHT sensor library for the Raspberry Pi Pico / Pico W.
 * Offloads the entire 1-Wire protocol to the RP2040's PIO coprocessor.
 *
 * Supported sensors:
 *   - DHT22 (AM2302) via DHT22PIO
 *   - DHT21 (AM2301) via DHT22PIO (identical protocol)
 *   - DHT11        via DHT11PIO
 *
 * @author Ângelo Moisés Alves
 * @version 2.0.0
 * @license MIT
 */

#pragma once

#include "DHTBus.h"
#include "DHT22PIO.h"
#include "DHT11PIO.h"
