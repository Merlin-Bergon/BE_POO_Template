/*********************************************************************
 * @file  Capteur.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Definition des classes capteurs
 *********************************************************************/
#include <Arduino.h>
#include "Capteur.h"

// distances en cm mesurées sur notre maquette, à refaire si on bouge le capteur
#define DISTANCE_VIDE 8.466 // bassin vide, 0 %
#define DISTANCE_PLEIN 1.569 // bassin plein, 100 %
#define DISTANCE_MAX 10 // plus loin que le fond du bassin, donc mesure fausse

// lancée si le capteur est débranché ou mesure n'importe quoi
#define ERREUR_NIVEAU 1

// valeurs lues avec le potentiomètre tourné à fond de chaque côté
#define POTENTIOMETRE_MIN 9
#define POTENTIOMETRE_MAX 1024

// pareil pour la lumière, max réglé pour avoir 60 MW avec la lampe
#define LUMIERE_MIN 200
#define LUMIERE_MAX 12360


// Capteur

Capteur::Capteur(int b)
{
  broche = b;
  valeur = 0;
}

void Capteur::lire()
{
  // vide, chaque classe fille a sa propre version
}

float Capteur::getValeur()
{
  return valeur;
}


// Potentiometre

Potentiometre::Potentiometre(int b) : Capteur(b)
{
}

void Potentiometre::lire()
{
  // produit en croix pour avoir entre 0 et 100 MW
  valeur = (analogRead(broche) - POTENTIOMETRE_MIN) * 100.0 / (POTENTIOMETRE_MAX - POTENTIOMETRE_MIN);
}


// CapteurLumiere

CapteurLumiere::CapteurLumiere(int b) : Capteur(b)
{
}

void CapteurLumiere::init()
{
  ads.begin();
}

void CapteurLumiere::lire()
{
  // pareil mais entre 0 et 60 MW, et on lit sur le convertisseur
  valeur = (ads.readADC_SingleEnded(broche) - LUMIERE_MIN) * 60.0 / (LUMIERE_MAX - LUMIERE_MIN);
}


// Ultrason

Ultrason::Ultrason(int b) : Capteur(b)
{
}

float Ultrason::mesurer()
{
  // on fait la mesure nous même car la bibliothèque arrondit au cm,
  // et notre bassin ne fait que quelques cm de haut

  // petite impulsion pour que le capteur envoie son ultrason
  pinMode(broche, OUTPUT);
  digitalWrite(broche, LOW);
  delayMicroseconds(2);
  digitalWrite(broche, HIGH);
  delayMicroseconds(5);
  digitalWrite(broche, LOW);

  // ensuite on mesure le temps que met l'écho à revenir (en microsecondes)
  pinMode(broche, INPUT);
  long duree = pulseIn(broche, HIGH);
  return duree / 29.0 / 2; // 29 microsecondes par cm, et /2 car le son fait l'aller-retour
}

void Ultrason::lire()
{
  float distance = mesurer();
  
  // 0 veut dire que l'écho n'est jamais revenu
  if (distance == 0 || distance > DISTANCE_MAX)
  {
    throw ERREUR_NIVEAU; // on sort direct de la fonction, c'est le catch de run() qui gère
  } 
  // plus l'eau est haute, plus la distance est petite, donc on fait VIDE - distance
  valeur = (DISTANCE_VIDE - distance) * 100.0 / (DISTANCE_VIDE - DISTANCE_PLEIN);
}

bool operator>(Capteur& a, Capteur& b)
{
  return a.getValeur() > b.getValeur();
}