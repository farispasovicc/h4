//
// Created by aldin on 28/05/2025.
//

#include "../include/Entry.h"
#include "../include/FileUtils.h"
#include "../include/BinarySearchTree.h"
#include <iostream>
#include <string>

#define NUM_ENTRIES 1000000                    // Maksimalan broj zapisa koji se učitava iz fajla

int main() {                                   // Glavna funkcija programa
    std::cout << "Enter path to CSV file (or press Enter to exit): "; // Traži putanju do CSV fajla
    std::string file_path;                     // Varijabla za čuvanje putanje fajla
    std::getline(std::cin, file_path);         // Učitava unos korisnika

    if (file_path.empty()) {                   // Provjerava da li je unos prazan
        std::cout << "No file provided. Exiting." << std::endl; // Ispisuje poruku o prekidu
        return 0;                              // Završava program ako nema fajla
    }

    BinarySearchTree tree = FileUtils::read_file(file_path, NUM_ENTRIES); // Učitava CSV i gradi BST

    while (true) {                             // Beskonačna petlja za interaktivnu pretragu
        std::cout << "Enter Surname, Name to search (-1 to exit): "; // Traži ime za pretragu
        std::string query;                     // Varijabla za upit korisnika
        std::getline(std::cin, query);         // Učitava ime koje se traži

        if (query == "-1") {                   // Provjerava da li korisnik želi izlaz
            std::cout << "Goodbye!" << std::endl; // Ispisuje poruku za kraj
            break;                             // Izlazi iz petlje
        }

        auto results = tree.get(query);        // Pretražuje BST i dobija rezultate
        if (results.empty()) {                 // Ako nema pronađenih zapisa
            std::cout << "No entries found for: " << query << std::endl; // Ispisuje poruku
            continue;                          // Nastavlja novu pretragu
        }

        std::cout << "Found " << results.size() << " entr" // Ispisuje broj pronađenih zapisa
                  << (results.size() == 1 ? "y" : "ies") << ":" << std::endl;
        for (const auto& e : results) {        // Prolazi kroz sve pronađene zapise
            std::cout << "Name: " << e.name << std::endl;      // Ispisuje ime
            std::cout << "Street: " << e.street << std::endl;  // Ispisuje ulicu
            std::cout << "City: " << e.city << std::endl;      // Ispisuje grad
            std::cout << "Postcode: " << e.postcode << std::endl; // Ispisuje poštanski broj
            std::cout << "Country: " << e.country << std::endl;   // Ispisuje državu
            std::cout << "Phone: " << e.phone << std::endl;       // Ispisuje broj telefona
            std::cout << "--------------------------" << std::endl; // Razdvaja zapise
        }
    }

    return 0;                                  // Završava program uspješno
}