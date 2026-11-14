/*********************************************************************
 * @file  Apllication.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Fichier source de l'application
 *********************************************************************/
#include <Arduino.h>
#include "Application.h"
#include "Capteur.h"

//Potentiometre conso(A0); // création objet potentiomètre
CapteurLumiere prodSol(A0);
Ultrason niveau(D5);

Application::Application()
{
  // Code
  ; 
}
  
Application::~Application()
{
  // Code
  ;
}  

void Application::init(void)
{
  Serial.begin(115200);
}


void Application::run(void)
{
  /*prodSol.lire();
  Serial.println(prodSol.getValeur());
  delay(300);*/

  try
  {
    niveau.lire();
    Serial.println(niveau.getValeur());
  }
  catch (int e)
  {
    Serial.println("Erreur capteur niveau");
  }
  delay(300);
}