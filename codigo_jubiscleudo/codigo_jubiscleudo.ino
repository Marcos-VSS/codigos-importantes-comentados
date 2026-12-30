#define ena 9
#define in1 6
#define in2 7
#define in3 4
#define in4 2
#define enb 10
#define sa A3
#define sb A2

const int setpoint = 70;
const float kpa = 5/**/;
const float kpb = 6/**/;

int rpma;
int rpmb;
float vsa = 0;
float vsb = 0;
bool tsa = false;
bool tsb = false;
unsigned long int tempi;

float rpm_lido_a = 0;
float rpm_lido_b = 0;

float soma_erro_a = 0;
float soma_erro_b = 0;

void setup() {
  pinMode(ena, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(enb, OUTPUT);
  pinMode(sa, INPUT);
  pinMode(sb, INPUT);
  
  Serial.begin(9600);

  tempi = millis();
}

void loop() {
  //esquerda
  if(setpoint >= rpm_lido_a) {
    rpma = kpa*(setpoint - rpm_lido_a);
    if(rpma>255)
      rpma=255;
    //if(rpma<80/**/)
    //  rpma=80;
  }
  else{
    rpma = ((rpma*100)-50/**/)/100;
    Serial.print("a:");
    Serial.println(rpma);
    //Serial.println(rpma);
  }

  //direita
  if(setpoint >= rpm_lido_b) {
    rpmb = kpb*(setpoint - rpm_lido_b);
    if(rpmb>255)
      rpmb=255;
    //if(rpmb<100/**/)
    //  rpmb=100;
  }
  else{ 
    rpmb = ((rpmb*100)-70/**/)/100;
    Serial.print("b:");
    Serial.println(rpmb);
  }
  

  /*if(Serial.available() > 0){
    rpma = Serial.parseInt(); 
    Serial.println(rpma);
    rpmb = Serial.parseInt(); 
    Serial.println(rpmb);

    while (Serial.available() > 0) {
      Serial.read();
    }
  }*/

  
  /*
  if(rpma > 255) {
    rpma=80;
  }
  if(rpmb > 255) {
    rpmb=80;
  }*/
  
  digitalWrite(in1, 0);
  digitalWrite(in2, 1);
  analogWrite(ena, rpma);

  digitalWrite(in3, 0);
  digitalWrite(in4, 1);
  analogWrite(enb, rpmb);

  if(digitalRead(sa) == 0){
    if(tsa == false)
      vsa++;
    tsa = true;
  }
  else {
    tsa = false;
  }
  if(digitalRead(sb) == 0){
    if(tsb == false)
      vsb++;
    tsb = true;
  }
  else {
    tsb = false;
  }
  
  //delay(150);
  if(millis() - tempi >= 250) {
    rpm_lido_a = vsa/20;
    rpm_lido_a *= 240;
    rpm_lido_b = vsb/20;
    rpm_lido_b *= 240;
    soma_erro_a += (setpoint - rpm_lido_a);
    soma_erro_b += (setpoint - rpm_lido_b);
    Serial.print("a lido:");
    Serial.println(rpm_lido_a);
    Serial.print("b lido:");
    Serial.println(rpm_lido_b);
    Serial.print("rpma:");
    Serial.println(rpma);
    Serial.print("rpmb:");
    Serial.println(rpmb);
    /*Serial.print("soma erro a:");
    Serial.println(soma_erro_a);
    Serial.print("soma erro b:");
    Serial.println(soma_erro_b);*/
    vsa = 0;
    vsb = 0;
    tempi = millis();
  }
}

/*
rpm máximo medido: 120
*/
