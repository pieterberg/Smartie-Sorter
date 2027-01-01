// Project name: Smartie Sorter 3000
// File name:    EEPROM_addresses.h
// File type:    C++ header file
// Created by:   Pieter van den Berg
// Created on:   18 December 2026

// A common header file for implementing the EEPROM addresses as defined in ./documentation/management.md

#pragma once

#include <Arduino.h>

// Define the EEPROM addresses of the operating modes
constexpr int8_t EE_ADDR_CHOCOLATE_MODE = 0; // uint8_t (1 byte)
constexpr int8_t EE_ADDR_SORTING_MODE = 1;   // uint8_t (1 byte)

// Define the EEPROM addresses for the total number of sorted Smarties
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_RED = 2;      // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_ORANGE = 4;   // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_YELLOW = 6;   // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_GREEN = 8;    // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_BLUE = 10;    // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_MAUVE = 12;   // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_PINK = 14;    // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_BROWN = 16;   // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_UNKNOWN = 18; // uint16_t (2 bytes)

// Define the EEPROM addresses for the total number of sorted M&M's
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_MMS_RED = 20;     // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_MMS_ORANGE = 22;  // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_MMS_YELLOW = 24;  // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_MMS_GREEN = 26;   // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_MMS_BLUE = 28;    // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_MMS_BROWN = 30;   // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_TOTAL_NUMBER_SORTED_MMS_UNKNOWN = 32; // uint16_t (2 bytes)

// Define the EEPROM addresses for the Smartie Arm Servo stops
constexpr int8_t EE_ADDR_SMARTIE_ARM_SERVO_STOP_1 = 34; // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_SMARTIE_ARM_SERVO_STOP_2 = 36; // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_SMARTIE_ARM_SERVO_STOP_3 = 38; // uint16_t (2 bytes)

// Define the EEPROM addresses for the calibration states of the Smartie Arm Servo stops
constexpr int8_t EE_ADDR_SMARTIE_ARM_SERVO_STOP_1_CALIBRATION_STATE = 40; // uint8_t (1 bytes)
constexpr int8_t EE_ADDR_SMARTIE_ARM_SERVO_STOP_2_CALIBRATION_STATE = 41; // uint8_t (1 bytes)
constexpr int8_t EE_ADDR_SMARTIE_ARM_SERVO_STOP_3_CALIBRATION_STATE = 42; // uint8_t (1 bytes)

// Define the EEPROM addresses for the Smartie Hopper Servo stops
constexpr int8_t EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_1 = 43; // uint16_t (2 bytes)
constexpr int8_t EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_2 = 45; // uint16_t (2 bytes)

// Define the EEPROM addresses for the calibration states of the Smartie Hopper Servo stops
constexpr int8_t EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_1_CALIBRATION_STATE = 47; // uint8_t (1 bytes)
constexpr int8_t EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_2_CALIBRATION_STATE = 48; // uint8_t (1 bytes)
