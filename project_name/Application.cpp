/*********************************************************************
 * @file  Application.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Fichier source de l'application
 *********************************************************************/
#include <Arduino.h>
#include <vector>
#include "Application.h"
#include "Capteur.h"
#include "Actionneur.h"
#include "Ecran.h"

using namespace std;

// limites du bassin du haut en %
#define NIVEAU_BAS 5 // en dessous on arrête de turbiner
#define NIVEAU_HAUT 95 // au dessus on arrête de pomper sinon ça déborde

// marge en MW : avec les capteurs on n'a jamais exactement solaire = conso,
// donc en dessous de 5 MW d'écart on dit que c'est à l'équilibre
#define BANDE_MORTE 5

Potentiometre conso(A0); // consommation du réseau
CapteurLumiere prodSol(0); // production solaire, 0 = entrée A0 du convertisseur (pas de la carte)
Ultrason niveau(D5); // niveau d'eau du bassin du haut
Servomoteur vanne(D6);
RelaisPompe pompe(D7);
Ecran ecran;

vector<Capteur*> capteurs; // on met tous les capteurs dedans pour les lire avec une seule boucle


Application::Application()
{
  // Code
  ;
}

Application::~Application()
{
  // Code
  ;
}

void Application::init(void)
{
  Serial.begin(115200);

  vanne.init();
  pompe.init();
  ecran.init();
  prodSol.init();

  // on donne l'adresse (&) car le vector contient des pointeurs
  capteurs.push_back(&conso);
  capteurs.push_back(&prodSol);
  capteurs.push_back(&niveau);

  ecran.afficher("STEP", "Demarrage...");
}


void Application::run(void)
{
  try
  {
    // on lit tous les capteurs, chacun utilise son propre lire()
    for (int i = 0; i < capteurs.size(); i++)
    {
      capteurs[i]->lire();
    }

    float hydro = 0; // ce que produit la turbine, reste à 0 si on ne turbine pas
    String etat; // le mot affiché sur l'écran

    float ecart = prodSol.getValeur() - conso.getValeur();
    if (ecart > -BANDE_MORTE && ecart < BANDE_MORTE)
    {
      // équilibre : on ne fait rien, l'eau reste où elle est
      pompe.eteindre();
      vanne.fermer();
      etat = "STABLE";
    }
    else if (prodSol > conso)
    {
      // trop de solaire, on en profite pour remonter l'eau
      if (niveau.getValeur() < NIVEAU_HAUT)
      {
        // toujours ouvrir la vanne avant la pompe, sinon la pression monte dans la bouteille
        vanne.ouvrir();
        pompe.allumer();
        etat = "POMPE";
      }
      else
      {
        // bassin plein, on arrête
        pompe.eteindre();
        vanne.fermer();
        etat = "PLEIN";
      }
    }
    else if (niveau.getValeur() > NIVEAU_BAS)
    {
      // pas assez de solaire : on laisse redescendre l'eau pour compenser
      pompe.eteindre();
      vanne.ouvrir();
      hydro = conso.getValeur() - prodSol.getValeur();
      etat = "TURBINE";
    }
    else
    {
      // il manque de l'électricité mais il n'y a plus d'eau en haut
      pompe.eteindre();
      vanne.fermer();
      etat = "ALERTE";
    }

    // S = solaire, H = hydraulique, C = consommation
    // (int) pour enlever les virgules, l'écran n'a que 16 caractères par ligne
    String ligne1 = "S:" + String((int)prodSol.getValeur())
                  + " H:" + String((int)hydro)
                  + " C:" + String((int)conso.getValeur());
    String ligne2 = "Niv:" + String((int)niveau.getValeur()) + "% " + etat;
    ecran.afficher(ligne1, ligne2);
  }
  catch (int e)
  {
    // on ne connait plus le niveau d'eau, donc on coupe tout pour pas que ça déborde
    pompe.eteindre();
    vanne.fermer();
    ecran.afficher("ERREUR CAPTEUR", "Niveau");
  }

  delay(1000);
}
