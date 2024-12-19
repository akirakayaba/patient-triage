/**
 * @file Ailment.cpp
 * @brief Implementation file for the Ailment class
 * @date 2024-03-10
 */

#include "Ailment.h"

 /**
  * @brief Equality comparison operator implementation
  * @param other The Ailment object to compare with
  * @return bool true if ailments are identical, false otherwise
  *
  * Performs a member-wise comparison of two Ailment objects.
  * Returns true only if all attributes match exactly:
  * - Names must be identical (case-sensitive)
  * - Severity levels must be equal
  * - Time sensitivity values must be equal
  * - Contagiousness levels must be equal
  *
  * Example usage:
  * @code
  * Ailment a1("Flu", 5, 3, 8);
  * Ailment a2("Flu", 5, 3, 8);
  * bool areEqual = (a1 == a2); // Returns true
  * @endcode
  *
  * @note This is a constant member function and doesn't modify either object
  * @note String comparison is case-sensitive
  */
bool Ailment::operator==(const Ailment& other) const {
    return _name == other._name &&
        _severity == other._severity &&
        _time_sensitivity == other._time_sensitivity &&
        _contagiousness == other._contagiousness;
}