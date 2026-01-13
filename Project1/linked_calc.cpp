#include "linked_calc.hpp"
#include <cctype> // For isdigit()
#include <iostream>
#include <vector>
#include <string>

// Default constructor
template <typename T>
LinkedCalc<T>::LinkedCalc() : head(nullptr) {}

// Destructor to deallocate memory
// Ensures all dynamically allocated nodes are properly deleted to prevent memory leaks
template <typename T>
LinkedCalc<T>::~LinkedCalc() {
    Node<T>* current = head;
    while (current) {
        Node<T>* nextNode = current->next;
        delete current;
        current = nextNode;
    }
}

// Function to insert a new node at the end of the linked list
// Adds a new character (number or operator) to the linked list, maintaining input order
template <typename T>
void LinkedCalc<T>::insert(const T& value) {
    Node<T>* newNode = new Node<T>(value);
    if (!head) {
        head = newNode;
    } else {
        Node<T>* curr = head;
        while (curr->next) {
            curr = curr->next;
        }
        curr->next = newNode;
    }
}

// Helper function to determine if a character is a digit
template <typename T>
bool LinkedCalc<T>::isDigit(const T& c) {
    return std::isdigit(c);
}

// Function to validate arithmetic expression
// Ensures the sequence of numbers, operators, and decimal points follows arithmetic rules
template <typename T>
bool LinkedCalc<T>::validateExpression() {
    if (!head) return false; // Empty expression is invalid

    Node<T>* curr = head;
    bool lastWasDigit = false, lastWasOperator = false, lastWasDecimal = false;
    
    while (curr) {
        if (isdigit(curr->data)) {
            lastWasDigit = true;
            lastWasOperator = false;
            lastWasDecimal = false;
        } else if (curr->data == '.' && lastWasDigit && !lastWasDecimal) {
            lastWasDecimal = true; // Only one decimal allowed per number
        } else if (std::string("+-*/").find(curr->data) != std::string::npos) {
            if (!lastWasDigit) return false;  // Ensures an operator is preceded by a digit
            lastWasOperator = true;
            lastWasDigit = false;
            lastWasDecimal = false;
        } else {
            return false; // Invalid sequence found
        }
        curr = curr->next;
    }
    return lastWasDigit; // Expression must end with a digit
}

// Function to evaluate arithmetic expression
// This function follows a two-pass approach to handle multiplication/division first, then addition/subtraction
template <typename T>
float LinkedCalc<T>::evaluateExpression() {
    if (!validateExpression()) return 0.0f; // Ensure expression is valid before evaluation
    
    std::vector<std::string> tokens;
    Node<T>* curr = head;
    std::string num = "";
    
    // Step 1: Convert linked list into a list of tokens (numbers and operators)
    while (curr) {
        if (isdigit(curr->data) || curr->data == '.') {
            num += curr->data; // Build numeric string
        } else {
            if (!num.empty()) {
                tokens.push_back(num);
                num = "";
            }
            tokens.push_back(std::string(1, curr->data)); // Store operator separately
        }
        curr = curr->next;
    }
    if (!num.empty()) tokens.push_back(num);
    
    // Step 2: Handle multiplication and division first
    std::vector<std::string> temp;
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i] == "*") {
            float left = std::stof(temp.back()); temp.pop_back();
            float right = std::stof(tokens[++i]);
            temp.push_back(std::to_string(left * right));
        } else if (tokens[i] == "/") {
            float left = std::stof(temp.back()); temp.pop_back();
            float right = std::stof(tokens[++i]);
            temp.push_back(std::to_string(left / right));
        } else {
            temp.push_back(tokens[i]);
        }
    }
    
    // Step 3: Handle addition and subtraction
    float result = std::stof(temp[0]);
    for (size_t i = 1; i < temp.size(); i += 2) {
        if (temp[i] == "+") {
            result += std::stof(temp[i + 1]);
        } else if (temp[i] == "-") {
            result -= std::stof(temp[i + 1]);
        }
    }
    return result;
}