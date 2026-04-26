
const int broj_LEDica = 5;
const int pinovi_LED_prsa[] = {9,10,11,12,13};
const int pinovi_LED_trbuh[] = {8,7,6,5,4};

const int pin_senzor_prsa = A0; 
const int pin_podesavanje_min_prsa = A1;  
const int pin_podesavanje_max_prsa = A2;    
const int pin_podesavanje_min_trbuh = A3;  
const int pin_podesavanje_max_trbuh = A4;  
const int pin_senzor_trbuh = A5;      

int ocitanje_podesavanje_min_prsa;   
int ocitanje_podesavanje_max_prsa;   
int ocitanje_senzor_prsa;       
int ocitanje_podesavanje_min_trbuh;   
int ocitanje_podesavanje_max_trbuh;   
int ocitanje_senzor_trbuh;       

int ADC_min_prsa;
int ADC_max_prsa; 
int ADC_min_trbuh;
int ADC_max_trbuh; 

int razmak_prsa;
int razmak_trbuh;
int pragovi_prsa[5];
int pragovi_trbuh[5];

int i = 0;
const int N = 50;
int graf1[N];
int graf2[N];
int graf3[N];
int graf4[N];

void setup() {
  for(int pin=0; pin<broj_LEDica; pin++){
    pinMode(pinovi_LED_prsa[pin],OUTPUT);
    pinMode(pinovi_LED_trbuh[pin],OUTPUT);  
  }

  Serial.begin(9600);
}

void loop() {
  ocitanje_podesavanje_min_prsa = analogRead(pin_podesavanje_min_prsa);  
  ocitanje_podesavanje_max_prsa = analogRead(pin_podesavanje_max_prsa);  
  ocitanje_senzor_prsa = analogRead(pin_senzor_prsa);      
  ocitanje_podesavanje_min_trbuh = analogRead(pin_podesavanje_min_trbuh);   
  ocitanje_podesavanje_max_trbuh = analogRead(pin_podesavanje_max_trbuh);   
  ocitanje_senzor_trbuh = analogRead(pin_senzor_trbuh);     

  ADC_min_prsa = map(ocitanje_podesavanje_min_prsa,0,1023,100,700);
  ADC_max_prsa = map(ocitanje_podesavanje_max_prsa,0,1023,100,700);
  ADC_min_trbuh = map(ocitanje_podesavanje_min_trbuh,0,1023,100,700);
  ADC_max_trbuh = map(ocitanje_podesavanje_max_trbuh,0,1023,100,700);

  razmak_prsa = (ADC_max_prsa - ADC_min_prsa)/(broj_LEDica+1);
  pragovi_prsa[0] = ADC_min_prsa+razmak_prsa;
  for(int i=1; i<broj_LEDica; i++){
    pragovi_prsa[i] = pragovi_prsa[i-1] + razmak_prsa;    
  }

  razmak_trbuh = (ADC_max_trbuh - ADC_min_trbuh)/(broj_LEDica+1);
  pragovi_trbuh[0] = ADC_min_trbuh + razmak_trbuh;
  for(int i=1; i<broj_LEDica; i++){
    pragovi_trbuh[i] = pragovi_trbuh[i-1] + razmak_trbuh;    
  }

  for(int i=0; i<broj_LEDica; i++){
    if(ocitanje_senzor_prsa > pragovi_prsa[i]){
      digitalWrite(pinovi_LED_prsa[i],HIGH);      
    }
    else{
      digitalWrite(pinovi_LED_prsa[i],LOW);
    }

    if(ocitanje_senzor_trbuh > pragovi_trbuh[i]){
      digitalWrite(pinovi_LED_trbuh[i],HIGH);      
    }
    else{
      digitalWrite(pinovi_LED_trbuh[i],LOW);
    }
  }

  Serial.print("Senzor prsa: ");
  Serial.print(ocitanje_senzor_prsa);
  Serial.print(" | ADC min prsa: ");
  Serial.print(ADC_min_prsa);
  Serial.print(" | ADC max prsa: ");
  Serial.print(ADC_max_prsa);
  Serial.print(" Senzor trbuh: ");
  Serial.print(ocitanje_senzor_trbuh);
  Serial.print(" | ADC min trbuh: ");
  Serial.print(ADC_min_trbuh);
  Serial.print(" | ADC max trbuh: ");
  Serial.println(ADC_max_trbuh);
}