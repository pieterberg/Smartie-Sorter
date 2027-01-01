// Project name: Smartie Sorter 3000
// File name:    pins.h
// File type:    C++ header file
// Created by:   Pieter van den Berg
// Created on:   18 December 2026

// A common header file for implementing the pin assignments as defined in ./documentation/electronics.md

#pragma once

#include <Arduino.h>

// Define the LED pin
constexpr int8_t LED_TRANSISTOR_PIN = 2;

// Define the arcade game button pins
constexpr int8_t BUTTON_1_PIN = 3; // The blue arcade game button
constexpr int8_t BUTTON_2_PIN = 4; // The left white arcade game button
constexpr int8_t BUTTON_3_PIN = 5; // The right white arcade game button

// Define the servo pins
constexpr int8_t SMARTIE_ARM_SERVO_PIN = 9;
constexpr int8_t SMARTIE_HOPPER_SERVO_PIN = 10;
