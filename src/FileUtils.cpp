#include "../include/FileUtils.h"                   // Uključuje deklaraciju FileUtils klase
//FileUtils.cpp je zadužen za čitanje CSV fajla i
//direktno punjenje Binary Search Tree-a kako bi podaci odmah bili spremni za brzu pretragu.
BinarySearchTree FileUtils::read_file(const std::string& file_path, const int len) {
    BinarySearchTree tree;                          // Kreira prazno Binary Search Tree stablo
    std::ifstream file(file_path);                  // Otvara fajl za čitanje

    if (!file.is_open()) {                          // Provjerava da li je fajl uspješno otvoren
        std::cerr << "Could not open file: " << file_path << std::endl; // Ispisuje grešku ako fajl ne postoji
        return tree;                                // Vraća prazno stablo ako čitanje nije uspjelo
    }

    std::string line;                               // Promjenljiva za čitanje linija iz fajla
    std::getline(file, line);                       // Preskače prvu liniju (header CSV fajla)

    int count = 0;                                  // Brojač koliko je linija učitano
    while (count < len && std::getline(file, line)) { // Čita linije dok ne dođe do limita ili kraja fajla
        if (line.empty()) {                         // Ako je linija prazna
            continue;                               // Preskače prazne linije
        }

        std::stringstream ss(line);                 // Razdvaja liniju na dijelove pomoću stringstreama
        std::string name, street, city, postcode, country, phone; // Polja za podatke jednog unosa

        std::getline(ss, name, ';');                // Izdvaja ime iz CSV linije
        std::getline(ss, street, ';');              // Izdvaja ulicu
        std::getline(ss, city, ';');                // Izdvaja grad
        std::getline(ss, postcode, ';');            // Izdvaja poštanski broj
        std::getline(ss, country, ';');             // Izdvaja državu
        std::getline(ss, phone, ';');               // Izdvaja broj telefona

        Entry entry{name, street, city, postcode, country, phone}; // Kreira Entry objekat iz pročitanih podataka
        tree.put(name, entry);                      // Ubacuje zapis u BST koristeći ime kao ključ
        count++;                                    // Povećava brojač učitanih linija
    }

    return tree;                                    // Vraća popunjeno Binary Search Tree stablo
}
