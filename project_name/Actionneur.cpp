/*********************************************************************
 * @file  Actionneur.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Definition des classes Actionneurs
 *********************************************************************/
#include <Arduino.h>
#include "Actionneur.h"


//---------------------------- Actionneur ----------------------------//

Actionneur::Actionneur(int b)
{
  broche = b;
  etat = 0; // au démarrage l'actionneur est à l'arrêt
}

bool Actionneur::getEtat()
{
  return etat;
}


//-------------------------- Servomoteur --------------------------//

Servomoteur::Servomoteur(int b) : Actionneur(b)
{
}

void Servomoteur::init()
{
    moteur.attach(broche); // branche l'objet Servo sur la broche
    fermer(); // on ferme la vanne au démarrage
}
void Servomoteur::ouvrir()
{
    moteur.write(90); // moteur en position 90°
    etat = 1;
}
void Servomoteur::fermer()
{
    moteur.write(0); // moteur en position 0°
    etat = 0;
}


//------------------------- RelaisPompe --------------------------//

RelaisPompe::RelaisPompe(int b) : Actionneur(b)
{
}

void RelaisPompe::init()
{
    pinMode(broche, OUTPUT); // la broche envoie un signal au relais
    eteindre();  // on arrete la pompe au démarrage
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
