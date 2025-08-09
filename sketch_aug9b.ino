int DELAY = 400;

int mode = 0;

int r1 = 12;
int r2 = 11;
int o1 = 10;
int y1 = 9;
int g1 = 8;
int g2 = 7;
int b1 = 3;
int t1 = 6;
int t2 = 4;

int light[7] = {r1,r2,o1,y1,g1,g2,b1};
bool pattern[7] = {0,0,0,0,0,0,0};

void setup() {
  // put your setup code here, to run once:
  for(int i = 0; i <7;i++){
    pinMode(light[i],OUTPUT);
  }
  pinMode(t1,INPUT);
  pinMode(t2,INPUT);
}

void displayPattern(){
  for(int i = 0; i < 7; i++){
    digitalWrite(light[i], (pattern[i] ? HIGH : LOW));
  }
}

void resetPattern(){
  for(int i = 0; i < 7; i++){
    pattern[i] = 0;
  }
}

void resetDisplay(){
  for(int i = 0; i < 7; i++){
    digitalWrite(light[i], LOW);
  }
}

void numToPattern(int num){
  resetPattern();
  if(double(num)/double(64) >= 1){
    pattern[0] = 1;
    num -= 64;
  }
  if(double(num)/double(32) >= 1){
    pattern[1] = 1;
    num -= 32;
  }
  if(double(num)/double(16) >= 1){
    pattern[2] = 1;
    num -= 16;
  }
  if(double(num)/double(8) >= 1){
    pattern[3] = 1;
    num -= 8;
  }
  if(double(num)/double(4) >= 1){
    pattern[4] = 1;
    num -= 4;
  }
  if(double(num)/double(2) >= 1){
    pattern[5] = 1;
    num -= 2;
  }
  if(num == 1){
    pattern[6] = 1;
  }
}

void onAndOff(int i){
  digitalWrite(light[i], HIGH);
    delay(DELAY);
    digitalWrite(light[i], LOW);
    //delay(DELAY);
}

bool t1Pressed = 0;
bool t2Pressed = 0;

bool buttons(){
  if(digitalRead(t1) == HIGH && t1Pressed == 0){
    mode++;
    if(mode > 1){
      mode = 0;
    }
    t1Pressed = 1;
    resetDisplay();
    return 1;
  }
  if(digitalRead(t1) == LOW){
    t1Pressed = 0;
  }
  if(digitalRead(t2) == HIGH && t2Pressed == 0){
    DELAY += 50;
    if(DELAY > 500){
      DELAY = 50;
    }
    t2Pressed = 1;
  }
  if(digitalRead(t2) == LOW){
   t2Pressed = 0;
  }
  return 0;
}
bool modeSwitch = 0;

void loop() {
  // put your main code here, to run repeatedly:
  switch(mode){
    case 0:
      for(int i = 0; i < 7; i++){
        if(buttons()) {
          modeSwitch = 1;
          break;
          }
        onAndOff(i);
      }
      if(modeSwitch){
        modeSwitch = 0;
        break;
      }
      for(int i = 5; i > 0;i--){
        if(buttons()) {break;}
        onAndOff(i);
      }
    break;
    case 1:
      for(int i = 0; i < 128;i++){
        if(buttons()) {break;}
        numToPattern(i);
        displayPattern();
        delay(DELAY);
      }
    break;
  }
  
}
