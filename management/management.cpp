// Project name: Smartie Sorter 3000
// File name:    management.cpp
// File type:    C++ source file
// Created by:   Pieter van den Berg
// Created on:   14 July 2025
//
// The PlatformIO firmware for managing the Smartie Sorter 3000
//
// Includes the following functions:
//
//    - Initialise the EEPROM
//    - Calibrate the servo motors
//    - Perform the colour sensor calibration
//    - View the number of sorted Smarties and M&M's
//
// These functions can be accessed through a 9600 Baud serial channel

#include "management.h"

// Include the Arduino libraries
#include <Arduino.h>
#include <EEPROM.h>
#include <Servo.h>

// Include the common configuration files
#include "EEPROM_addresses.h"
#include "pins.h"
#include "timing.h"

// Define an enum for keeping track of the calibration states of the servo stops
enum CALIBRATION_STATE : uint8_t {
  OUT_OF_DATE = 0,
  CALIBRATED = 1
};

// Define the servo motors
Servo smartieArmServo;
Servo smartieHopperServo;

void setup() {

  // Turn on the LED lights
  pinMode(LED_TRANSISTOR_PIN, OUTPUT);
  digitalWrite(LED_TRANSISTOR_PIN, HIGH);

  // Begin a serial channel
  Serial.begin(9600);

  // Wait until the serial channel is established before printing the welcome message
  while (!Serial) {
    delay(1);
  }

  // Print the welcome message
  Serial.println(F("Welcome to the Smartie Sorter 3000's management utility"));
  Serial.println();

  // Print a divider
  printDivider();
}

void loop() {

  // Print the main menu
  printMainMenu();
}

// A function for printing the main menu
void printMainMenu() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Smartie Sorter 3000 main menu"));
  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of options
  Serial.println(F("   1. EEPROM settings"));
  Serial.println(F("   2. Servo calibration"));
  Serial.println(F("   3. Colour sensor calibration"));
  Serial.println(F("   4. Sorting data"));
  Serial.println();

  // Read the selected option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2') && (current_selection != '3') && (current_selection != '4'));

  // Print a divider
  printDivider();

  // Call the selected function
  switch (current_selection) {
    case '1':
      printEEPROMMenu();
      break;
    case '2':
      printServoCalibrationMenu();
      break;
    case '4':
      printSortingDataMenu();
      break;
  }
}

// A function for printing the EEPROM settings menu
void printEEPROMMenu() {

  // Create a variable for keeping track of the selected EEPROM setting
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("EEPROM settings menu"));
  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of EEPROM settings
  Serial.println(F("   1. Initialise the EEPROM"));
  Serial.println(F("   2. Return to the main menu"));
  Serial.println();

  // Read the selected EEPROM setting
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Print a divider
  printDivider();

  // Call the selected EEPROM setting
  switch (current_selection) {
    case '1':
      confirmInitialiseEEPROM();
      break;
    case '2':
      break;
  }
}

