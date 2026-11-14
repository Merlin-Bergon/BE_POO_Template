/*********************************************************************
 * @file  Capteur.h
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Declaration des classes capteurs
 *********************************************************************/
#ifndef CAPTEUR_H_
#define CAPTEUR_H_

class Capteur // classe mère des capteurs
{
  protected :
    int broche;    
    float valeur;  

  public :
    Capteur(int b); // constructeur
    virtual void lire(); //  virtual : dans la liste vector de Capteur, chaque capteur utilise SA version de lire() car ils n'ont pas tous la même unité.
    float getValeur(); // récupère la valeur de valeur dans protected
};


class Potentiometre : public Capteur // Classe fille potentiomètre qui réprésente la consommation du réseau
{
  public :
    Potentiometre(int b); // constructeur
    void lire(); // valeur à convertir en MW
};

class CapteurLumiere : public Capteur // classe fille capteur de lumionosité, qui représente la production solaire
{
  public : 
    CapteurLumiere(int b); //constructeur
    void lire(); // valeur à convertir en MW
};

class Ultrason : public Capteur // classe fille capteur à Ultrason qui mesure le niveau du réservoir amont
{
  public : 
    Ultrason(int b); // constructeur
    void lire(); // valeur à convertir en %
};
#endif