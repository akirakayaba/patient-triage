/**
 * @file Ailment.h
 * @brief Header file for the Ailment class representing a medical condition
 * @date 2024-03-10
 */

#pragma once
#include <string>

 /**
  * @class Ailment
  * @brief Represents a medical condition with its severity metrics
  *
  * This class encapsulates a medical condition and its associated severity metrics.
  * Each ailment has a name and three severity indicators:
  * - Severity: Base severity of the condition
  * - Time Sensitivity: Urgency of treatment needed
  * - Contagiousness: Risk of spreading to others
  */
class Ailment
{
private:
    std::string _name{ "Unknown" };      /**< Name of the medical condition */
    int _severity{ 0 };                  /**< Base severity level (0-10) */
    int _time_sensitivity{ 0 };          /**< Urgency of treatment needed (0-10) */
    int _contagiousness{ 0 };           /**< Level of contagiousness (0-10) */

public:
    /**
     * @brief Default constructor
     *
     * Initializes an ailment with default values:
     * - name: "Unknown"
     * - severity: 0
     * - time_sensitivity: 0
     * - contagiousness: 0
     */
    Ailment() = default;

    /**
     * @brief Parameterized constructor
     * @param name Name of the ailment
     * @param severity Severity level (0-10)
     * @param time_sensitivity Urgency level (0-10)
     * @param contagiousness Contagiousness level (0-10)
     *
     * Creates an ailment with specified values for all attributes
     */
    Ailment(const std::string& name, int severity, int time_sensitivity, int contagiousness)
        : _name(name), _severity(severity), _time_sensitivity(time_sensitivity), _contagiousness(contagiousness) {}

    /**
     * @brief Equality comparison operator
     * @param other The ailment to compare with
     * @return bool true if ailments are identical, false otherwise
     *
     * Compares all attributes of two ailments for equality
     */
    bool operator==(const Ailment& other) const;

    /**
     * @brief Get the name of the ailment
     * @return std::string The ailment name
     */
    inline std::string get_name() const { return _name; }

    /**
     * @brief Get the severity level
     * @return int The base severity (0-10)
     */
    int get_severity() const { return _severity; }

    /**
     * @brief Get the time sensitivity level
     * @return int The urgency level (0-10)
     */
    int get_time_sensitivity() const { return _time_sensitivity; }

    /**
     * @brief Get the contagiousness level
     * @return int The contagion risk level (0-10)
     */
    int get_contagiousness() const { return _contagiousness; }

    /**
     * @brief Calculate priority score for this ailment
     * @return int The calculated priority score
     *
     * Calculates a priority score using the formula:
     * (severity × time_sensitivity) + contagiousness
     *
     * This score is used to determine treatment priority, where:
     * - Higher scores indicate higher priority
     * - Severity and time sensitivity have multiplicative impact
     * - Contagiousness adds to the base priority
     */
    int calculate_score() const { return (_severity * _time_sensitivity) + _contagiousness; }
};