// A function asking for confirmation before initialising the EEPROM addresses of new Arduino boards
void confirmInitialiseEEPROM() {

  // Create a variable for keeping track of the selected confirmation option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("You are about to initialise all of the EEPROM addresses to zero"));
  Serial.println();
  Serial.println(F("This will reset the:"));
  Serial.println();
  Serial.println(F("   - Operating modes"));
  Serial.println(F("   - Servo calibration"));
  Serial.println(F("   - Number of sorted Smarties"));
  Serial.println(F("   - Number of sorted M&M's"));
  Serial.println();
  Serial.println(F("Please confirm..."));
  Serial.println();

  // Print the list of confirmation options
  Serial.println(F("   1. Yes"));
  Serial.println(F("   2. No"));
  Serial.println();

  // Read the selected confirmation option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Take the selected action
  switch (current_selection) {
    case '1':
      // Initialise the EEPROM
      initialiseEEPROM();
      break;
    case '2':
      // Abort the initialisation process
      Serial.println(F("Initialisation aborted"));
      Serial.println();
      break;
  }

  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of navigational options
  Serial.println(F("   1. Return to the EEPROM settings menu"));
  Serial.println(F("   2. Return to the main menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Print a divider
  printDivider();

  // Call the selected navigational function
  switch (current_selection) {
    case '1':
      printEEPROMMenu();
      break;
    case '2':
      break;
  }
}

// A function for initialising the EEPROM addresses of new Arduino boards
void initialiseEEPROM() {

  // Read in the EEPROM length
  const uint16_t eeprom_length = EEPROM.length();

  Serial.println(F("Initialising the EEPROM..."));
  Serial.println();

  // Initialise the EEPROM
  for (uint16_t current_address = 0; current_address < eeprom_length; current_address++) {
    
    // Reset the current EEPROM address
    EEPROM.write(current_address, 0);

    // Print the progress
    if (current_address + 1 == ceil(eeprom_length / 10.0 * 1)) {
      Serial.println(F("   [=         ]  10%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 2)) {
      Serial.println(F("   [==        ]  20%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 3)) {
      Serial.println(F("   [===       ]  30%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 4)) {
      Serial.println(F("   [====      ]  40%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 5)) {
      Serial.println(F("   [=====     ]  50%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 6)) {
      Serial.println(F("   [======    ]  60%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 7)) {
      Serial.println(F("   [=======   ]  70%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 8)) {
      Serial.println(F("   [========  ]  80%"));
    } else if (current_address + 1 == ceil(eeprom_length / 10.0 * 9)) {
      Serial.println(F("   [========= ]  90%"));
    }
  }
  Serial.println(F("   [==========] 100%"));
  Serial.println();

  // Print the completion message
  Serial.println(F("Initialisation complete"));
  Serial.println();
}

// A function for printing the sorting data menu
void printSortingDataMenu() {

  // Create a variable for keeping track of the selected sorting data option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Sorting data menu"));
  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of sorting data options
  Serial.println(F("   1. View the number of sorted Smarties"));
  Serial.println(F("   2. View the number of sorted M&M's"));
  Serial.println(F("   3. Reset the number of sorted Smarties"));
  Serial.println(F("   4. Reset the number of sorted M&M's"));
  Serial.println(F("   5. Return to the main menu"));
  Serial.println();

  // Read the selected sorting data option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2') && (current_selection != '3') && (current_selection != '4') && (current_selection != '5'));

  // Print a divider
  printDivider();

  // Call the selected sorting data option
  switch (current_selection) {
    case '1':
      viewSortedSmarties();
      break;
    case '2':
      viewSortedMMs();
      break;
    case '3':
      confirmResetNumberOfSortedSmarties();
      break;
    case '4':
      confirmResetNumberOfSortedMMs();
      break;
    case '5':
      break;
  }
}

// A function for printing the servo calibration menu
void printServoCalibrationMenu() {

  // Create a variable for keeping track of the selected servo
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Servo calibration menu"));
  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of servos
  Serial.println(F("   1. Calibrate smartie arm servo"));
  Serial.println(F("   2. Calibrate smartie hopper servo"));
  Serial.println(F("   3. Return to the main menu"));
  Serial.println();

  // Read the selected servo
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2') && (current_selection != '3'));

  // Print a divider
  printDivider();

  // Call the selected servo menu
  switch (current_selection) {
    case '1':
      printSmartieArmServoCalibrationMenu();
      break;
    case '2':
      printSmartieHopperServoCalibrationMenu();
      break;
    case '3':
      break;
  }
}

// A function for printing the Smartie Arm Servo calibration menu
void printSmartieArmServoCalibrationMenu() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Read in the calibration states of the three Smartie Arm Servo stops
  CALIBRATION_STATE smartieArmServoStop1CalibrationState;
  CALIBRATION_STATE smartieArmServoStop2CalibrationState;
  CALIBRATION_STATE smartieArmServoStop3CalibrationState;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1_CALIBRATION_STATE, smartieArmServoStop1CalibrationState);
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_2_CALIBRATION_STATE, smartieArmServoStop2CalibrationState);
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_3_CALIBRATION_STATE, smartieArmServoStop3CalibrationState);

  // Append the calibration state of each stop to the menu options
  String smartieArmServoStop1CalibrationStateMessage = "";
  String smartieArmServoStop2CalibrationStateMessage = "";
  String smartieArmServoStop3CalibrationStateMessage = "";

  if (smartieArmServoStop1CalibrationState == OUT_OF_DATE) {
    smartieArmServoStop1CalibrationStateMessage = " (out of date)";
  }

  if (smartieArmServoStop2CalibrationState == OUT_OF_DATE) {
    smartieArmServoStop2CalibrationStateMessage = " (out of date)";
  }

  if (smartieArmServoStop3CalibrationState == OUT_OF_DATE) {
    smartieArmServoStop3CalibrationStateMessage = " (out of date)";
  }

  // Print the introduction
  Serial.println(F("Smartie Arm Servo calibration menu"));
  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of Smartie Arm Servo calibration options
  Serial.println("   1. Calibrate servo stop 1" + smartieArmServoStop1CalibrationStateMessage);
  Serial.println("   2. Calibrate servo stop 2" + smartieArmServoStop2CalibrationStateMessage);
  Serial.println("   3. Calibrate servo stop 3" + smartieArmServoStop3CalibrationStateMessage);
  Serial.println("   4. View servo stop 1" + smartieArmServoStop1CalibrationStateMessage);
  Serial.println("   5. View servo stop 2" + smartieArmServoStop2CalibrationStateMessage);
  Serial.println("   6. View servo stop 3" + smartieArmServoStop3CalibrationStateMessage);
  Serial.println(F("   7. Return to the servo calibration menu"));
  Serial.println(F("   8. Return to the main menu"));
  Serial.println();

  // Read the selected option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2') && (current_selection != '3') && (current_selection != '4') && (current_selection != '5') && (current_selection != '6') && (current_selection != '7') && (current_selection != '8'));

  // Print a divider
  printDivider();

  // Call the selected option
  switch (current_selection) {
    case '1':
      resetSmartieArmServoCalibrationStates();
      break;
    case '2':
      calibrateSmartieArmServoStop2();
      break;
    case '3':
      calibrateSmartieArmServoStop3();
      break;
    case '4':
      canViewSmartieArmServoStop1();
      break;
    case '5':
      canViewSmartieArmServoStop2();
      break;
    case '6':
      canViewSmartieArmServoStop3();
      break;
    case '7':
      printServoCalibrationMenu();
      break;
    case '8':
      break;
  }
}

// A function that resets the calibrations states after the Smartie Arm is removed from the Smartie Arm servo
void resetSmartieArmServoCalibrationStates() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Print the explanation
  Serial.println(F("Please remove the Smartie Arm from the Smartie Arm Servo"));
  Serial.println(F("This will reset all of the calibration states of the three Smartie Arm Servo stops"));
  Serial.println();

  // Print the list of options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. Abort"));
  Serial.println(F("   2. Confirm and continue"));
  Serial.println();

  // Read the user input
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Call the selected option
  switch (current_selection) {
    case '1':
      // Print the confirmation message
      Serial.println(F("Calibration aborted"));
      Serial.println();
      // Print the list of options
      Serial.println(F("Please select an option..."));
      Serial.println();
      Serial.println(F("   1. Return to the Smartie Arm Servo calibration menu"));
      Serial.println();

      // Read the selected navigational option
      do {
        current_selection = Serial.read();
      } while (current_selection != '1');

      // Return to the Smartie Arm Servo calibration menu
      printDivider();
      printSmartieArmServoCalibrationMenu();
      break;
    case '2':
      // Reset the calibration states of the three Smartie Arm Servo stops
      EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1_CALIBRATION_STATE, OUT_OF_DATE);
      EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_2_CALIBRATION_STATE, OUT_OF_DATE);
      EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_3_CALIBRATION_STATE, OUT_OF_DATE);

      // Print a confirmation message
      Serial.println(F("The calibration states of the three Smartie Arm Servo stops have been reset"));
      Serial.println();

      // Start that calibration procedure
      calibrateSmartieArmServoStop1();
      break;
  }
}

// A function for calibrating the 1st stop of the Smartie Arm Servo
void calibrateSmartieArmServoStop1() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // The Savöx SH 0255 MG micro servo has an operating range of 1000 µs to 2000 µs (90°)
  // and a maximum range of 800 µs to 2200 µs (145°)
  uint16_t current_position = 2000; // [µs]

  // Initialise the Smartie Arm Servo to 2000 µs
  smartieArmServo.attach(SMARTIE_ARM_SERVO_PIN);
  smartieArmServo.writeMicroseconds(current_position);

  // Print the introduction
  Serial.println(F("Smartie Arm Servo stop 1 calibration"));
  Serial.println();

  // Print the list of calibration options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. 10 µs anti-clockwise"));
  Serial.println(F("   2.  5 µs anti-clockwise"));
  Serial.println(F("   3. 10 µs clockwise"));
  Serial.println(F("   4.  5 µs clockwise"));
  Serial.println(F("   5. Abort calibration"));
  Serial.println(F("   6. Confirm and save"));
  Serial.println();

  do {
    // Read the selected option
    current_selection = Serial.read();

    // Perform the selected action
    switch (current_selection) {
      case '1':
        current_position -= 10;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '2':
        current_position -= 5;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '3':
        current_position += 10;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '4':
        current_position += 5;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '5':
        smartieArmServo.detach();
        Serial.println(F("Calibration aborted"));
        Serial.println();
        break;
      case '6':
        // Save the calibrated position in the EEPROM
        smartieArmServo.detach();
        EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1, current_position);
        EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1_CALIBRATION_STATE, CALIBRATED);
        Serial.println(F("Calibration successful"));
        Serial.println();
        break;
    }
  } while ((current_selection != '5') && (current_selection != '6'));

  // Print a divider
  printDivider();

  // Return to the Smartie Arm Servo calibration menu
  printSmartieArmServoCalibrationMenu();
}

// A function for calibrating the 2nd stop of the Smartie Arm Servo
void calibrateSmartieArmServoStop2() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Initialise the Smartie Arm Servo to the 1st stop
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1, current_position);
  smartieArmServo.attach(SMARTIE_ARM_SERVO_PIN);
  smartieArmServo.writeMicroseconds(current_position);

  // Print the introduction
  Serial.println(F("Smartie Arm Servo stop 2 calibration"));
  Serial.println();

  // Print the list of calibration options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. 100 µs anti-clockwise"));
  Serial.println(F("   2.  50 µs anti-clockwise"));
  Serial.println(F("   3.   5 µs anti-clockwise"));
  Serial.println(F("   4. 100 µs clockwise"));
  Serial.println(F("   5.  50 µs clockwise"));
  Serial.println(F("   6.   5 µs clockwise"));
  Serial.println(F("   7. Abort calibration"));
  Serial.println(F("   8. Confirm and save"));
  Serial.println();

  do {
    // Read the selected option
    current_selection = Serial.read();

    // Perform the selected action
    switch (current_selection) {
      case '1':
        current_position -= 100;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '2':
        current_position -= 50;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '3':
        current_position -= 5;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '4':
        current_position += 100;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '5':
        current_position += 50;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '6':
        current_position += 5;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '7':
        smartieArmServo.detach();
        Serial.println(F("Calibration aborted"));
        Serial.println();
        break;
      case '8':
        // Save the calibrated position in the EEPROM
        smartieArmServo.detach();
        EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_2, current_position);
        EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_2_CALIBRATION_STATE, CALIBRATED);
        Serial.println(F("Calibration successful"));
        Serial.println();
        break;
    }
  } while ((current_selection != '7') && (current_selection != '8'));

  // Print a divider
  printDivider();

  // Return to the Smartie Arm Servo calibration menu
  printSmartieArmServoCalibrationMenu();
}

// A function for calibrating the 3rd stop of the Smartie Arm Servo
void calibrateSmartieArmServoStop3() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Initialise the Smartie Arm Servo to the 1st stop
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1, current_position);
  smartieArmServo.attach(SMARTIE_ARM_SERVO_PIN);
  smartieArmServo.writeMicroseconds(current_position);

  // Print the introduction
  Serial.println(F("Smartie Arm Servo stop 3 calibration"));
  Serial.println();

  // Print the list of calibration options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. 100 µs anti-clockwise"));
  Serial.println(F("   2.  50 µs anti-clockwise"));
  Serial.println(F("   3.   5 µs anti-clockwise"));
  Serial.println(F("   4. 100 µs clockwise"));
  Serial.println(F("   5.  50 µs clockwise"));
  Serial.println(F("   6.   5 µs clockwise"));
  Serial.println(F("   7. Abort calibration"));
  Serial.println(F("   8. Confirm and save"));
  Serial.println();

  do {
    // Read the selected option
    current_selection = Serial.read();

    // Perform the selected action
    switch (current_selection) {
      case '1':
        current_position -= 100;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '2':
        current_position -= 50;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '3':
        current_position -= 5;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '4':
        current_position += 100;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '5':
        current_position += 50;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '6':
        current_position += 5;
        smartieArmServo.writeMicroseconds(current_position);
        break;
      case '7':
        smartieArmServo.detach();
        Serial.println(F("Calibration aborted"));
        Serial.println();
        break;
      case '8':
        // Save the calibrated position in the EEPROM
        smartieArmServo.detach();
        EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_3, current_position);
        EEPROM.put(EE_ADDR_SMARTIE_ARM_SERVO_STOP_3_CALIBRATION_STATE, CALIBRATED);
        Serial.println(F("Calibration successful"));
        Serial.println();
        break;
    }
  } while ((current_selection != '7') && (current_selection != '8'));

  // Print a divider
  printDivider();

  // Return to the Smartie Arm Servo calibration menu
  printSmartieArmServoCalibrationMenu();
}

