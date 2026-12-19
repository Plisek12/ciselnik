#include "grove_alphanumeric_display.h"
Seeed_Digital_Tube display;
#define CHAR_TO_INT(c) ((c) - '0')

char* sw = "SW1.1"; //

// Definování linek
enum LINES {L7 = 0, L8 = 1, L_10 = 2, L_11 = 3};  // neřeš
uint8_t line = L8;      // <- zde nastavíš ovladání pro správnou linku
char* line_c = "L8";  //L7, L8, L-10, L-11

// Číslice elevátorů, pístu atd..
static const byte NazvyPrepinace1[] { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };   // Číslice v technologiích
char const NazvyPrepinace2[] { 'P', 'E', 'R', 'N', 'D', 'V' };          // Písmena technologiích
static byte NONE_NUMBER = 99;                             //Hodnota která se SW chybou zobrazuje na displayi jako prázdné místo

// Minimální počet elevátoru, pístů řetízku, atd..
// { P, E, R, N, D, V }
byte static const MINtech[4][6] {  
  { 0, 1, 0, 1, 1, 0 }, // L7
  { 0, 1, 0, 1, 1, 0 }, // L8
  { 0, 1, 0, 1, 1, 0 }, // L10
  { 0, 1, 0, 1, 1, 0 }  // L11              
};            

// Maximální počet elevátoru, pístů řetízku, atd..
// { P, E, R, N, D, V }
byte MAXtech[4][6] {
  { 2, 6, 6, 2, 2, 0 }, // L7
  { 2, 6, 6, 2, 2, 0 }, // L8
  { 2, 6, 6, 2, 2, 0 }, // L10
  { 2, 6, 6, 2, 2, 0 }, // L11                  
};

// Nějaké nastavení
bool EnableSerial = true;                                 // Povolí seriálovou komunikaci
bool EnableIntro = true;                                  // Povolí startovací animaci po připojení


// Data
bool InputPin[] = { false, false, false, false, false, false, false, false, false, false, false, false, false };  // SW stav vstupů
byte prepinac1;   // BCD přepínač pro číslo technologie
byte prepinac2;   // BCD přepínač pro typ technologie
bool buttons[5];  // Tlačítka
bool ready = false;


// Segmenty displaye
uint16_t tubeTwoFrames[] = {
  SEGMENT_TOP,
  SEGMENT_TOP_LEFT,
  SEGMENT_TOP_LEFT_DIAGONAL,
  SEGMENT_TOP_VERTICAL,
  SEGMENT_TOP_RIGHT_DIAGONAL,
  SEGMENT_TOP_RIGHT,
  SEGMENT_MIDDLE_LEFT,
  SEGMENT_MIDDLE_RIGHT,
  SEGMENT_BOTTOM_LEFT,
  SEGMENT_BOTTOM_LEFT_DIAGONAL,
  SEGMENT_BOTTOM_VERTICAL,
  SEGMENT_BOTTOM_RIGHT_DIAGONAL,
  SEGMENT_BOTTOM_RIGHT,
  SEGMENT_BOTTOM
};
void PrintText(const char* text, uint16_t scrollDelay = 1000) {
  bool left;
  bool right;

  for (int i = 0; i < strlen(text); i+=2) {
    left = false;
    right = false;

    char first = text[i];
    char second = text[i+1];

    if      (!first || first == ' ') display.setTubeSegments(FIRST_TUBE, false);
    else if (isdigit(first)) display.setTubeSingleNum(FIRST_TUBE, CHAR_TO_INT(first));
    else if (first == '.') {  } 
    else    display.setTubeSingleChar(1, first);

dotjump:  
    if      (!second || second == ' ') display.setTubeSegments(SECOND_TUBE, false);
    else if (isdigit(second)) display.setTubeSingleNum(SECOND_TUBE, CHAR_TO_INT(second));
    else if (second == '.') { left = true; i++; second = text[i+1]; goto dotjump; }
    else    display.setTubeSingleChar(0, second);
    
    display.setPoint(left, right);
    display.display();
    delay(scrollDelay);
  }
}
void setup() {
  Initializing();
  BootLogo();
  BCDtoDATA();
}
void loop() {
  InputChange();   
}

