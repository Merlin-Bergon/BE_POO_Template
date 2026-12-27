/*********************************************************************
 * @file  Ecran.h
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Declaration de la classe Ecran (LCD 16x2 Grove)
 *********************************************************************/
#ifndef ECRAN_H_
#define ECRAN_H_

#include <Arduino.h>
#include "rgb_lcd.h"

class Ecran // écran LCD, 2 lignes de 16 caractères
{
  private :
    rgb_lcd lcd; // objet de la bibliothèque Grove

  public :
    Ecran(); // constructeur
    void init();
    void afficher(String ligne1, String ligne2);
};

#endif