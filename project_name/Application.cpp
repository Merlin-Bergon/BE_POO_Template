/*********************************************************************
 * @file  Apllication.cpp
 * @author Adrien BORSATO / Merlin BERGON
 * @brief Fichier source de l'application
 *********************************************************************/
#include <Arduino.h>
#include "Application.h"
#include "Capteur.h"

Potentiometre conso(A0); // création objet potentiomètre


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
  conso.lire();
  Serial.println(conso.getValeur());
  delay(300);
}