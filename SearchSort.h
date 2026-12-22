
#ifndef SEARCHSORT_H
#define SEARCHSORT_H

#include "Patient.h"
#include <vector>

using namespace std;

Patient* linearSearchByID(vector<Patient>& patients, int id);

int binarySearchByID(vector<Patient>& patients, int id);

void mergeSortByPriority(vector<Patient>& patients, int left, int right);

void displaySortedPatients(vector<Patient> patients);

#endif