// A function that checks whether the 1st stop of the Smartie Arm Servo has been calibrated before viewing the stop
void canViewSmartieArmServoStop1() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Read in the calibration state of the 1st Smartie Arm Servo stop
  CALIBRATION_STATE smartieArmServoStop1CalibrationState;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1_CALIBRATION_STATE, smartieArmServoStop1CalibrationState);

  if (smartieArmServoStop1CalibrationState == CALIBRATED) {
    viewSmartieArmServoStop1();
  } else if (smartieArmServoStop1CalibrationState == OUT_OF_DATE) {
    Serial.println(F("The calibration of the 1st stop of the Smartie Arm Servo stop is out of date"));
    Serial.println(F("Please calibrate the stop before viewing"));
    Serial.println();

    // Print the list of options
    Serial.println(F("Please select an option..."));
    Serial.println();
    Serial.println(F("   1. Return to the Smartie Arm Servo calibration menu"));
    Serial.println();

    // Read the selected navigational option
    do {
      current_selection = Serial.read();
    } while (current_selection != '1');

    // Return to the Smartie Arm Servo calibration menu
    printDivider();
    printSmartieArmServoCalibrationMenu();
  }
}

// A function that checks whether the 2nd stop of the Smartie Arm Servo has been calibrated before viewing the stop
void canViewSmartieArmServoStop2() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Read in the calibration state of the 2nd Smartie Arm Servo stop
  CALIBRATION_STATE smartieArmServoStop2CalibrationState;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_2_CALIBRATION_STATE, smartieArmServoStop2CalibrationState);

  if (smartieArmServoStop2CalibrationState == CALIBRATED) {
    viewSmartieArmServoStop2();
  } else if (smartieArmServoStop2CalibrationState == OUT_OF_DATE) {
    Serial.println(F("The calibration of the 2nd stop of the Smartie Arm Servo stop is out of date"));
    Serial.println(F("Please calibrate the stop before viewing"));
    Serial.println();

    // Print the list of options
    Serial.println(F("Please select an option..."));
    Serial.println();
    Serial.println(F("   1. Return to the Smartie Arm Servo calibration menu"));
    Serial.println();

    // Read the selected navigational option
    do {
      current_selection = Serial.read();
    } while (current_selection != '1');

    // Return to the Smartie Arm Servo calibration menu
    printDivider();
    printSmartieArmServoCalibrationMenu();
  }
}

