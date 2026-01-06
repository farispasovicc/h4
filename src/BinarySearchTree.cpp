#include "../include/BinarySearchTree.h"
#include "../include/FileUtils.h"
#include <iostream>
// Konstruktor koji postavlja stablo kao prazno
BinarySearchTree::BinarySearchTree() : root(nullptr) {}

BinarySearchTree::~BinarySearchTree() { // Destruktor koji se poziva pri gašenju objekta
    destroy(root);  // Rekurzivno briše sve čvorove iz stabla
}
// Funkcija za ubacivanje u BST
Node* BinarySearchTree::insert(Node* node, const std::string& key, const Entry& entry) {
    if (!node) {   // Ako smo došli do praznog mjesta u stablu
        return new Node(key, entry);  // Kreira se novi čvor sa datim ključem i podacima
    }

    if (key == node->key) {  // Ako ključ već postoji u stablu
        node->values.push_back(entry);// Dodaje se novi zapis u postojeći čvor
    } else if (key < node->key) {  // Ako je ključ manji od trenutnog
        node->left = insert(node->left, key, entry);   // Rekurzivno se ide u lijevo podstablo
    } else {                                            // Ako je ključ veći od trenutnog
        node->right = insert(node->right, key, entry); // Rekurzivno se ide u desno podstablo
    }
    return node;                                        // Vraća se ažurirani čvor stabla
}

// Funkcija koja pretražuje BST po ključu
Node* BinarySearchTree::find(Node* node, const std::string& key, int& edges) const {
    if (!node) {                                    // Ako je čvor prazan, ključ ne postoji
        return nullptr;                             // Vraća se nullptr jer pretraga nije uspjela
    }

    if (key == node->key) {                         // Ako je pronađen traženi ključ
        return node;                                // Vraća se pointer na pronađeni čvor
    }

    edges++;                                        // Povećava se broj pređenih ivica tokom pretrage
    if (key < node->key) {                          // Ako je ključ manji od trenutnog
        return find(node->left, key, edges);        // Pretraga se nastavlja u lijevom podstablu
    }
    return find(node->right, key, edges);           // U suprotnom se ide u desno podstablo
}

void BinarySearchTree::destroy(Node* node) {         // Funkcija za sigurno brisanje cijelog stabla
    if (!node) return;                              // Ako je čvor prazan, prekida se rekurzija
    destroy(node->left);                            // Prvo se briše lijevo podstablo
    destroy(node->right);                           // Zatim se briše desno podstablo
    delete node;                                    // Na kraju se briše trenutni čvor
}


std::vector<Entry> BinarySearchTree::get(std::string searchable_name) {
    int edges = 0;
    Node* node = find(root, searchable_name, edges);

    if (node) {
        std::cout << "Edges on the path: " << edges << std::endl;
        return node->values;
    }

    std::cout << "Edges on the path: " << edges << std::endl;
    return {};
}

void BinarySearchTree::put(std::string searchable_name, Entry entry) {
    root = insert(root, searchable_name, entry);
}

void BinarySearchTree::inorder(Node* node, std::ofstream& out) const {
    if (!node) return;
    inorder(node->left, out);
    for (const auto& entry : node->values) {
        out << entry.name << ";" << entry.street << ";" << entry.city << ";"
            << entry.postcode << ";" << entry.country << ";" << entry.phone << "\n";
    }
    inorder(node->right, out);
}

void BinarySearchTree::inorder_sort(const std::string& file_path) {
    std::ofstream out(file_path);
    if (!out.is_open()) {
        std::cerr << "Failed to open file for writing: " << file_path << std::endl;
        return;
    }

    out << "name;street_address;city;postcode;country;phone_number" << std::endl;
    inorder(root, out);
}