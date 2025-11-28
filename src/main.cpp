/*
4. Dar el diagrama de conexiones y codificar un servidor web síncrono con el ESP32
que simule un monitor de tensión de un sensor de potenciómetro, y, además 
el encendido/apagado de un LED cuyo brillo lo determina dicho potenciómetro.
Para este control se posee una página web con las siguientes características:
◦ Título de primer nivel con leyenda “Monitor Tensión”, todo con mayúsculas 
con fuente ‘Courier’, negrita e itálica de 32px. Utilizar la clase “titulo”.
◦ Color del fondo del cuerpo rojo.
◦ Todo centrado.
◦ Una división de clase “borde” de ancho 170px y alto 100px con borde negro 
de 5px sólido de radio 18px y color de fondo negro.
◦ Dentro de esta división hay otra división de clase “pantalla” de ancho 160px 
y alto 90px con borde negro de 1px sólido de radio 10px y color de fondo cyan. 
Agregar margen arriba y abajo de 4px e izquierda y derecha de 4px.
◦ Dentro de esta última división hay una sección (span) con la leyenda 
“Tensión: X.XXV” y reemplazar el X.XX por la tensión medida en cuestión, 
la tensión sola en negrita. Agregar dos espacios en blanco antes de la leyenda para centrar.
◦ Abajo, agregar un botón de toggle (apaga el LED si este está encendido y viceversa)
de ancho 80px, alto 45px color de fondo amarillo, color de texto negro, 
borde negro de 2px sólido y radio de borde de 80px.
Este tiene el texto “APAGAR” o “ENCENDER” según corresponda. Utilizar la clase “boton”.
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
const char* ssid = "CESJT";
const char* password= "itisjtsmg";
WebServer server(80);
String voltaje = "X.XX";
String cambio = "ENCENDER";
int contador=0;
int aux=0;
int led=1;
int valor=0;
int volts=0;
int tiempo=20;
const char pagina_template [] PROGMEM = R"rawliteral(
  <!DOCTYPE html>
    <html>
      <head>
        <meta charset = 'urf-8'>
        <title> Servidor Web </title>
      </head> 
      <body>
        <style>
          .titulo{
            font-family: courier;
            font-weight: bold;
            font-style: italic;
            font-size: 32px;
          }
          body{
          background-color: red;
          text-align: center;
          }
          .borde{
          height: 100px;
          width:170px;
          border: 5px solid black;
          border-radius: 18px;
          background-color: black;
          margin: 0 auto;
          }
          .pantalla{
          width: 160px;
          height: 90px;
          border: 1px solid black;
          border-radius:10px;
          background-color:cyan;
          margin: 4px;
          }
          .boton{
          width: 80px;
          height: 45px;
          background-color: yellow;
          color: black;
          border: 2px solid black;
          border-radius: 80px;
          }
        </style>
        <h1 class = "titulo">MONITOR DE TENSION</h1>
        <div class = "borde">
          <div class ="pantalla">
          <span>Tension: <b>__TENSION__<b>V </span>
          <a href="toogle" ><button class ="boton">__ESTADO__ </button></a>
          </div>
        </div>
        </body>
    </html>
)rawliteral";

void setup(){
   
  Serial.begin(115200);
  pinMode(2, OUTPUT);

  // conexion al wifi como antes
  Serial.print("Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);

  int timeout = 20; // 20 intentos de 500ms = 10 segundos
  while (WiFi.status() != WL_CONNECTED && timeout > 0) {
    delay(500);
    Serial.print(".");
    timeout--;
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nFallo la conexion. Reiniciando...");
    delay(1000);
    ESP.restart();
  }
  Serial.println("\nWiFi conectado!");
  Serial.print("Dirección IP: http://");
  Serial.println(WiFi.localIP());
  
  server.on ("/", [](){
    String pagina = pagina_template;
    pagina.replace ("__TENSION__",voltaje);
    pagina.replace ("__ESTADO__",cambio);
    server.send(200, "text/html", pagina);
  });
  
  server.on("/toogle",[](){
    contador+=1;
    if(contador%2 !=1){
      cambio = "ENCENDER";
      digitalWrite(led,LOW);
    }
    else{
      cambio= "APAGAR";
    }
    server.sendHeader("Location", "/");
    server.send(302, "text/plain","");
  });
  server.begin();
}
void loop(){
  server.handleClient();
  
}