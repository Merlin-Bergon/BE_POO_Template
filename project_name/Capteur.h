/*********************************************************************
 * @file  Capteur.h
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Declaration des classes capteurs
 *********************************************************************/
#ifndef CAPTEUR_H_
#define CAPTEUR_H_

#include <Adafruit_ADS1X15.h> // pour le convertisseur ADS1115

class Capteur // classe mère des capteurs
{
  protected :
    int broche;    
    float valeur;  

  public :
    Capteur(int b); // constructeur
    virtual void lire(); // virtual pour que chaque capteur du vector utilise sa version de lire()
    float getValeur(); // pour lire valeur depuis l'extérieur, car elle est protected
};


class Potentiometre : public Capteur // classe fille potentiomètre qui représente la consommation du réseau
{
  public :
    Potentiometre(int b); // constructeur
    void lire(); // valeur à convertir en MW
};

class CapteurLumiere : public Capteur // classe fille capteur de luminosité, qui représente la production solaire
{
  private :
    // la carte n'a qu'une seule entrée analogique (prise par le potentiomètre),
    // donc ce capteur passe par un convertisseur
    Adafruit_ADS1115 ads;

  public :
    CapteurLumiere(int b); // constructeur, b = entrée du convertisseur
    void init(); // démarre le convertisseur
    void lire(); // valeur à convertir en MW
};

class Ultrason : public Capteur // classe fille capteur à ultrason qui mesure le niveau du bassin du haut
{
  public : 
    Ultrason(int b); // constructeur
    float mesurer(); // distance entre le capteur et l'eau en cm
    void lire(); // valeur à convertir en %
};

bool operator>(Capteur& a, Capteur& b); // pour pouvoir écrire directement prodSol > conso
#endif