void Initializing() {
  Serial.begin(115200);
  Wire.begin();

  // If using two digital displays, use this configuration.
  display.setTubeType(TYPE_2,0x70);    //nastaví typ a adresu   //display.setTubeType(TYPE_4, TYPE_4_DEFAULT_I2C_ADDR);
  display.setBrightness(15);           //nastaví jas
  display.setBlinkRate(BLINK_OFF);     //parametr

  for (int i = 2; i <= 13; i++) {
    Serial.print("PinMode: ");
    Serial.print(i);
    Serial.println(" [INPUT]");
    pinMode(i, INPUT);
  }  
}
void BootFrame1(){
  //frame1
  display.clearBuf();
  display.setTubeSegments(FIRST_TUBE, SEGMENT_TOP + SEGMENT_TOP_LEFT + SEGMENT_TOP_LEFT_DIAGONAL + SEGMENT_TOP_RIGHT + SEGMENT_TOP_RIGHT_DIAGONAL + SEGMENT_TOP_VERTICAL + SEGMENT_MIDDLE_LEFT + SEGMENT_MIDDLE_RIGHT + SEGMENT_BOTTOM_LEFT + SEGMENT_BOTTOM_LEFT_DIAGONAL + SEGMENT_BOTTOM_RIGHT + SEGMENT_BOTTOM_RIGHT_DIAGONAL + SEGMENT_BOTTOM_VERTICAL + SEGMENT_BOTTOM);
  display.setTubeSegments(SECOND_TUBE, SEGMENT_TOP + SEGMENT_TOP_LEFT + SEGMENT_TOP_LEFT_DIAGONAL + SEGMENT_TOP_RIGHT + SEGMENT_TOP_RIGHT_DIAGONAL + SEGMENT_TOP_VERTICAL + SEGMENT_MIDDLE_LEFT + SEGMENT_MIDDLE_RIGHT + SEGMENT_BOTTOM_LEFT + SEGMENT_BOTTOM_LEFT_DIAGONAL + SEGMENT_BOTTOM_RIGHT + SEGMENT_BOTTOM_RIGHT_DIAGONAL + SEGMENT_BOTTOM_VERTICAL + SEGMENT_BOTTOM);
  display.display();
  delay(50);
}
void BootFrame2() {
  //frame2
  display.clearBuf();
  display.setTubeSegments(FIRST_TUBE, SEGMENT_TOP_LEFT_DIAGONAL + SEGMENT_TOP_RIGHT_DIAGONAL + SEGMENT_TOP_VERTICAL + SEGMENT_MIDDLE_LEFT + SEGMENT_MIDDLE_RIGHT + SEGMENT_BOTTOM_LEFT_DIAGONAL + SEGMENT_BOTTOM_RIGHT_DIAGONAL + SEGMENT_BOTTOM_VERTICAL);
  display.setTubeSegments(SECOND_TUBE, SEGMENT_TOP_LEFT_DIAGONAL + SEGMENT_TOP_RIGHT_DIAGONAL + SEGMENT_TOP_VERTICAL + SEGMENT_MIDDLE_LEFT + SEGMENT_MIDDLE_RIGHT + SEGMENT_BOTTOM_LEFT_DIAGONAL + SEGMENT_BOTTOM_RIGHT_DIAGONAL + SEGMENT_BOTTOM_VERTICAL);
  display.display();
  delay(50);
}
void BootFrame3() {
  //frame3
  display.clearBuf();
  display.setTubeSegments(FIRST_TUBE, SEGMENT_TOP_VERTICAL + SEGMENT_MIDDLE_LEFT + SEGMENT_MIDDLE_RIGHT +  SEGMENT_BOTTOM_VERTICAL);
  display.setTubeSegments(SECOND_TUBE, SEGMENT_TOP_VERTICAL + SEGMENT_MIDDLE_LEFT + SEGMENT_MIDDLE_RIGHT +  SEGMENT_BOTTOM_VERTICAL);
  display.display();
  delay(50);
}
void BootLogo() {
  Serial.println("Ready");
  
  if (EnableIntro == true) {
    BootFrame1();
    BootFrame2();
    BootFrame3();

    display.clearBuf(); display.setPoint(true, true);  display.display();
    delay(300);
    display.clearBuf(); display.setPoint(false, false);  display.display();  

    PrintText(line_c, 750);
    delay(750);
    display.clearBuf();
    display.display();  
  }
  
  InputChange(); 
  delay(300);
  ready = true;
  Serial.println("Ready");
}

void InputChange() {
  for (int i = 2; i < 14; i++) {
    if (digitalRead(i) != InputPin[i-2]) {  //i-2 protože indexově pozice pinů nesouhlasí s pozicí v proměných proto je InputPin celý posunut o -2   
      InputPin[i-2] = digitalRead(i); 
      
      Serial.print("\n");
      Serial.print("Input Changed: ");
      Serial.print(i);
      Serial.print(" ");
      Serial.println(InputPin[i-2]);
      
      BCDtoDATA();
    }
  }
}

