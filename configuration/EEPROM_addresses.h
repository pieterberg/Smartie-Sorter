// Project name: Smartie Sorter 3000
// File name:    EEPROM_addresses.h
// File type:    C++ header file
// Created by:   Pieter van den Berg
// Created on:   18 December 2026

// A common header file for implementing the EEPROM addresses as defined in ./documentation/management.md

#pragma once

#include <Arduino.h>

// Define the EEPROM addresses of the operating modes
const byte eeAddressChocolateMode = 0;      // uint8_t (1 byte)
const byte eeAddressSortingMode   = 1;      // uint8_t (1 byte)

// Define the EEPROM addresses for the total number of sorted Smarties
const byte eeAddressTotalNumberOfSortedSmartiesRed     = 2;       // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesOrange  = 4;       // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesYellow  = 6;       // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesGreen   = 8;       // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesBlue    = 10;      // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesMauve   = 12;      // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesPink    = 14;      // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesBrown   = 16;      // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedSmartiesUnknown = 18;      // uint16_t (2 bytes)

// Define the EEPROM addresses for the total number of sorted M&M's
const byte eeAddressTotalNumberOfSortedMMsRed     = 20;     // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedMMsOrange  = 22;     // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedMMsYellow  = 24;     // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedMMsGreen   = 26;     // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedMMsBlue    = 28;     // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedMMsBrown   = 30;     // uint16_t (2 bytes)
const byte eeAddressTotalNumberOfSortedMMsUnknown = 32;     // uint16_t (2 bytes)

// Define the EEPROM addresses for the Smartie Arm Servo stops
const byte eeAddressSmartieArmServoStop1 = 34;      // uint16_t (2 bytes)
const byte eeAddressSmartieArmServoStop2 = 36;      // uint16_t (2 bytes)
const byte eeAddressSmartieArmServoStop3 = 38;      // uint16_t (2 bytes)

// Define the EEPROM addresses for the calibration states of the Smartie Arm Servo stops
const byte eeAddressSmartieArmServoStop1CalibrationState = 40;      // uint8_t (1 bytes)
const byte eeAddressSmartieArmServoStop2CalibrationState = 41;      // uint8_t (1 bytes)
const byte eeAddressSmartieArmServoStop3CalibrationState = 42;      // uint8_t (1 bytes)

// Define the EEPROM addresses for the Smartie Hopper Servo stops
const byte eeAddressSmartieHopperServoStop1 = 43;     // uint16_t (2 bytes)
const byte eeAddressSmartieHopperServoStop2 = 45;     // uint16_t (2 bytes)

// Define the EEPROM addresses for the calibration states of the Smartie Hopper Servo stops
const byte eeAddressSmartieHopperServoStop1CalibrationState = 47;     // uint8_t (1 bytes)
const byte eeAddressSmartieHopperServoStop2CalibrationState = 48;     // uint8_t (1 bytes)

