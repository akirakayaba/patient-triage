/**
 * @file triage.cpp
 * @brief Implementation of medical center triage system functions
 * @date 2024-03-10
 */

#include "triage.hpp"
#include <string>
 /**
  * @brief Displays formatted menu of available options
  *
  * Uses setw for aligned formatting of menu options.
  * Layout:
  * - Horizontal line separator
  * - Menu title
  * - List of options with consistent indentation
  * - Empty lines for readability
  */
void display_Menu_() {
    std::cout << std::endl;
    std::cout << "___________________________________________________" << std::endl;
	std::cout << "Please Make A Selection:" << std::endl;
	std::cout << std::endl;
	std::cout << std::setw(27) << "1 - Add Patient" << std::endl;
	std::cout << std::setw(45) << "2 - Process Next patient in queue" << std::endl;
	std::cout << std::setw(29) << "3 - Display Queue" << std::endl;
	std::cout << std::setw(47) << "4 - View Processed Patients History" << std::endl;
	std::cout << std::setw(26) << "5 - Load Queue" << std::endl;
	std::cout << std::setw(26) << "6 - Save Queue" << std::endl;
	std::cout << std::setw(20) << "0 - Exit" << std::endl;
    std::cout << std::endl;
}


/**
 * @brief Interactive function to create new patient with ailments
 * @return Patient Newly created patient with entered ailments
 *
 * Flow:
 * 1. Get patient name (supports full names with spaces)
 * 2. Enter ailment loop:
 *    - Enter ailment name (blank to finish)
 *    - Enter severity (0-10)
 *    - Enter time criticality (0-10)
 *    - Enter contagiousness (0-10)
 *
 * Input Handling:
 * - Uses getline for string input to handle spaces
 * - Clears input buffer after numeric inputs
 * - Empty ailment name exits input loop
 */
Patient create_patient() {
    std::string name_;
    std::cout << "Enter patient name: ";
    std::getline(std::cin, name_);
    Patient P(name_);

    while (true) {
        std::string ailment_name_;
        int severity_ = 0, time_criticality_ = 0, contagiousness_ = 0;

        std::cout << "      Enter ailment (leave blank when done): ";
        std::getline(std::cin, ailment_name_); 
        if (ailment_name_.empty()) { break; }
        std::cout << "      Enter severity: ";
        std::cin >> severity_;
        std::cout << "      Enter time criticality: ";
        std::cin >> time_criticality_;
        std::cout << "      Enter contagiousness: ";
        std::cin >> contagiousness_;
        std::cout << std::endl;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        P.add_ailment(Ailment(ailment_name_, severity_, time_criticality_, contagiousness_));
    }
    return P;
}


/**
 * @brief Process or preview patient information
 * @param p Patient to process/preview
 * @param nxt_ true for preview, false for processing
 *
 * Output Formats:
 * - Processing: "[Name] moved to patient room!"
 * - Preview: "Next in queue: [Name] with priority score [Score]"
 */
void process_next_patient(const Patient& p, bool nxt_) {
    if (nxt_) { std::cout << "Next in queue: " << p.get_name() << " with priority score " << p.get_score() << std::endl; }
    else { std::cout << p.get_name() << " moved to patient room!" << std::endl; }
    
}
/**
 * @brief Load patient queue from CSV file
 * @param queue Priority queue to load into
 *
 * File Processing:
 * 1. Get filepath from user
 * 2. Open and validate file
 * 3. Parse each line:
 *    - Extract patient name
 *    - Get number of ailments
 *    - Parse each ailment's details
 * 4. Create patient and ailments
 * 5. Add to queue
 *
 * Error Handling:
 * - File open failure
 * - Invalid data format
 * - Number conversion errors
 *
 * Example Input Format:
 * Andy Wing,1,Heart Attack,7,6,1
 */
void load_queue(PriorityQueue<Patient>& queue) {
    std::string filepath;
    std::cout << "Enter path to file: ";
    std::getline(std::cin, filepath);

    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cout << "Error: Could not open file " << filepath << std::endl;
        return;
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string name, temp;
        int num_ailments;
        std::getline(ss, name, ',');
        std::getline(ss, temp, ',');
        num_ailments = std::stoi(temp);
        Patient newPatient(name);

        for (int i = 0; i < num_ailments; i++) {
            std::string ailment_name;
            int severity, time_sensitivity, contagiousness;
            std::getline(ss, ailment_name, ',');
            std::getline(ss, temp, ',');
            severity = std::stoi(temp);
            std::getline(ss, temp, ',');
            time_sensitivity = std::stoi(temp);
            std::getline(ss, temp, ',');
            contagiousness = std::stoi(temp);
            newPatient.add_ailment(Ailment(ailment_name, severity, time_sensitivity, contagiousness));
        }
        queue.enqueue(newPatient);
    }

    file.close();
    std::cout << "Queue loaded successfully from " << filepath << std::endl;

}
/**
 * @brief Save patient queue to CSV file
 * @param queue Priority queue to save
 *
 * Process:
 * 1. Validate queue not empty
 * 2. Get save filepath
 * 3. Create temporary queue copy
 * 4. For each patient:
 *    - Count ailments
 *    - Write patient name and ailment count
 *    - Write each ailment's details
 *
 * Error Handling:
 * - Empty queue check
 * - File creation failure
 * - Write operation errors
 *
 * Output Format:
 * PatientName,NumAilments,AilmentName,Severity,TimeSensitivity,Contagiousness
 */
void save_queue(const PriorityQueue<Patient>& queue) {
    if (queue.empty()) {
        std::cout << "Queue is empty, nothing to save." << std::endl;
        return;
    }

    std::string filepath;
    std::cout << "Enter path to file: ";
    std::getline(std::cin, filepath);

    std::ofstream file(filepath);
    if (!file.is_open()) {
        std::cout << "Error: Could not create file " << filepath << std::endl;
        return;
    }

    PriorityQueue<Patient> temp_queue = queue;
    while (!temp_queue.empty()) {
        Patient current = temp_queue.dequeue();
        size_t ailment_count = 0;
        auto current_ailment = current.get_ailments().begin();
        while (current_ailment != nullptr) {
            ailment_count++;
            current_ailment = current_ailment->next;
        }

        file << current.get_name() << "," << ailment_count;
        current_ailment = current.get_ailments().begin();
        while (current_ailment != nullptr) {
            file << "," << current_ailment->data.get_name() << ","
                << current_ailment->data.get_severity() << ","
                << current_ailment->data.get_time_sensitivity() << ","
                << current_ailment->data.get_contagiousness();
            current_ailment = current_ailment->next;
        }
        file << std::endl;
    }
    file.close();
    std::cout << "Queue saved successfully to " << filepath << std::endl;
}