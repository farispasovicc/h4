//
// Created by aldin on 26/05/2025.
//

#ifndef ENTRY_H
#define ENTRY_H
#include <string>
//Vlastite operatore poređenja pravim da bih mogao upoređivati Entry objekte po imenu,
//što omogućava da se zapisi pravilno organizuju i porede unutar Binary Search Tree-a.
struct Entry {
    std::string name;
    std::string street;
    std::string city;
    std::string postcode;
    std::string country;
    std::string phone;

    bool operator<(const Entry& other) const { return name < other.name; }
    bool operator>(const Entry& other) const { return name > other.name; }
    bool operator<=(const Entry& other) const { return name <= other.name; }
    bool operator>=(const Entry& other) const { return name >= other.name; }
    bool operator==(const Entry& other) const { return name == other.name; }
    bool operator!=(const Entry& other) const { return name != other.name; }
};

#endif //ENTRY_H