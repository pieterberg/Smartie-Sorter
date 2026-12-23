// Project name: Smartie Sorter 3000
// File name:    pins.h
// File type:    C++ header file
// Created by:   Pieter van den Berg
// Created on:   18 December 2026

// A common header file for implementing the pin assignments as defined in ./documentation/electronics.md

#pragma once

#include <Arduino.h>

// Define the LED pin
const int8_t LEDTransistorPin = 2;

// Define the arcade game button pins
const int8_t button1Pin = 3;  // The blue arcade game button
const int8_t button2Pin = 4;  // The left white arcade game button
const int8_t button3Pin = 5;  // The right white arcade game button

// Define the servo pins
const int8_t smartieArmServoPin = 9;
const int8_t smartieHopperServoPin = 10;

