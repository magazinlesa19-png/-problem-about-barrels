#ifndef BARRELS_HPP
#define BARRELS_HPP

#include <string>

const int NUM_BARRELS = 240;
const int NUM_SLAVES = 5;

// Объявления функций
void barrelToTernary(int barrelNum, int* digits);
int getSlaveAction(int barrelNum, int slaveNum);
int decodePoisonedBarrel(bool* diedDay1, bool* diedDay2);
void printSlavePlan(int barrelNum);
void getExperimentResults(bool* diedDay1, bool* diedDay2);
void printExperimentResults(bool* diedDay1, bool* diedDay2);
void printMenu();
bool isValidNumber(const std::string& str);
int getValidBarrelNumber();
char getYesNoResponse(const std::string& prompt);

#endif