// C++ code
//
#include <LiquidCrystal.h>

LiquidCrystal lcd(7,6,5,4,3,2);

const int WaterPump = 8;
const int DesinPump = 12;     
int Sens_Mois = A0; 
int lightread;
int PIR;
int sens_PIR = A3;
float Moisture;


void setup()
{
 pinMode(Sens_Mois, INPUT); 
 pinMode(sens_PIR, INPUT);
 pinMode(WaterPump, OUTPUT);
 pinMode(DesinPump, OUTPUT);
 Serial.begin(9600);
 lcd.begin(16,2);
 lcd.setCursor(0,0);
 lcd.print("deteksi hama");
 lcd.setCursor(0,1);
 lcd.print("water Pump Auto");
 delay(9000);
 lcd.clear();
}

void loop()
{
  Moisture = analogRead(Sens_Mois); //sensor soil moisture
  Serial.println(Moisture);
  if ((Moisture >= 150 && Moisture <= 339 ) ){
    digitalWrite(WaterPump, LOW);
    lcd.setCursor(0,0);
    lcd.print(Moisture);
    lcd.setCursor(7,0);
    lcd.print("Air Cukup");
    lcd.setCursor(0,1);
    lcd.print("Tanah Basah");
    delay(3000);
    lcd.clear();
  }
  else if ((Moisture >= 340 && Moisture <= 475) ){
    digitalWrite(WaterPump, LOW);
    lcd.setCursor(0,0);
    lcd.print(Moisture);
    lcd.setCursor(7,0);
    lcd.print("Air Cukup");
    lcd.setCursor(0,1);
    lcd.print("Tanah Lembap");
    delay(3000);
    lcd.clear();
  }
  
  else if ((Moisture >= 476 && Moisture <= 1023)){ 
    digitalWrite(WaterPump, HIGH);
    lcd.setCursor(0,0);
    lcd.print(Moisture);
    lcd.setCursor(7,0);
    lcd.print("Butuh Air");
    lcd.setCursor(0,1);
    lcd.print("Tanah Kering");
    delay(3000);
    lcd.clear();
  }

  PIR = digitalRead(sens_PIR);
  if (PIR == HIGH){
    digitalWrite(DesinPump,HIGH);
    Serial.println("Semprotkan pestisida");
  }
    if (PIR == LOW){
    digitalWrite(DesinPump,LOW);
    Serial.println("Tidak ada gangguan hama");
  }
  delay(1000);
}