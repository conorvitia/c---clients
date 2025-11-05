#include<iostream>
#include<fstream>
#include<iomanip>
#include <set>
#include "clients.h"
using namespace std ;

int lireChoix () ;
void ficImpress (fstream &) ;
void majClient (fstream &) ;
void nouveauClient (fstream &) ;
void suppClient (fstream &) ;
void sortirInfo (ostream &, const Clients &) ; 
int obtenirCompte (const char *) ;
enum choix {CreerFicImpression, MisAjour, Nouveau, Supprimer, Fin} ; 
int main ()
{

     fstream FicClients ("Client2.dat", ios::in | ios::out) ; 
if(!FicClients)
     {
          cerr<<"fichier n’a pas pu être ouvert." <<endl ;
          exit (1) ;
     }
int choix ; 
while((choix=lireChoix ()) !=Fin)
     {
switch (choix)
          {
               case CreerFicImpression :
                    ficImpress (FicClients) ; 
break ;
               case MisAjour :
                    majClient (FicClients) ; 
break ;
               case Nouveau :
                    nouveauClient(FicClients) ; 
break ;
               case Supprimer :
                    suppClient (FicClients) ;
                    break ;
               default :
                    cerr<< "choix incorrect\n "; 
break ;
          }
    }
       return 0 ; 
}

 //lire le choix de l’utilisateur. int lireCchoix ()
int lireChoix ()
 {
     cout<<"\n entrez votre choix :"<<endl 
 <<"1 - Enregistrer un fichier texte mit en forme des comptes" 
 <<"2 – Mettre à jour les informations d’un client"
 <<"3 – Ajouter un nouveau client "
 <<"4 – Supprimer un Client"
 <<"5 – Terminer le programme \n "
 << "Votre choix est : "; 
int choixMenu ; 
cin>>choixMenu ;
     return choixMenu ;
 } 
//créer un fichier tente en vue de l’impression.

 void ficImpress (fstream &ficEnlecture)

 {
     ofstream fimp ("Ficimp.txt", ios :: out);
     if ( !fimp)
{
cerr<<"le fichier n’a pas pu etre ouvert"<<endl;
exit (1) ;
}
     fimp<<setiosflags (ios :: left) <<setw (10) << "Compte"
     << setw (16) << "Nom"<<setw (11) << "Prénom"
     <<resetiosflags (ios :: left) <<setw(10) << "solde"<<endl ;
     ficEnlecture.seekg(0) ;
     Clients client ;
     ficEnlecture.read (reinterpret_cast<char *> (&client),
sizeof(client)) ;
 }
//Mettre le solde d’un compte à jour.
void majClient (fstream &ficMaj)
{
     int compte=obtenirCompte ("entrez le compte à mettre à jour ") ;
     ficMaj.seekg ((compte-1)*sizeof (Clients)) ;
     Clients client ;
     ficMaj.read (reinterpret_cast<char*>(&client),sizeof(Clients)) ; 
if (client.numcompte !=0)
     {
          sortirInfo (cout, client) ; 
cout<< "\n entrez le depot (nombre+) ou le payement (nombre-)";
  float transaction ; // dépôt ou payement 
  cin>>transaction ; 
 client.solde += transaction ; 
 sortirInfo (cout, client) ;
          ficMaj.seekp ((compte-1)*sizeof (client)) ; 
          ficMaj.write (reinterpret_cast<const char*> (&client),
sizeof (client)) ;
     }
     else
          cout<<"le compte N°"<<compte<<"n’a aucune info"<<endl ;
 }
 // créer un nouvel enregistrement
void nouveauClient (fstream &ficAjout)
{
     int compte=obtenirCompte ("entrez le numero du nouveau compte") ;
     ficAjout.seekg ((compte-1)*sizeof (Clients)) ; 
     Clients client ;           
     ficAjout.read (reinterpret_cast<char*> (&client),
     sizeof (client)); 
if (client.numcompte==0)
     {
cout<<"entrez le nom :\n";
cin>>client.nom;
cout<<"entrez le prénom:\n";
cin>>client.prénom;
cout<<"entrez le solde:\n";
cin>>client.solde;
client.numcompte=compte ;

ficAjout.seekp ((compte-1)*sizeof (client)) ;  
ficAjout.write(reinterpret_cast < const char *> (&client), sizeof (Clients)) ;
     }
     else
          cerr<<"le compte N°"<<compte<<"contient déjà des infos."<<endl ;
 }
// supprimer un enregistrement existant
 void suppClient (fstream &FicSupp)
 {
     int compte=obtenirCompte ("entrez le compte à supprimer.");
     FicSupp.seekg ((compte-1)*sizeof (Clients)) ;
     Clients client ;
FicSupp.read (reinterpret_cast<char *> (&client), sizeof (Clients)) ;
if (client.numcompte !=0)
     {
          Clients clientVide= {0," ", " ", 0.0} ;
          FicSupp.seekp ((compte-1)*sizeof (Clients));
          FicSupp.write (reinterpret_cast <const char *> (&clientVide),
          sizeof(Clients));
cout<<"le compte N°"<<compte<<"a été supprimé"<<endl ;
     }else{
     cout<<"le compte N°"<<compte<<"est vide"<<endl ; 
}
 }
// Sortir une ligne d’enregistrement d’un client
void sortirInfo (ostream &sortie, const Clients &c)
{

     sortie<<setiosflags<<ios :: left<<setw (10) <<c.numcompte
     <<setw (16) <<c.nom<<setw (11) <<c.prénom
     <<setw (10) <<setprecision (2) <<resetiosflags (ios :: left)
     <<setiosflags (ios :: fixed | ios :: showpoint)
    <<c.solde<<"\n" ;
 }
// saisir un numéro au clavier  
int obtenirCompte (const char *invite)
{
     int compte ;
     do
     {
cout<<invite<<"(1-100) :"; 
cin>>compte ;
} while (compte<1 || compte>100) ;
  return compte;
 }
 