// A function that checks whether the 3rd stop of the Smartie Arm Servo has been calibrated before viewing the stop
void canViewSmartieArmServoStop3() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Read in the calibration state of the 3rd Smartie Arm Servo stop
  CALIBRATION_STATE smartieArmServoStop3CalibrationState;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_3_CALIBRATION_STATE, smartieArmServoStop3CalibrationState);

  if (smartieArmServoStop3CalibrationState == CALIBRATED) {
    viewSmartieArmServoStop3();
  } else if (smartieArmServoStop3CalibrationState == OUT_OF_DATE) {
    Serial.println(F("The calibration of the 3rd stop of the Smartie Arm Servo stop is out of date"));
    Serial.println(F("Please calibrate the stop before viewing"));
    Serial.println();

    // Print the list of options
    Serial.println(F("Please select an option..."));
    Serial.println();
    Serial.println(F("   1. Return to the Smartie Arm Servo calibration menu"));
    Serial.println();

    // Read the selected navigational option
    do {
      current_selection = Serial.read();
    } while (current_selection != '1');

    // Return to the Smartie Arm Servo calibration menu
    printDivider();
    printSmartieArmServoCalibrationMenu();
  }
}

// A function for viewing the calibrated 1st stop of the Smartie Arm Servo
void viewSmartieArmServoStop1() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Now viewing the calibrated 1st stop of the Smartie Arm Servo"));
  Serial.println();

  // View the calibrated 1st stop of the Smartie Arm Servo
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_1, current_position);
  smartieArmServo.attach(SMARTIE_ARM_SERVO_PIN);
  smartieArmServo.writeMicroseconds(current_position);

  // Print the list of options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. Return to the Smartie Arm Servo calibration menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while (current_selection != '1');

  // Detach the Smartie Arm Servo
  smartieArmServo.detach();

  // Return to the Smartie Arm Servo calibration menu
  printDivider();
  printSmartieArmServoCalibrationMenu();
}

