#include <ESP8266WebServer.h>       //This tells the preprocessor to look for this
#include <ESP8266WebServerSecure.h> //header file in the system library directories
#include <Uri.h>
#include <ESP8266WiFi.h>
#include <WiFiClient.h>
#include <ESP8266HTTPClient.h>

const char* ssid = "TP-LINK_D2B1";  //star next to char because it is a 'ssid' variable is a pointer to the given string
const char* password = "Sym$$1776"; 

ESP8266WebServer server(80); //creates an instance of the ESP8266WebServer Class which operates on port 80
                             //Port numbers help direct traffic to a specific router when it gets to that server
                             //Port 80 is reserved for HTTP

#define In_1  5           //this renames the motors but I don't know why they are named 5 and 4
#define In_2 4            // These controls both of the right motors
                          //We also use define as it doesn't consume any memory as it is a text substituion 

void setup() {            //Here we are configuring the pin to be output or inputs
  pinMode(In_1, OUTPUT); //INPUT is where the pin senses data and reports back
  pinMode(In_2, OUTPUT); //OUTPUT is where  the pin can send signals and control data
  Serial.begin(9600);     //This sets up a serial connection between the arduino and the computer
                          //which is used to send data between the two. 9600 is the baud rate aka the speed at which it is sent over the channel
  WiFi.begin(ssid, password); // initiallly connects to the wifi
  Serial.println("");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  IPAddress staticIP(192, 168, 0, 109);
  IPAddress gateway(192, 168, 0, 1);
  IPAddress subnet(255, 255, 255, 0);
  IPAddress dns(8, 8, 8, 8);
  WiFi.config(staticIP, dns, gateway, subnet);

  Serial.println();
  Serial.print("Connected to");
  Serial.print(ssid);
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP()); //This is just show that it connected to the IP Address

  server.on("/action", HTTP_POST, [](){ //This is a method that sets up a router on the server that listens for POST requests
                                        //The first parameter is the route for which the server should listen to, to know to execute this specific funciton
                                        //Second parameter is the type of HTTP request this route should respond to
                                        //Third parameter is lambda function which is a function without a name
  String command = server.arg("command"); //This parses the http request that you send looking for command and matches the key to value that it is set equal to
  if (command == "lock") {
    closeDoorLock();
    Serial.println("Locking the door...");
    server.send(200, "text/plain", "Locking!");
  }
  else if (command == "unlock"){
    openDoorLock();
    Serial.println("Unlocking the door...");
    server.send(200, "text/plain", "Unlocking!");
  } 
  else {
    server.send(400, "text/plain", "Invalid Command");
  }
  });

  server.begin(); //Starts the server allowing it to listen for incoming requests
  Serial.println("HTTP server started");
  delay(1000);
}

void openDoorLock(){
  digitalWrite(In_2, HIGH); //This pushes the doorlock forward, if it is just this by itself, in the loop it will stayed locked as it infinitely pushing it forward
  delay(1000); 
  digitalWrite(In_2, LOW); //This will apply 0 voltage so the lock becomes loose
  delay(1000);
                           //it is because this function is called in the loop it will just push it foward, make it loose
                          //push it forward, make it loose on repeat    
}

void closeDoorLock(){
  digitalWrite(In_1, HIGH); //This retracts the doorlock and locks it
  delay(1000);
  digitalWrite(In_1, LOW);  //This loosens it
  delay(1000);
}

void loop() {
  server.handleClient(); //This keeps on listening for incoming requests from the client and then executes the appropriate function 
}
