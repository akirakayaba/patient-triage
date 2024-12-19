/**
 * @file triage.hpp
 * @brief Header file containing medical center triage system function declarations
 * @date 2024-03-10
 *
 * This file contains the declarations for all main UI and processing functions
 * used in the medical center triage system. It handles patient management,
 * queue operations, and file I/O.
 */

#pragma once
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include "PriorityQueue.h"
#include "Patient.h"
#include "Ailment.h"

 /**
  * @brief Displays the main menu interface
  *
  * Prints a formatted menu showing all available options:
  * - Add Patient
  * - Process Next Patient
  * - Display Queue
  * - View History
  * - Load Queue
  * - Save Queue
  * - Exit
  */
void display_Menu_();

/**
 * @brief Creates a new patient with ailments through user interaction
 * @return Patient The newly created patient object
 *
 * Interactive function that:
 * 1. Prompts for patient name
 * 2. Repeatedly prompts for ailments until user is done:
 *    - Ailment name
 *    - Severity (0-10)
 *    - Time sensitivity (0-10)
 *    - Contagiousness (0-10)
 */
Patient create_patient();

/**
 * @brief Processes or previews the next patient in queue
 * @param p The patient to process/preview
 * @param nxt_ Flag indicating preview (true) or processing (false)
 *
 * When nxt_ is:
 * - false: Displays message about patient being moved to room
 * - true: Shows preview of next patient with priority score
 */
void process_next_patient(const Patient&, bool);

/**
 * @brief Loads patient queue from a CSV file
 * @param queue Reference to the priority queue to load into
 *
 * File Format:
 * PatientName,NumAilments,AilmentName,Severity,TimeSensitivity,Contagiousness,...
 *
 * Example:
 * Andy Wing,1,Heart Attack,7,6,1
 * Daniel Maclam,2,Flu,5,3,6,Small Pox,10,10,10
 *
 * @note The number after patient name indicates count of ailments
 */
void load_queue(PriorityQueue<Patient>&);

/**
 * @brief Saves current patient queue to a CSV file
 * @param queue Reference to the priority queue to save
 *
 * Saves in same format as load_queue():
 * PatientName,NumAilments,AilmentName,Severity,TimeSensitivity,Contagiousness,...
 *
 * @note Preserves original queue order
 * @note Creates new file or overwrites existing file
 */
void save_queue(const PriorityQueue<Patient>& queue);