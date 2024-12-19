/**
Name: RAHUL KRISHNA VIHAR ANILKUMAR
STUDENT ID: 1191628
Purpose: Write a console program that will simulate a patient emergency
         room triage system with a priority patient queue
*/

/**
 * @file main.cpp
 * @brief Main entry point for the Medical Center Triage System
 * @author Rahul Krishna Vihar Anilkumar
 * @date 2024-03-10
 *
 * This program implements a medical center triage system that manages
 * patients and their ailments with priority-based queuing.
 */

#include "Patient.h"
#include "PriorityQueue.h"
#include "LinkedList.h"
#include "triage.hpp"

 /** @brief Queue for current patients awaiting treatment */
PriorityQueue<Patient> queue;

/** @brief Historical queue of processed patients */
PriorityQueue<Patient> history_queue;

/**
 * @brief Main program entry point
 * @param argc Argument count (unused)
 * @param argv Argument vector (unused)
 * @return int Program exit status
 *
 * Program Flow:
 * 1. Display welcome banner
 * 2. Enter main menu loop:
 *    - Display menu options
 *    - Process user selection
 *    - Execute chosen operation
 * 3. Continue until user selects exit
 *
 * Menu Options:
 * 1. Add Patient
 * 2. Process Next Patient
 * 3. Display Queue
 * 4. View History
 * 5. Load Queue
 * 6. Save Queue
 * 0. Exit
 *
 * Input Handling:
 * - Cleans input buffer after numeric input
 * - Validates queue status before operations
 * - Provides appropriate error messages
 */
int main(int argc, char* argv[])
{
    // Display welcome banner
    std::cout << "***************************************************" << std::endl;
    std::cout << "*Welcome to Fanshawe College Medical Center F2024 *" << std::endl;
    std::cout << "*<Rahul Krishna Vihar Anilkumar>                  *" << std::endl;
    std::cout << "***************************************************" << std::endl;

    int choice_{ -1 };
    do {
        // Display menu and get user choice
        display_Menu_();
        std::cout << "Selection ==> ";
        std::cin >> choice_;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        // Process user selection
        switch (choice_)
        {
        case 1:
            // Add new patient
            queue.enqueue(create_patient());
            break;

        case 2:
            // Process next patient
            if (queue.empty()) {
                std::cout << "Empty Queue No Patients to process" << std::endl;
            }
            else {
                // Process current patient
                process_next_patient(queue.peek(), false);
                history_queue.add_(queue.dequeue());

                // Preview next patient if available
                if (queue.empty()) {
                    std::cout << "Queue is Empty No more patients" << std::endl;
                    break;
                }
                process_next_patient(queue.peek(), true);
            }
            break;

        case 3:
            // Display current queue
            if (queue.empty()) {
                std::cout << "Empty Queue No Patients to display" << std::endl;
                break;
            }
            queue.display_queue_contents(false, false);
            break;

        case 4:
            // Display history
            if (history_queue.empty()) {
                std::cout << "History Queue is Empty : No patients has been deleted" << std::endl;
                break;
            }
            history_queue.display_queue_contents(true, true);
            break;

        case 5:
            // Load queue from file
            load_queue(queue);
            break;

        case 6:
            // Save queue to file
            save_queue(queue);
            break;

        case 0:
            // Exit program
            exit(0);

        default:
            break;
        }
    } while (choice_ != 0);
}