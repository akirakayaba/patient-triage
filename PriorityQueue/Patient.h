/**
 * @file Patient.h
 * @brief Header file containing the Patient class definition
 * @date 2024-03-10
 */

#pragma once
#include "Ailment.h"
#include "LinkedList.h"
#include <string>
#include <iostream>

 /**
  * @class Patient
  * @brief Represents a patient in the medical center with their ailments
  *
  * This class manages a patient's information including their name and a list
  * of their ailments. It provides functionality to add ailments, calculate
  * priority scores, and compare patients.
  */
class Patient
{
private:
    std::string name_;                /**< Patient's full name */
    LinkedList<Ailment> ailments_;    /**< List containing all patient's ailments */

public:
    /**
     * @brief Default constructor
     *
     * Initializes a patient with name set to "Unknown" and an empty ailment list
     */
    Patient() : name_("Unknown") {}

    /**
     * @brief Parameterized constructor
     * @param name The patient's name
     *
     * Creates a patient with the specified name and an empty ailment list
     */
    Patient(const std::string& name) : name_(name) {}

    /**
     * @brief Get the patient's name
     * @return std::string The patient's name
     *
     * Returns the stored name of the patient as a constant string
     */
    std::string get_name() const { return name_; }

    /**
     * @brief Add a new ailment to the patient's record
     * @param ailment The ailment to be added
     *
     * Adds a new ailment to the end of the patient's ailment list
     */
    void add_ailment(const Ailment& ailment) { ailments_.push_back(ailment); }

    /**
     * @brief Get reference to the patient's ailment list
     * @return LinkedList<Ailment>& Reference to the list of ailments
     *
     * Provides access to the complete list of patient's ailments
     */
    LinkedList<Ailment>& get_ailments() { return ailments_; }

    /**
     * @brief Calculate patient's total priority score
     * @return int The total priority score
     *
     * Calculates and returns the sum of all ailment scores.
     * Higher scores indicate higher priority for treatment.
     * @see Ailment::calculate_score()
     */
    int get_score() const;

    /**
     * @brief Equality comparison operator
     * @param other The other patient to compare with
     * @return bool true if patients are identical, false otherwise
     *
     * Compares two patients based on their names and ailments.
     * Returns true only if both name and all ailments match.
     */
    bool operator==(const Patient& other) const;

    /**
     * @brief Get formatted string of all patient's ailments
     * @return std::string Comma-separated list of ailment names
     *
     * Returns a string containing all ailment names separated by commas.
     * Format: "ailment1, ailment2, ailment3"
     */
    std::string get_all_ailments();
};