byte ConvertBCDpr1L8L7(byte pr1) {
  //filtr L8, L7
  //přepínač1 (výber čísla elem.)
  switch (pr1) {
    case 0: pr1 = 0; break;
    case 4: pr1 = 1; break;
    case 12: pr1 = 2; break;
    case 8: pr1 = 3; break;
    case 10: pr1 = 4; break;
    case 14: pr1 = 5; break;
    case 6: pr1 = 6; break;
    case 2: pr1 = 7; break;
    case 3: pr1 = 8; break;
    case 7: pr1 = 9; break;
    case 15: pr1 = 10; break;
    case 11: pr1 = 11; break;
    default: NONE_NUMBER; break;
  }
  return pr1;
}
byte ConvertBCDpr2L8L7(byte pr2) {
  //přepínač2 (výběr typu elem.)
    switch (pr2) {
    case 0: pr2 = 0; break;
    case 1: pr2 = 1; break;
    case 3: pr2 = 2; break;
    case 2: pr2 = 3; break;
    case 6: pr2 = 4; break;
    case 7: pr2 = 5; break;
  }
  return pr2; 
}
void BCDtoDATA() {
  //Převod BCD do Čísla pro přepínač 1 (výběr čísla elementu)
  prepinac1 = 0;
  if (InputPin[11]) prepinac1 = prepinac1 + 1; //A
  if (InputPin[10]) prepinac1 = prepinac1 + 2; //B 
  if (InputPin[9]) prepinac1 = prepinac1 + 4; //C 
  if (InputPin[8]) prepinac1 = prepinac1 + 8; //D
    
  //Převod BCD do Čísla pro přepínač 2 (výběr elementu)
  prepinac2 = 0;
  if (InputPin[7]) prepinac2 = prepinac2 + 1; //A 
  if (InputPin[6]) prepinac2 = prepinac2 + 2; //B
  if (InputPin[5]) prepinac2 = prepinac2 + 4; //C
    
  // převod na tlačítka
  for (uint8_t i = 0; i < 5; i++) { buttons[i] = InputPin[i]; }

  // Filtr
  prepinac1 = ConvertBCDpr1L8L7(prepinac1);
  prepinac2 = ConvertBCDpr2L8L7(prepinac2);
  
  // Odeslat
  if (ready) { 
    PrintDisplay();

    // Serial Print
    if (EnableSerial) {
      Serial.print("\n");
      Serial.print("Pre1: "); Serial.println(prepinac1);
      Serial.print("Pre2: "); Serial.println(prepinac2);
      Serial.print("But1: "); Serial.println(buttons[4]);
      Serial.print("But2: "); Serial.println(buttons[3]);
      Serial.print("But3: "); Serial.println(buttons[2]);
      Serial.print("But4: "); Serial.println(buttons[1]);
      Serial.print("Rsv: "); Serial.println(buttons[0]);
    }
  }
}

byte Omezovac(byte pr1, byte pr2) {
  //Pokuď je neexistující počet elevátoru, pístu, řetízku atd.. vykreslí prázdný znak pomocí čísla '99'
  for (int i = 0; i < 6; i++) {
    if (pr2 == i && (pr1 < MINtech[line][i] || pr1 > MAXtech[line][i]))
      pr1 = NONE_NUMBER;
  }
  return pr1;
}

void PrintDisplay() {  
  display.clearBuf();

  // výpis SW verze
  if (prepinac1 == 11 && prepinac2 == 5) { // SW Version 
    display.setBrightness(15);
    PrintText(sw);
  }
  else { // Normální funkce

    //nastavení jasu podle bez. tlačítka
    if (buttons[1] || buttons[2]) 
      display.setBrightness(15); // nastaví jas na nejvíce
    else
      display.setBrightness(2); // nastaví jas na nejmíň
      
    //OMEZENí///////////////////////////////////
    prepinac1 = Omezovac(prepinac1, prepinac2);
            
    //Platí pro L8 L7
    if (prepinac2 == 3) //Elevator UP   
        display.setTubeSegments(FIRST_TUBE, SEGMENT_BOTTOM_LEFT_DIAGONAL + SEGMENT_BOTTOM_RIGHT_DIAGONAL + SEGMENT_TOP + SEGMENT_TOP_LEFT + SEGMENT_MIDDLE_LEFT + SEGMENT_BOTTOM_LEFT + SEGMENT_BOTTOM + SEGMENT_MIDDLE_RIGHT);  
    else if (prepinac2 == 4) //Elevator DOWN  
        display.setTubeSegments(FIRST_TUBE, SEGMENT_TOP_LEFT_DIAGONAL + SEGMENT_TOP_RIGHT_DIAGONAL + SEGMENT_TOP + SEGMENT_TOP_LEFT + SEGMENT_MIDDLE_LEFT + SEGMENT_BOTTOM_LEFT + SEGMENT_BOTTOM + SEGMENT_MIDDLE_RIGHT); 
    else  //normal podle indexu
        display.setTubeSingleChar(FIRST_TUBE, NazvyPrepinace2[prepinac2]);


    if (prepinac1 == NONE_NUMBER) //Toto způsobí že se na druhém segmentu nic nezobrazí, pokuď je pod omezovačem
      display.setTubeSegments(SECOND_TUBE, false);
    else
      display.setTubeSingleNum(SECOND_TUBE, NazvyPrepinace1[prepinac1]);
        
    display.setPoint(buttons[4], buttons[3]);  
    display.display();
  }
}
