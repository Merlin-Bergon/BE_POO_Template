/*********************************************************************
 * @file  Capteur.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Definition des classes capteurs
 *********************************************************************/
#include <Arduino.h>
#include "Ultrasonic.h"
#include "Capteur.h"

// Distances mesurées par l'ultrason en cm, à ajuster sur la maquette
#define DISTANCE_VIDE  30   // reservoir vide
#define DISTANCE_PLEIN  5   // reservoir plein

// Si le capteur de niveau renvoie une mauvaise mesure ou est débranché
#define ERREUR_NIVEAU 1

// Valeurs lues en réel avec analogRead
#define POTENTIOMETRE_MIN  9
#define POTENTIOMETRE_MAX  1024
#define LUMIERE_MIN        12
#define LUMIERE_MAX        754



//---------------------------- Capteur ----------------------------//

Capteur::Capteur(int b)
{
  broche = b;
  valeur = 0;
}

void Capteur::lire()
{
  // rien car chaque classe fille ecrit sa propre version de la fonction
}

float Capteur::getValeur()
{
  return valeur;
}


//-------------------------- Potentiometre --------------------------//

Potentiometre::Potentiometre(int b) : Capteur(b)
{
}

void Potentiometre::lire()
{
  valeur = (analogRead(broche) - POTENTIOMETRE_MIN) * 100.0 / (POTENTIOMETRE_MAX - POTENTIOMETRE_MIN);   // 0 a 100 MW
}


//------------------------- CapteurLumiere --------------------------//

CapteurLumiere::CapteurLumiere(int b) : Capteur(b)
{
}

void CapteurLumiere::lire()
{
  valeur = (analogRead(broche) - LUMIERE_MIN) * 60.0 / (LUMIERE_MAX - LUMIERE_MIN);    // 0 a 60 MW
}


//----------------------------- Ultrason ----------------------------//

Ultrason::Ultrason(int b) : Capteur(b)
{
}

void Ultrason::lire()
{
  Ultrasonic capteur(broche);
  long distance = capteur.MeasureInCentimeters();
  
  if (distance == 0 || distance > DISTANCE_VIDE)
  {
    throw ERREUR_NIVEAU; // arret de la fonction, renvoie au catch
  } 
  valeur = (DISTANCE_VIDE - distance) * 100.0 / (DISTANCE_VIDE - DISTANCE_PLEIN); // conversion de la distance en niveau en %
}