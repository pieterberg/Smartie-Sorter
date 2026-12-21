// Project name: Smartie Sorter 3000
// File name:    smartie_sorter.h
// File type:    C++ header file
// Created by:   Pieter van den Berg
// Created on:   21 December 2026

// The C++ header file containing the function definitions for ./smartie_sorter/smartie_sorter.cpp

#pragma once

#include <Arduino.h>
#include "calibrated_values.h"
#include "TCS3200_colour_sensor.h"

// Smartie colours
enum Smartie
{
  RED,
  ORANGE,
  YELLOW,
  GREEN,
  BLUE,
  MAUVE,
  PINK,
  BROWN,
  NO_SMARTIE,
  UNKNOWN_SMARTIE
};

Smartie detectSmartieColour();
void printMainMenu();
void printDivider();
void printCalibrationMenu();
void calibrateColorFrequency(int selectedColour);
void OpenSmartieColourCalibrationMenu();
void calibrateSmartieColours(int selectedColour);

