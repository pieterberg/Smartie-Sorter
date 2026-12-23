// Project name: Smartie Sorter 3000
// File name:    EEPROM_addresses.h
// File type:    C++ header file
// Created by:   Pieter van den Berg
// Created on:   18 December 2026

// A common header file for implementing the EEPROM addresses as defined in ./documentation/management.md

#pragma once

#include <Arduino.h>

// Define the EEPROM addresses of the operating modes
const int8_t eeAddressChocolateMode = 0;    // uint8_t (1 byte)
const int8_t eeAddressSortingMode   = 1;    // uint8_t (1 byte)

// Define the EEPROM addresses for the total number of sorted Smarties
const int8_t eeAddressTotalNumberOfSortedSmartiesRed     = 2;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesOrange  = 4;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesYellow  = 6;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesGreen   = 8;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesBlue    = 10;      // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesMauve   = 12;      // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesPink    = 14;      // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesBrown   = 16;      // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedSmartiesUnknown = 18;      // uint16_t (2 bytes)

// Define the EEPROM addresses for the total number of sorted M&M's
const int8_t eeAddressTotalNumberOfSortedMMsRed     = 20;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedMMsOrange  = 22;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedMMsYellow  = 24;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedMMsGreen   = 26;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedMMsBlue    = 28;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedMMsBrown   = 30;       // uint16_t (2 bytes)
const int8_t eeAddressTotalNumberOfSortedMMsUnknown = 32;       // uint16_t (2 bytes)

// Define the EEPROM addresses for the Smartie Arm Servo stops
const int8_t eeAddressSmartieArmServoStop1 = 34;        // uint16_t (2 bytes)
const int8_t eeAddressSmartieArmServoStop2 = 36;        // uint16_t (2 bytes)
const int8_t eeAddressSmartieArmServoStop3 = 38;        // uint16_t (2 bytes)

// Define the EEPROM addresses for the calibration states of the Smartie Arm Servo stops
const int8_t eeAddressSmartieArmServoStop1CalibrationState = 40;        // uint8_t (1 bytes)
const int8_t eeAddressSmartieArmServoStop2CalibrationState = 41;        // uint8_t (1 bytes)
const int8_t eeAddressSmartieArmServoStop3CalibrationState = 42;        // uint8_t (1 bytes)

// Define the EEPROM addresses for the Smartie Hopper Servo stops
const int8_t eeAddressSmartieHopperServoStop1 = 43;     // uint16_t (2 bytes)
const int8_t eeAddressSmartieHopperServoStop2 = 45;     // uint16_t (2 bytes)

// Define the EEPROM addresses for the calibration states of the Smartie Hopper Servo stops
const int8_t eeAddressSmartieHopperServoStop1CalibrationState = 47;     // uint8_t (1 bytes)
const int8_t eeAddressSmartieHopperServoStop2CalibrationState = 48;     // uint8_t (1 bytes)

