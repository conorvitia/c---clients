#ifndef CLIENTS_H
#define CLIENTS_H
#include <fstream>
#include <iostream>
using namespace std; 
struct Clients {
    int numcompte;
    char nom[15];
    char prénom[10];
    float solde;
};
// déclaration des fonctions
int lireChoix();
void ficImpress(fstream &);
void majClient(fstream &);
void nouveauClient(fstream &);
void suppClient(fstream &);
void sortirInfo(ostream &, const Clients &);
int obtenirCompte(const char *);

#endif