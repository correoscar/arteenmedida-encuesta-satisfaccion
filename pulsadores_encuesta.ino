//************************************
//* CONTROL DE BOTONES DE ENCUESTA
//* 
//* OBJETIVO: El sistema recibe la pulsación como forma de valoración 
//*           rápida a la atención recibida que es transformado en valor numérico
//* 
//* CONFIGURACIÓN: SSID: nombre de la red WIFI donde se conectará el dispositivo
//*                PASS: contraseña de la red WIFI para conectarse.
//*                CENTRO: identificador numérico del centro donde se encuentra el dispositivo.
//*                SALA: identificador numérico de la sala donde se encuentra el dispositivo.
//*
//* FECHA ÚLT ACTUALIZACIÓN: 25/03/2026
//* PROGRAMADOR: Óscar Úrbez
//************************************

#include <WiFi.h>             //librerías de WIFI
#include <HTTPClient.h>       //librerias para protocolo HTTP
#include <WiFiClientSecure.h> //librería para hacer conexión por HTTPS


const char* endpoint = "https://www.url.com/api/encuesta/rapida";
const char* ssid = "WIFI";
const char* pass = "mikey";
const String token = "mitoken";
const int sala = 2;

// Constantes
const int boton1 = 16;
const int boton2 = 17;
const int boton3 = 18;
const int boton4 = 19;
const int boton5 = 21;

void setup() 
{
  //Inicio de comunicación serial
  Serial.begin(115200);
  delay(1000);

  // Configuración de los botones
  pinMode(boton1, INPUT_PULLUP);
  pinMode(boton2, INPUT_PULLUP);
  pinMode(boton3, INPUT_PULLUP);
  pinMode(boton4, INPUT_PULLUP);
  pinMode(boton5, INPUT_PULLUP);

}

void loop() 
{

  // Leemos los botones
  if (digitalRead(boton1) == LOW) {
    Serial.println("Botón 1 pulsado");
    enviarDatos(1, sala);
  } 
  if (digitalRead(boton2) == LOW) {
    Serial.println("Botón 2 pulsado");
    enviarDatos(2, sala);
  }
  if (digitalRead(boton3) == LOW) {
    Serial.println("Botón 3 pulsado");
    enviarDatos(3, sala);
  }
  if (digitalRead(boton4) == LOW) {
    Serial.println("Botón 4 pulsado");
    enviarDatos(4, sala);
  }
  if (digitalRead(boton5) == LOW) {
    Serial.println("Botón 5 pulsado");
    enviarDatos(5, sala);
  }  
  delay(200);

}

//***********************************************************************************
//* enviarDatos()
//* permite enviar la información de la valoracion a BBDD
//* valoracion - INT - valor entre 1 y 5.
//* salas_id - INT- identificador único de la sala donde está colocado el sensor
//***********************************************************************************
void enviarDatos(int valoracion, int sala)
{
  Serial.print("Enviando datos de valoracion:");
  Serial.print(valoracion);
  Serial.print(", en sala: ");
  Serial.println(sala);

  //Inicializando
  WiFi.begin(ssid, pass);
  HTTPClient http;
  int httpCode = 0;

  //Revisando conexión
  while (WiFi.status() != WL_CONNECTED) 
  {
    delay(500);
    Serial.print(".");
  }

  //Conectados
  if (WiFi.status() == WL_CONNECTED) 
  {
    Serial.println("Está conectado al WIFI");

    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient http;
    http.begin(client, endpoint);

    // Cabeceras
    http.addHeader("Content-Type", "application/json");
    String auth = "Bearer " + token;
    http.addHeader("Authorization", auth);

    // Archivo JSON
    String json = "{\"grado\":" + String(valoracion) + ",\"salas_id\":" + String(sala) + "}";
    Serial.println("Código JSON: " + json);
    int httpResponseCode = http.POST(json);  // Aquñi enviamos la petición.
    Serial.println("Código respuesta: " + String(httpResponseCode));
    String response = http.getString();
    Serial.println("Respuesta: " + response);
  }

  //Controlando respuesta
  if (httpCode > 0)
  {
    Serial.println("código != 0");
  }
  else
  {
    Serial.println("código = 0");
  }

  //Finalizando conexion
  http.end();


}