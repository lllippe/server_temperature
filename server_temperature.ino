#include <AHTxx.h> 
#include <SPI.h> 
#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 32, &Wire, -1);

const char* ssid = "Nome_wifi";
const char* password = "senha_wifi";

float temp;
float umid;

const char* broker = "ip_do_broker";
const char* mqttNomeTopico = "nome_topico";
const char* clientIdOne = "mqtt_esp32_server";
const int porta_mqtt = 1883;
WiFiClient wifiClient;
PubSubClient clientOne(wifiClient);

AHTxx aht20(AHTXX_ADDRESS_X38, AHT2x_SENSOR);

void setup(){
  Serial.begin(115200);
  Wire.begin(21, 22);
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) for(;;);

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
  display.print("Iniciando...");
  display.display();

  WiFi.setAutoReconnect(true);
  WiFi.persistent(true);
  WiFi.mode(WIFI_STA);
  
  aht20.begin();
  delay(100);

  display.clearDisplay();
  display.setCursor(0, 10);
  display.print("Conectando WiFi...");
  display.display();
  initWiFi();

  display.clearDisplay();
  display.setCursor(0, 10);
  display.print("Conectando MQTT...");
  display.display();
  conectarMQTTOne(); 
}

void loop(){
  temp = aht20.readTemperature();
  umid = aht20.readHumidity();
  
  if(temp == 255.00){
    aht20.softReset();
  }
  String jsonToSend = "{\"nome_topico\": " + String(temp) + "}";
  
  checkWifiConnection();
  checkMqttConnection();
  
  publicar(jsonToSend, "nome_topico");

  display.clearDisplay();
  
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print(WiFi.status() == WL_CONNECTED ? "W+" : "W-");

  display.setCursor(45, 0);
  display.setTextSize(1);
  display.printf("%0.0f%% RH", umid);

  display.setCursor(110, 0);
  display.print("B");
  display.print(clientOne.connected() ? "+" : "-");
  
  display.setTextSize(3);
  display.setCursor(5, 8);
  display.print(temp, 1);
  
  int x_pos = (temp < 10) ? 60 : 80;
  if (temp >= 100) x_pos = 100;
  display.setTextSize(1);
  display.setCursor(x_pos, 8); 
  display.print("o");
  
  display.setTextSize(2);
  display.setCursor(x_pos + 7, 13);
  display.print("C");

  display.display();
  
  delay(2000);
}

void initWiFi() {
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
  }
  if (WiFi.status() == WL_CONNECTED){
    Serial.println("WiFi Conectado!");
  }
  Serial.println(WiFi.localIP());
  Serial.print("RRSI: ");
  Serial.println(WiFi.RSSI());
}

void checkWifiConnection(){
    if(WiFi.status() == WL_CONNECTED){
    Serial.println("WiFi Conectado!");
    delay(2000);
  } else {
    WiFi.disconnect(true);
    Serial.println("WiFi não Conectado!");
    delay(2000);  
    initWiFi();  
  }
}

void checkMqttConnection() {
  if(WiFi.status() == WL_CONNECTED){
    if(!clientOne.connected()) {
      conectarMQTTOne();
    } 
  } else {
      initWiFi();    
  }
}

void conectarMQTTOne(){
  Serial.println("Conectando ao Broker");
  clientOne.setServer(broker, porta_mqtt);
  clientOne.setCallback(callbackOne);
  while(!clientOne.connected()){
    delay(500);
    Serial.print(".");
    String clientId = "ESP32Client-";
    clientId += String(random(0xffff), HEX);
    clientOne.connect(clientId.c_str());
  }
  Serial.println("Conectado");
  clientOne.subscribe(mqttNomeTopico);
}

void publicar(String jsonToSend, const char* topico){
  checkWifiConnection();
  checkMqttConnection();
  clientOne.publish(topico, jsonToSend.c_str());
}

void callbackOne(char* topico, byte* valor, unsigned int comprimento){}
