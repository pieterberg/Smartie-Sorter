// Project name: Smartie Sorter 3000
// File name:    management.h
// File type:    C++ header file
// Created by:   Pieter van den Berg
// Created on:   19 December 2026

// The C++ header file containing the function definitions for ./management/management.cpp

#pragma once

#include <Arduino.h>

// The main Arduino functions
void setup();
void loop();

// The main Smartie Sorter 3000 management menu
void printMainMenu();

// The functions for initialising the EEPROM
void printEEPROMMenu();
void confirmInitialiseEEPROM();
void initialiseEEPROM();

// The main servo calibration menu
void printServoCalibrationMenu();

// The functions for calibrating the Smartie Arm Servo
void printSmartieArmServoCalibrationMenu();
void resetSmartieArmServoCalibrationStates();
void calibrateSmartieArmServoStop1();
void calibrateSmartieArmServoStop2();
void calibrateSmartieArmServoStop3();
void canViewSmartieArmServoStop1();
void canViewSmartieArmServoStop2();
void canViewSmartieArmServoStop3();
void viewSmartieArmServoStop1();
void viewSmartieArmServoStop2();
void viewSmartieArmServoStop3();

// The functions for calibrating the Smartie Hopper Servo
void printSmartieHopperServoCalibrationMenu();
void calibrateSmartieHopperServoStop1();
void calibrateSmartieHopperServoStop2();
void viewSmartieHopperServoStop1();
void viewSmartieHopperServoStop2();

// The functions for viewing and managing the number of sorted Smarties and M&M's
void printSortingDataMenu();
void viewSortedSmarties();
void viewSortedMMs();
void confirmResetNumberOfSortedSmarties();
void confirmResetNumberOfSortedMMs();
void resetNumberOfSortedSmarties();
void resetNumberOfSortedMMs();

// The divider that separates the different menu screens
void printDivider();
