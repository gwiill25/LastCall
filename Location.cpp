#include "Location.h"
using namespace std;

Location::Location(const string& name, const string& description)
    : name(name), description(description) {
    for (int i = 0; i < 6; i++) completed[i] = false;
}
Location::~Location() {}
string Location::getName() const { return name; }
void Location::showDescription() const {
    cout << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n" << name
         << "\n~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~\n" << description << "\n";
}
void Location::markCompleted(int index) {
    if (index < 0 || index >= 6) throw string("Неверный номер события локации.");
    completed[index] = true;
}
bool Location::isCompleted(int index) const {
    if (index < 0 || index >= 6) throw string("Неверный номер события локации.");
    return completed[index];
}
