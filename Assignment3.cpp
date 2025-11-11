// Name: Avishkar Jijabhau Jadhav
// PRN: 123B1F032
// Date: 4/8/2025

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Structure to represent an item
struct Item {
    string name;
    double weight;
    double value;
    bool divisible;
    int priority;

    Item(string n, double w, double v, bool d, int p)
        : name(n), weight(w), value(v), divisible(d), priority(p) {}

    double valuePerWeight() const {
        return value / weight;
    }
};

// Sort by priority first, then by value per weight
bool compare(const Item& a, const Item& b) {
    if (a.priority == b.priority)
        return a.valuePerWeight() > b.valuePerWeight();
    return a.priority < b.priority;
}

// Fractional knapsack function
double fractionalKnapsack(vector<Item>& items, double capacity, double& totalWeightCarried) {
    sort(items.begin(), items.end(), compare);

    cout << "\nSorted Items (by Priority, then Value/Weight):\n";
    cout << "Item | Weight | Value | Priority | Value/Weight | Type\n";
    cout << "-----------------------------------------------------------\n";

    for (const auto& item : items) {
        cout << item.name
             << " | " << item.weight
             << " | " << item.value
             << " | " << item.priority
             << " | " << item.valuePerWeight()
             << " | " << (item.divisible ? "Divisible" : "Indivisible")
             << "\n";
    }

    double totalValue = 0.0;
    totalWeightCarried = 0.0;

    cout << "\nItems selected for transport:\n";

    for (const auto& item : items) {
        if (capacity <= 0) break;

        if (item.divisible) {
            double takenWeight = min(item.weight, capacity);
            double takenValue = item.valuePerWeight() * takenWeight;

            totalValue += takenValue;
            capacity -= takenWeight;
            totalWeightCarried += takenWeight;

            cout << " - " << item.name
                 << ": " << takenWeight << " kg, Utility = " << takenValue
                 << ", Priority = " << item.priority
                 << ", Type = Divisible\n";
        } else {
            if (item.weight <= capacity) {
                totalValue += item.value;
                capacity -= item.weight;
                totalWeightCarried += item.weight;

                cout << " - " << item.name
                     << ": " << item.weight << " kg, Utility = " << item.value
                     << ", Priority = " << item.priority
                     << ", Type = Indivisible\n";
            }
        }
    }

    return totalValue;
}

// Main function
int main() {
    int n;
    cout << "Enter number of items: ";
    cin >> n;

    vector<Item> items;
    for (int i = 0; i < n; i++) {
        string name;
        double weight, value;
        int divisibleInt, priority;

        cout << "\nEnter details for item " << i + 1 << ":\n";
        cout << "Name: ";
        cin.ignore(); // clear leftover newline
        getline(cin, name);
        cout << "Weight (kg): ";
        cin >> weight;
        cout << "Value (utility): ";
        cin >> value;
        cout << "Divisible (1 = Yes, 0 = No): ";
        cin >> divisibleInt;
        cout << "Priority (1 = Highest): ";
        cin >> priority;

        items.emplace_back(name, weight, value, divisibleInt == 1, priority);
    }

    double capacity;
    cout << "\nEnter maximum weight capacity of the boat (in kg): ";
    cin >> capacity;

    double totalWeightCarried;
    double maxValue = fractionalKnapsack(items, capacity, totalWeightCarried);

    cout << "\n===== Final Report =====\n";
    cout << "Total weight carried: " << totalWeightCarried << " kg\n";
    cout << "Total utility value carried: " << maxValue << " units\n";

    return 0;
}
