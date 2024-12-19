/**
 * @file PriorityQueue.h
 * @brief Template class implementation for a priority queue of patients
 * @date 2024-03-10
 */

#pragma once
#include <iostream>
#include "LinkedList.h"
#include <iomanip>
 /**
  * @class PriorityQueue
  * @brief A priority queue implementation using a linked list
  * @tparam T The type of elements stored in the queue (typically Patient)
  *
  * This class implements a priority queue where elements are ordered based on their
  * priority scores. Higher scores have higher priority and appear at the front of the queue.
  */
template <typename T>
class PriorityQueue
{
private:
    LinkedList<T> patients_;    /**< Underlying linked list storing the patients */

public:
    /**
     * @brief Get the current size of the queue
     * @return size_t Number of elements in the queue
     *
     * Traverses the linked list to count the number of elements.
     * Returns 0 if the queue is empty.
     */
    size_t size() const {
        if (empty()) return 0;
        size_t s{ 0 };
        auto current = patients_.cbegin();
        while (current != nullptr) {
            s++;
            current = current->next;
        }
        return s;
    }

    /**
     * @brief Check if the queue is empty
     * @return bool true if queue is empty, false otherwise
     */
    bool empty() const {
        return patients_.empty();
    }

    /**
     * @brief Add a new element to the queue and maintain priority order
     * @param p The element to add
     *
     * Adds the element to the end and then sorts the queue to maintain
     * priority order using Prtial-bubble sort XD(idk if there is really something called partial bubble sort).
     */
    void enqueue(const T& p) {
        patients_.push_back(p);
        if (patients_.begin() == nullptr || patients_.begin()->next == nullptr) {
            return;
        }
        auto current = patients_.end(); 
        while (current->previous != nullptr &&
            current->data.get_score() > current->previous->data.get_score()) {
            T temp = current->data;
            current->data = current->previous->data;
            current->previous->data = temp;
            current = current->previous;
        }
    }

    /**
     * @brief Add element to queue without sorting
     * @param p The element to add
     *
     * Adds the element to the end of the queue without maintaining
     * priority order. Used primarily for history queue.
     */
    void add_(const T& p) {
        patients_.push_back(p);
    }

    /**
     * @brief Remove and return the highest priority element
     * @return T The highest priority element (front of queue)
     *
     * Removes and returns the front element which has the highest
     * priority due to the maintained sorting order.
     */
    T dequeue() {
        return patients_.pop_front();
    }

    /**
     * @brief View the highest priority element without removing it
     * @return T The highest priority element
     *
     * Returns the front element without removing it from the queue.
     */
    T peek() {
        return patients_.begin()->data;
    }

    /**
     * @brief Helper function to display queue contents
     * @param reverse If true, displays from end to start, if false displays from start to end
     * @param isHistory If true, indicates this is history queue display for appropriate messaging
     *
     * Unified display function that handles both regular and history queue display
     * with configurable direction and appropriate messaging.
     */

    void display_queue_contents(bool reverse = false, bool isHistory = false) {
        int c{ -1 };
        // Start from either end or beginning based on direction needed
        auto x = reverse ? patients_.end() : patients_.begin();

        // Empty queue check with appropriate message
        if (patients_.empty()) {
            std::cout << (isHistory ?
                "    History Queue is Empty : No patients has been deleted" :
                "      Empty Queue No Patients to display") << std::endl;
            return;
        }

        // Display header based on queue type
        std::cout << "\n" << (isHistory ? "Processed Patients History:" : "Current Queue:") << "\n";
        std::cout << "___________________________________________________\n";

        // Traverse and display
        while (x != nullptr) {
            c++;
            std::cout << std::setw(3) << c << " : "
                << std::setw(20) << std::left << x->data.get_name()
                << " - Score: " << std::setw(3) << std::right << x->data.get_score()
                << " - Ailments: " << x->data.get_all_ailments() << std::endl;
            // Move to next node based on direction
            x = reverse ? x->previous : x->next;
        }
        std::cout << "___________________________________________________\n";
    }

};