/*********************************************************************
 * @file  Actionneur.h
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Declaration des classes actionneur
 *********************************************************************/
#ifndef ACTIONNEUR_H_
#define ACTIONNEUR_H_

#include <Servo.h>

class Actionneur // classe mère des Actionneurs
{
  protected :
    int broche;    
    bool etat;  

  public :
    Actionneur(int b); // constructeur
    bool getEtat(); // récupère la valeur de l'état dans protected
};


class Servomoteur : public Actionneur // Classe fille Servomoteur qui va actionner la vanne pour turbiner l'eau (pour produire)
{
  private :
    Servo moteur; // objet de la bibliothèque qui envoie le signal au servo
  public : 
    Servomoteur(int b); // constructeur  
    void init();
    void ouvrir(); // rotation de 90°
    void fermer();  //rotation de -90°
};

class RelaisPompe : public Actionneur // classe fille du relai qui va alimenter la pompe qui va stocker l'eau dans le réservoir amont
{
  public : 
    RelaisPompe(int b); //constructeur
    void init();
    void allumer(); // Pompage
    void eteindre(); // Pas de pompage
};

#endif