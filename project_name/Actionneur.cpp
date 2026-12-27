/*********************************************************************
 * @file  Actionneur.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Definition des classes Actionneurs
 *********************************************************************/
#include <Arduino.h>
#include "Actionneur.h"


// Actionneur

Actionneur::Actionneur(int b)
{
  broche = b;
  etat = 0; // à l'arrêt au début
}

bool Actionneur::getEtat()
{
  return etat;
}


// Servomoteur

Servomoteur::Servomoteur(int b) : Actionneur(b)
{
}

void Servomoteur::init()
{
    moteur.attach(broche); // on dit au servo sur quelle broche il est
    fermer(); // vanne fermée au démarrage
}
void Servomoteur::ouvrir()
{
    moteur.write(20); // angle trouvé en testant, le tuyau n'est plus pincé
    etat = 1;
}
void Servomoteur::fermer()
{
    moteur.write(90); // à 90° le bras écrase le tuyau
    etat = 0;
}


// RelaisPompe

RelaisPompe::RelaisPompe(int b) : Actionneur(b)
{
}

void RelaisPompe::init()
{
    pinMode(broche, OUTPUT);
    eteindre(); // pour être sûr que la pompe ne démarre pas toute seule
}

void RelaisPompe::allumer()
{
    digitalWrite(broche,HIGH);
    etat = 1;
}

void RelaisPompe::eteindre()
{
    digitalWrite(broche,LOW);
    etat = 0;
}
