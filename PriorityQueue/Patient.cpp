/**
 * @file Patient.cpp
 * @brief Implementation file for the Patient class methods
 * @date 2024-03-10
 */

#include "Patient.h"

 /**
  * @brief Calculate total priority score for the patient
  * @return int The cumulative score from all ailments
  *
  * Traverses through the linked list of ailments and sums up their
  * individual scores to determine the patient's overall priority.
  *
  * Algorithm:
  * 1. Initialize total score to 0
  * 2. Iterate through all ailments
  * 3. Add each ailment's calculated score to total
  * 4. Return final sum
  *
  * @note Score calculation for each ailment uses Ailment::calculate_score()
  * @see Ailment::calculate_score()
  */
int Patient::get_score() const {
    int total_score{ 0 };
    auto current = ailments_.cbegin();
    while (current != nullptr) {
        const Ailment& ailment = current->data;
        total_score += ailment.calculate_score();
        current = current->next;
    }
    return total_score;
}

/**
 * @brief Compare two patients for equality
 * @param other The patient to compare with
 * @return bool true if patients are identical, false otherwise
 *
 * Performs a deep comparison between two patients:
 * 1. Compares names for exact match
 * 2. If names match, compares all ailments
 * 3. Returns true only if names and all ailments match
 *
 * Comparison Process:
 * 1. Check if names are identical
 * 2. If names match, compare each ailment in order
 * 3. Verify both ailment lists are same length
 *
 * @note Returns false if:
 *       - Names don't match
 *       - Any ailment doesn't match
 *       - Ailment lists have different lengths
 */
bool Patient::operator==(const Patient& other) const {
    if (name_ != other.name_) {
        return false;
    }
    auto current = ailments_.cbegin();
    auto other_p = other.ailments_.cbegin();
    while (current != nullptr && other_p != nullptr) {
        if (!(current->data == other_p->data)) {
            return false;
        }
        current = current->next;
        other_p = other_p->next;
    }
    return (current == nullptr && other_p == nullptr);
}

/**
 * @brief Get a formatted string of all patient's ailments
 * @return std::string Comma-separated list of ailment names
 *
 * Creates a string containing all ailment names separated by commas,
 * with a space after the last ailment.
 *
 * Format:
 * - Multiple ailments: "ailment1, ailment2, ailment3 "
 * - Single ailment: "ailment "
 * - No ailments: empty string
 *
 * Implementation:
 * 1. Iterate through ailment list
 * 2. Add each ailment name to string
 * 3. Add comma and space between ailments
 * 4. Add single space after last ailment
 *
 * @note The returned string ends with a space character
 */
std::string Patient::get_all_ailments() {
    std::string all_ailment;
    auto current = ailments_.begin();
    while (current != nullptr) {
        all_ailment += current->data.get_name();
        current->next != nullptr ? all_ailment += ", " : all_ailment += " ";
        current = current->next;
    }
    return all_ailment;
}