// A function for viewing the calibrated 2nd stop of the Smartie Arm Servo
void viewSmartieArmServoStop2() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Now viewing the calibrated 2nd stop of the Smartie Arm Servo"));
  Serial.println();

  // View the calibrated 2nd stop of the Smartie Arm Servo
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_2, current_position);
  smartieArmServo.attach(SMARTIE_ARM_SERVO_PIN);
  smartieArmServo.writeMicroseconds(current_position);

  // Print the list of options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. Return to the Smartie Arm Servo calibration menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while (current_selection != '1');

  // Detach the Smartie Arm Servo
  smartieArmServo.detach();

  // Return to the Smartie Arm Servo calibration menu
  printDivider();
  printSmartieArmServoCalibrationMenu();
}

// A function for viewing the calibrated 3rd stop of the Smartie Arm Servo
void viewSmartieArmServoStop3() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Now viewing the calibrated 3rd stop of the Smartie Arm Servo"));
  Serial.println();

  // View the calibrated 3rd stop of the Smartie Arm Servo
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_ARM_SERVO_STOP_3, current_position);
  smartieArmServo.attach(SMARTIE_ARM_SERVO_PIN);
  smartieArmServo.writeMicroseconds(current_position);

  // Print the list of options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. Return to the Smartie Arm Servo calibration menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while (current_selection != '1');

  // Detach the Smartie Arm Servo
  smartieArmServo.detach();

  // Return to the Smartie Arm Servo calibration menu
  printDivider();
  printSmartieArmServoCalibrationMenu();
}

// A function for printing the Smartie Hopper Servo calibration menu
void printSmartieHopperServoCalibrationMenu() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Read in the calibration states of the two Smartie Hopper Servo stops
  CALIBRATION_STATE smartieHopperServoStop1CalibrationState;
  CALIBRATION_STATE smartieHopperServoStop2CalibrationState;
  EEPROM.get(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_1_CALIBRATION_STATE, smartieHopperServoStop1CalibrationState);
  EEPROM.get(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_2_CALIBRATION_STATE, smartieHopperServoStop2CalibrationState);

  // Append the calibration state of each stop to the menu options
  String smartieHopperServoStop1CalibrationStateMessage = "";
  String smartieHopperServoStop2CalibrationStateMessage = "";

  if (smartieHopperServoStop1CalibrationState == OUT_OF_DATE) {
    smartieHopperServoStop1CalibrationStateMessage = " (out of date)";
  }

  if (smartieHopperServoStop2CalibrationState == OUT_OF_DATE) {
    smartieHopperServoStop2CalibrationStateMessage = " (out of date)";
  }

  // Print the introduction
  Serial.println(F("Smartie hopper servo calibration menu"));
  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of Smartie Hopper Servo calibration options
  Serial.println("   1. Calibrate servo stop 1" + smartieHopperServoStop1CalibrationStateMessage);
  Serial.println("   2. Calibrate servo stop 2" + smartieHopperServoStop2CalibrationStateMessage);
  Serial.println("   3. View servo stop 1" + smartieHopperServoStop1CalibrationStateMessage);
  Serial.println("   4. View servo stop 2" + smartieHopperServoStop2CalibrationStateMessage);
  Serial.println(F("   5. Return to the servo calibration menu"));
  Serial.println(F("   6. Return to the main menu"));
  Serial.println();

  // Read the selected option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2') && (current_selection != '3') && (current_selection != '4') && (current_selection != '5') && (current_selection != '6'));

  // Print a divider
  printDivider();

  // Call the selected option
  switch (current_selection) {
    case '1':
      calibrateSmartieHopperServoStop1();
      break;
    case '2':
      calibrateSmartieHopperServoStop2();
      break;
    case '3':
      viewSmartieHopperServoStop1();
      break;
    case '4':
      viewSmartieHopperServoStop2();
      break;
    case '5':
      printServoCalibrationMenu();
      break;
    case '6':
      break;
  }
}

