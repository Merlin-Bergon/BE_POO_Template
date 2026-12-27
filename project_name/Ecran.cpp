/*********************************************************************
 * @file  Ecran.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Definition de la classe Ecran
 *********************************************************************/
#include <Wire.h>
#include "Ecran.h"

Ecran::Ecran()
{
}

void Ecran::init()
{
  lcd.begin(16, 2); // 16 caractères, 2 lignes
}

void Ecran::afficher(String ligne1, String ligne2)
{
  lcd.clear(); // sinon l'ancien texte reste derrière
  lcd.setCursor(0, 0); // début de la 1ere ligne
  lcd.print(ligne1);
  lcd.setCursor(0, 1); // début de la 2e ligne
  lcd.print(ligne2);
}