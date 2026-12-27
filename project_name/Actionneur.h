/*********************************************************************
 * @file  Actionneur.h
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Declaration des classes actionneur
 *********************************************************************/
#ifndef ACTIONNEUR_H_
#define ACTIONNEUR_H_

#include <Servo.h>

class Actionneur // classe mère des actionneurs
{
  protected :
    int broche;    
    bool etat;  

  public :
    Actionneur(int b); // constructeur
    bool getEtat(); // 1 = pompe allumée ou vanne ouverte, 0 sinon
};


class Servomoteur : public Actionneur // le servo sert de vanne : il pince le tuyau pour bloquer l'eau
{
  private :
    Servo moteur; // objet de la bibliothèque Servo
  public : 
    Servomoteur(int b); // constructeur  
    void init();
    void ouvrir(); // libère le tuyau
    void fermer(); // pince le tuyau
};

class RelaisPompe : public Actionneur // le relais allume ou coupe la pompe qui remonte l'eau
{
  public : 
    RelaisPompe(int b); // constructeur
    void init();
    void allumer();
    void eteindre();
};

#endif