// A function for calibrating the 1st stop of the Smartie Hopper Servo
void calibrateSmartieHopperServoStop1() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // The Savöx SH 0255 MG micro servo has an operating range of 1000 µs to 2000 µs (90°)
  // and a maximum range of 800 µs to 2200 µs (145°)
  uint16_t current_position = 2000; // [µs]

  // Initialise the Smartie Hopper Servo to 2000 µs
  smartieHopperServo.attach(SMARTIE_HOPPER_SERVO_PIN);
  smartieHopperServo.writeMicroseconds(current_position);

  // Print the introduction
  Serial.println(F("Smartie Hopper Servo stop 1 calibration"));
  Serial.println();

  // Print the list of calibration options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. 10 µs anti-clockwise"));
  Serial.println(F("   2.  5 µs anti-clockwise"));
  Serial.println(F("   3. 10 µs clockwise"));
  Serial.println(F("   4.  5 µs clockwise"));
  Serial.println(F("   5. Abort calibration"));
  Serial.println(F("   6. Confirm and save"));
  Serial.println();

  do {
    // Read the selected option
    current_selection = Serial.read();

    // Perform the selected action
    switch (current_selection) {
      case '1':
        current_position -= 10;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '2':
        current_position -= 5;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '3':
        current_position += 10;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '4':
        current_position += 5;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '5':
        smartieHopperServo.detach();
        Serial.println(F("Calibration aborted"));
        Serial.println();
        break;
      case '6':
        // Save the calibrated position in the EEPROM
        smartieHopperServo.detach();
        EEPROM.put(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_1, current_position);
        EEPROM.put(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_1_CALIBRATION_STATE, CALIBRATED);
        Serial.println(F("Calibration successful"));
        Serial.println();
        break;
    }
  } while ((current_selection != '5') && (current_selection != '6'));

  // Print a divider
  printDivider();

  // Return to the Smartie Hopper Servo calibration menu
  printSmartieHopperServoCalibrationMenu();
}

// A function for calibrating the 2nd stop of the Smartie Hopper Servo
void calibrateSmartieHopperServoStop2() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Initialise the Smartie Hopper Servo to the 1st stop
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_1, current_position);
  smartieHopperServo.attach(SMARTIE_HOPPER_SERVO_PIN);
  smartieHopperServo.writeMicroseconds(current_position);

  // Print the introduction
  Serial.println(F("Smartie Hopper Servo stop 2 calibration"));
  Serial.println();

  // Print the list of calibration options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. 100 µs anti-clockwise"));
  Serial.println(F("   2.  50 µs anti-clockwise"));
  Serial.println(F("   3.   5 µs anti-clockwise"));
  Serial.println(F("   4. 100 µs clockwise"));
  Serial.println(F("   5.  50 µs clockwise"));
  Serial.println(F("   6.   5 µs clockwise"));
  Serial.println(F("   7. Abort calibration"));
  Serial.println(F("   8. Confirm and save"));
  Serial.println();

  do {
    // Read the selected option
    current_selection = Serial.read();

    // Perform the selected action
    switch (current_selection) {
      case '1':
        current_position -= 100;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '2':
        current_position -= 50;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '3':
        current_position -= 5;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '4':
        current_position += 100;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '5':
        current_position += 50;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '6':
        current_position += 5;
        smartieHopperServo.writeMicroseconds(current_position);
        break;
      case '7':
        smartieHopperServo.detach();
        Serial.println(F("Calibration aborted"));
        Serial.println();
        break;
      case '8':
        // Save the calibrated position in the EEPROM
        smartieHopperServo.detach();
        EEPROM.put(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_2, current_position);
        EEPROM.put(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_2_CALIBRATION_STATE, CALIBRATED);
        Serial.println(F("Calibration successful"));
        Serial.println();
        break;
    }
  } while ((current_selection != '7') && (current_selection != '8'));

  // Print a divider
  printDivider();

  // Return to the Smartie Hopper Servo calibration menu
  printSmartieHopperServoCalibrationMenu();
}

