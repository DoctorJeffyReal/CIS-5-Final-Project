// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name: Jesus

#include <cctype>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

const int MAX_ITEMS = 20;

struct ShoppingItem {
  std::string name;
  int quantity;
  double price;
};

bool parseInteger(const std::string& text, int& value) {
  std::istringstream input(text);
  std::string extra;
  return (input >> value) && !(input >> extra);
}

bool parseDouble(const std::string& text, double& value) {
  std::istringstream input(text);
  std::string extra;
  return (input >> value) && !(input >> extra);
}

int askMenuChoice() {
  std::string line;
  while (true) {
    std::cout << "Choose an option: ";
    if (!std::getline(std::cin, line)) return 5;

    if (line.size() == 1 && std::isdigit(static_cast<unsigned char>(line[0]))) {
      int choice = line[0] - '0';
      if (choice >= 1 && choice <= 5) return choice;
    }
    std::cout << "Please enter a number from 1 to 5.\n";
  }
}

void printItem(std::ostream& output, const ShoppingItem& item, int number) {
  output << std::left << std::setw(5) << number
         << std::left << std::setw(20) << item.name
         << std::right << std::setw(10) << item.quantity
         << std::right << std::setw(12) << std::fixed
         << std::setprecision(2) << item.price
         << std::right << std::setw(14) << std::fixed
         << std::setprecision(2) << item.quantity * item.price
         << "\n";
}

void showList(const ShoppingItem list[], int count) {
  if (count == 0) {
    std::cout << "The shopping list is empty.\n";
    return;
  }

  std::cout << "\n" << std::left << std::setw(5) << "No."
            << std::left << std::setw(20) << "Item"
            << std::right << std::setw(10) << "Quantity"
            << std::right << std::setw(12) << "Unit Price"
            << std::right << std::setw(14) << "Total\n";
  std::cout << std::setfill('-') << std::setw(61) << "" << std::setfill(' ')
            << "\n";

  for (int i = 0; i < count; i++) {
    printItem(std::cout, list[i], i + 1);
  }
}

double getTotal(const ShoppingItem list[], int count) {
  double total = 0.0;
  for (int i = 0; i < count; i++) {
    total += list[i].quantity * list[i].price;
  }
  return total;
}

void addItem(ShoppingItem list[], int* itemCount) {
  if (*itemCount >= MAX_ITEMS) {
    std::cout << "The shopping list is full.\n";
    return;
  }

  ShoppingItem item;
  std::cout << "Item name: ";
  if (!std::getline(std::cin, item.name)) return;
  if (item.name.empty()) {
    std::cout << "Item name cannot be empty.\n";
    return;
  }

  std::string line;
  int quantity = 0;
  while (true) {
    std::cout << "Quantity: ";
    if (!std::getline(std::cin, line)) return;
    if (parseInteger(line, quantity) && quantity > 0) break;
    std::cout << "Please enter a positive whole number.\n";
  }

  double price = 0.0;
  while (true) {
    std::cout << "Price per item: ";
    if (!std::getline(std::cin, line)) return;
    if (parseDouble(line, price) && price >= 0.0) break;
    std::cout << "Please enter a valid non-negative price.\n";
  }

  item.quantity = quantity;
  item.price = price;
  list[*itemCount] = item;
  *itemCount = *itemCount + 1;
  std::cout << item.name << " was added.\n";
}

void removeItem(ShoppingItem list[], int& itemCount) {
  if (itemCount == 0) {
    std::cout << "The shopping list is empty.\n";
    return;
  }

  showList(list, itemCount);
  std::string line;
  int number = 0;
  std::cout << "Enter the item number to remove: ";
  if (!std::getline(std::cin, line)) return;
  if (!parseInteger(line, number) || number < 1 || number > itemCount) {
    std::cout << "Invalid item number.\n";
    return;
  }

  std::cout << list[number - 1].name << " was removed.\n";
  for (int i = number - 1; i < itemCount - 1; i++) {
    list[i] = list[i + 1];
  }
  itemCount = itemCount - 1;
}

void saveList(const ShoppingItem list[], int count) {
  std::ofstream out("shopping-list.txt");
  if (!out.is_open()) {
    std::cout << "Could not open shopping-list.txt.\n";
    return;
  }

  out << std::left << std::setw(20) << "Item"
      << std::right << std::setw(10) << "Quantity"
      << std::right << std::setw(12) << "Unit Price"
      << std::right << std::setw(14) << "Total\n";
  for (int i = 0; i < count; i++) {
    printItem(out, list[i], i + 1);
  }
  out << "\nGrand Total: $" << std::fixed << std::setprecision(2)
      << getTotal(list, count) << "\n";
  out.close();

  if (!out) {
    std::cout << "Could not finish writing shopping-list.txt.\n";
    return;
  }
  std::cout << "Shopping list saved to shopping-list.txt\n";
}

int main() {
  ShoppingItem shoppingList[MAX_ITEMS];
  int itemCount = 0;
  int* countPointer = &itemCount;

  std::cout << "Menu-Based Shopping List\n";
  while (true) {
    std::cout << "\n1. Add item\n";
    std::cout << "2. View list\n";
    std::cout << "3. Remove item\n";
    std::cout << "4. Save list\n";
    std::cout << "5. Exit\n";

    int choice = askMenuChoice();
    if (choice == 1) {
      addItem(shoppingList, countPointer);
    } else if (choice == 2) {
      showList(shoppingList, itemCount);
      if (itemCount > 0) {
        std::cout << "\nGrand Total: $" << std::fixed << std::setprecision(2)
                  << getTotal(shoppingList, itemCount) << "\n";
      }
    } else if (choice == 3) {
      removeItem(shoppingList, itemCount);
    } else if (choice == 4) {
      saveList(shoppingList, itemCount);
    } else {
      std::cout << "Goodbye!\n";
      break;
    }
  }

  return 0;
}
