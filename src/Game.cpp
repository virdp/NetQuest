#include "App.h"
#include <iostream>
#include <string>
#include <iomanip>

void App::show_menu() const {
    std::cout << "\n==== Expense Tracker ====" << std::endl;
    std::cout << "1. Add new expense" << std::endl;
    std::cout << "2. View all expenses" << std::endl;
    std::cout << "3. View summary by category" << std::endl;
    std::cout << "4. Delete an expense" << std::endl;
    std::cout << "5. Save & Exit" << std::endl;
    std::cout << "Select an option: ";
}

void App::handle_selection(const char selection) {
    switch (selection){
        case '1':
            
            break;
        case '2':
            view_expenses();
            break;
        
        case '3':
            view_summary();
            break;
        
        case '4':
            delete_expense();
            break;

        case '5':
            std::cout << "Goodbye..." << std::endl;
            break;
        
        default:
            std::cout << "Please select a valid number" << std::endl;
            std::cout << std::endl;
            break;
    }
}



void App::run() {
    std::cout << std::fixed << std::setprecision(2);
    char selection{};
    do {
        show_menu();
        std::string input;
        std::getline(std::cin >> std::ws, input);
        selection = input.empty() ? '\0' : input[0];
        std::cout << std::endl;
        handle_selection(selection);
    } while (selection != '5');

}