// A function for viewing the calibrated 1st stop of the Smartie Hopper Servo
void viewSmartieHopperServoStop1() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Now viewing the calibrated 1st stop of the Smartie Hopper Servo"));
  Serial.println();

  // View the calibrated 1st stop of the Smartie Hopper Servo
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_1, current_position);
  smartieHopperServo.attach(SMARTIE_HOPPER_SERVO_PIN);
  smartieHopperServo.writeMicroseconds(current_position);

  // Print the list of options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. Return to the Smartie Hopper Servo calibration menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while (current_selection != '1');

  // Detach the Smartie Hopper Servo
  smartieHopperServo.detach();

  // Return to the Smartie Hopper Servo calibration menu
  printDivider();
  printSmartieHopperServoCalibrationMenu();
}

// A function for viewing the calibrated 2nd stop of the Smartie Hopper Servo
void viewSmartieHopperServoStop2() {

  // Create a variable for keeping track of the selected option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("Now viewing the calibrated 2nd stop of the Smartie Hopper Servo"));
  Serial.println();

  // View the calibrated 2nd stop of the Smartie Hopper Servo
  uint16_t current_position;
  EEPROM.get(EE_ADDR_SMARTIE_HOPPER_SERVO_STOP_2, current_position);
  smartieHopperServo.attach(SMARTIE_HOPPER_SERVO_PIN);
  smartieHopperServo.writeMicroseconds(current_position);

  // Print the list of options
  Serial.println(F("Please select an option..."));
  Serial.println();
  Serial.println(F("   1. Return to the Smartie Hopper Servo calibration menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while (current_selection != '1');

  // Detach the Smartie Hopper Servo
  smartieHopperServo.detach();

  // Return to the Smartie Hopper Servo calibration menu
  printDivider();
  printSmartieHopperServoCalibrationMenu();
}

// A function for viewing the number of sorted Smarties stored in the EEPROM
void viewSortedSmarties() {

  // Create a variable for keeping track of the selected navigational option
  char current_selection = '0';

  // Create variables to store the number of sorted Smarties stored in the EEPROM
  uint16_t totalNumberOfSortedSmartiesRed = 0;
  uint16_t totalNumberOfSortedSmartiesOrange = 0;
  uint16_t totalNumberOfSortedSmartiesYellow = 0;
  uint16_t totalNumberOfSortedSmartiesGreen = 0;
  uint16_t totalNumberOfSortedSmartiesBlue = 0;
  uint16_t totalNumberOfSortedSmartiesMauve = 0;
  uint16_t totalNumberOfSortedSmartiesPink = 0;
  uint16_t totalNumberOfSortedSmartiesBrown = 0;
  uint16_t totalNumberOfSortedSmartiesUnknown = 0;

  // Print the introduction
  Serial.println(F("Now displaying the number of sorted Smarties stored in the EEPROM:"));
  Serial.println();

  // Print the number of sorted Smarties stored in the EEPROM
  Serial.print(F("   Red:     "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_RED, totalNumberOfSortedSmartiesRed));
  Serial.print(F("   Orange:  "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_ORANGE, totalNumberOfSortedSmartiesOrange));
  Serial.print(F("   Yellow:  "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_YELLOW, totalNumberOfSortedSmartiesYellow));
  Serial.print(F("   Green:   "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_GREEN, totalNumberOfSortedSmartiesGreen));
  Serial.print(F("   Blue:    "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_BLUE, totalNumberOfSortedSmartiesBlue));
  Serial.print(F("   Mauve:   "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_MAUVE, totalNumberOfSortedSmartiesMauve));
  Serial.print(F("   Pink:    "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_PINK, totalNumberOfSortedSmartiesPink));
  Serial.print(F("   Brown:   "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_BROWN, totalNumberOfSortedSmartiesBrown));
  Serial.print(F("   Unknown: "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_UNKNOWN, totalNumberOfSortedSmartiesUnknown));
  Serial.println();

  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of navigational options
  Serial.println(F("   1. Return to the sorting data menu"));
  Serial.println(F("   2. Return to the main menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Print a divider
  printDivider();

  // Call the selected navigational function
  switch (current_selection) {
    case '1':
      printSortingDataMenu();
      break;
    case '2':
      break;
  }
}

// A function for viewing the number of sorted M&Ms stored in the EEPROM
void viewSortedMMs() {

  // Create a variable for keeping track of the selected EEPROM option
  char current_selection = '0';

  // Create variables to store the number of sorted M&M's stored in the EEPROM
  uint16_t totalNumberOfSortedMMsRed = 0;
  uint16_t totalNumberOfSortedMMsOrange = 0;
  uint16_t totalNumberOfSortedMMsYellow = 0;
  uint16_t totalNumberOfSortedMMsGreen = 0;
  uint16_t totalNumberOfSortedMMsBlue = 0;
  uint16_t totalNumberOfSortedMMsBrown = 0;
  uint16_t totalNumberOfSortedMMsUnknown = 0;

  // Print the introduction
  Serial.println(F("Now displaying the number of sorted M&M's stored in the EEPROM:"));
  Serial.println();

  // Print the number of sorted M&M's stored in the EEPROM
  Serial.print(F("   Red:     "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_RED, totalNumberOfSortedMMsRed));
  Serial.print(F("   Orange:  "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_ORANGE, totalNumberOfSortedMMsOrange));
  Serial.print(F("   Yellow:  "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_YELLOW, totalNumberOfSortedMMsYellow));
  Serial.print(F("   Green:   "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_GREEN, totalNumberOfSortedMMsGreen));
  Serial.print(F("   Blue:    "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_BLUE, totalNumberOfSortedMMsBlue));
  Serial.print(F("   Brown:   "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_BROWN, totalNumberOfSortedMMsBrown));
  Serial.print(F("   Unknown: "));
  Serial.println(EEPROM.get(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_UNKNOWN, totalNumberOfSortedMMsUnknown));
  Serial.println();

  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of navigational options
  Serial.println(F("   1. Return to the sorting data menu"));
  Serial.println(F("   2. Return to the main menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Print a divider
  printDivider();

  // Call the selected navigational function
  switch (current_selection) {
    case '1':
      printSortingDataMenu();
      break;
    case '2':
      break;
  }
}

// A function asking for confirmation before resetting the number of sorted Smarties stored in the EEPROM
void confirmResetNumberOfSortedSmarties() {

  // Create a variable for keeping track of the selected confirmation option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("You are about to reset the number of sorted Smarties:"));
  Serial.println(F("Please confirm..."));
  Serial.println();

  // Print the list of confirmation options
  Serial.println(F("   1. Yes"));
  Serial.println(F("   2. No"));
  Serial.println();

  // Read the selected confirmation option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Take the selected action
  switch (current_selection) {
    case '1':
      // Reset the number of sorted Smarties
      resetNumberOfSortedSmarties();
      break;
    case '2':
      // Abort the reset process
      Serial.println(F("Reset aborted"));
      Serial.println();
      break;
  }

  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of navigational options
  Serial.println(F("   1. Return to the sorting data menu"));
  Serial.println(F("   2. Return to the main menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Print a divider
  printDivider();

  // Call the selected navigational function
  switch (current_selection) {
    case '1':
      printSortingDataMenu();
      break;
    case '2':
      break;
  }
}

// A function for resetting the number of sorted Smarties stored in the EEPROM
void resetNumberOfSortedSmarties() {

  // Reset the number of sorted Smarties stored in the EEPROM
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_RED, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_ORANGE, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_YELLOW, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_GREEN, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_BLUE, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_MAUVE, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_PINK, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_BROWN, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_SMARTIES_UNKNOWN, 0);

  // Print the completion message
  Serial.println(F("Reset complete"));
  Serial.println();
}

// A function asking for confirmation before resetting the number of sorted M&M's stored in the EEPROM
void confirmResetNumberOfSortedMMs() {

  // Create a variable for keeping track of the selected confirmation option
  char current_selection = '0';

  // Print the introduction
  Serial.println(F("You are about to reset the number of sorted M&M's:"));
  Serial.println(F("Please confirm..."));
  Serial.println();

  // Print the list of confirmation options
  Serial.println(F("   1. Yes"));
  Serial.println(F("   2. No"));
  Serial.println();

  // Read the selected confirmation option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Take the selected action
  switch (current_selection) {
    case '1':
      // Reset the number of sorted M&M's
      resetNumberOfSortedMMs();
      break;
    case '2':
      // Abort the reset process
      Serial.println(F("Reset aborted"));
      Serial.println();
      break;
  }

  Serial.println(F("Please select an option..."));
  Serial.println();

  // Print the list of navigational options
  Serial.println(F("   1. Return to the sorting data menu"));
  Serial.println(F("   2. Return to the main menu"));
  Serial.println();

  // Read the selected navigational option
  do {
    current_selection = Serial.read();
  } while ((current_selection != '1') && (current_selection != '2'));

  // Print a divider
  printDivider();

  // Call the selected navigational function
  switch (current_selection) {
    case '1':
      printSortingDataMenu();
      break;
    case '2':
      break;
  }
}

// A function for resetting the number of sorted M&M's stored in the EEPROM
void resetNumberOfSortedMMs() {

  // Reset the number of sorted M&M's stored in the EEPROM
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_RED, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_ORANGE, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_YELLOW, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_GREEN, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_BLUE, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_BROWN, 0);
  EEPROM.put(EE_ADDR_TOTAL_NUMBER_SORTED_MMS_UNKNOWN, 0);

  // Print the completion message
  Serial.println(F("Reset complete"));
  Serial.println();
}

// A function for printing a divider between the different menus
void printDivider() {

  for (int i = 0; i < 72; i++) {
    Serial.print(F("-"));
  }

  Serial.println();
  Serial.println();
}
