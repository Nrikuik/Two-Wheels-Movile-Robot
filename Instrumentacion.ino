// Definicion de constantes
#define ADELANTE move_robot(AVANCE, 0.0)
#define ATRAS move_robot(-AVANCE, 0.0)
#define GIRO_IZQ move_robot(0.0, GIRO)
#define GIRO_DER move_robot(0.0, -GIRO)
#define ALTO move_robot(0.0,0.0)

const int IN1 = 13; // Pin de control 1 del Motor 1 (L293D Pin 2)
const int IN3 = 12;     // Pin de control 1 del Motor 2 (L293D Pin 10)
// Pines de Habilitación (ENABLEs) - Para el ejercicio 2, se mantienen en HIGH para usar solo 4 señales de dirección.
const int EN1 = 6;     // Pin Enable Motor 1 (L293D Pin 1)
const int EN2 = 5;     // Pin Enable Motor 2 (L293D Pin 9)
// Sensores infrarojo
const int infra1 = A3;
const int infra2 = A4;
const int infra3 = A5;

const int contact1 =4;
const int contact2 =7;


const int speedT = 150; //Turn speed
int PWM1 = 180;         //PWM motor 1
int PWM2 = 180;         //PWM motor 2

// Variables de posicionó
float posX = 0.0;   // current X position in cm
float posY = 0.0;   // current Y position in cm
float theta = 0.0;  // orientation in degrees (0° = facing up)


int TimeDistance;
int TimeDegree;


// Configuración de los pines de entrada y salida
void setup() {
  int i;
  posX = 0.00;
  posY = 0.00;
  Serial.begin(9600);
  // Inicializa comunicación serial
  pinMode(IN1, OUTPUT);
  pinMode(IN3, OUTPUT);
  // Configurar los pines de Enable como salidas
  pinMode(EN1, OUTPUT);
  pinMode(EN2, OUTPUT);
  // C0nfigurar pines de sensores como entradas
  pinMode(infra1, INPUT);
  pinMode(infra2, INPUT);
  pinMode(infra3, INPUT);
  pinMode(contact1, INPUT);
  pinMode(contact2, INPUT);
  // Confugure Encoder Pins as input

  // Set up default all motors ON
  digitalWrite(EN1, LOW);
  digitalWrite(EN2, LOW);
  digitalWrite(IN1, LOW);
  digitalWrite(IN3, LOW);
}

// Esta función hace que el robot primero gire un angulo y después avance una distancia
void move_robot(float Distance, float Degree){      
    TimeDistance = Distance*25;
    TimeDegree = Degree*10;

    if (Degree < 0) {
      turnRight();
      delay(-TimeDegree);
      stopMotors();
      }
    else if (Degree > 0 ){
      turnLeft();
      delay(TimeDegree);
      stopMotors();
      }
    if (Distance > 0){
      moveFront();
      delay(TimeDistance);
      stopMotors();
      }
    else if (Distance < 0){
      moveBack();
      delay(-TimeDistance);
      stopMotors();
      }
    update_position(Distance, Degree);
 }

void update_position(float distance, float degree) {
  // 1. Update orientation
  theta += degree;

  // Normalize angle to 0–360 range
  if (theta >= 360) theta -= 360;
  if (theta < 0)    theta += 360;

  // 2. If no linear movement, stop here
  if (distance == 0) return;

  // Convert degrees to radians for trig functions
  float rad = theta * (PI / 180.0);

  // 3. Compute displacement
  float dx = distance * sin(rad);  // sin = movement along X
  float dy = distance * cos(rad);  // cos = movement along Y

  // 4. Update global coordinates
  posX += dx;
  posY += dy;
}


float shs(const char *sensor, int num_sensor) {
  float x = -1.0; // valor por defecto si algo sale mal
  
  // ---------- SENSORES INFRARROJOS ----------
  if (strcmp(sensor, "infra") == 0) {
    int pin = -1;
    switch (num_sensor) {
      case 1: pin = infra1; break;
      case 2: pin = infra2; break;
      case 3: pin = infra3; break;
      default: 
        //Serial.println("Error: número de sensor infra inválido");
        return -1.0;
    }
    int raw = analogRead(pin);
    x = map(raw, 0, 1023, 0, 255);
  }

  // ---------- SENSORES DE CONTACTO ----------
  else if (strcmp(sensor, "contact") == 0) {
    int pin = -1;
    switch (num_sensor) {
      case 1: pin = contact1; break;
      case 2: pin = contact2; break;
      default:
        //Serial.println("Error: número de sensor contact inválido");
        return -1.0;
    }
    x = digitalRead(pin); // 0 o 1
  }

  // ---------- SENSOR DESCONOCIDO ----------
  else {
    //Serial.print("Error: tipo de sensor desconocido -> ");
    //Serial.println(sensor);
  }

  return x;
}


// Algoritmo de evasión de obstáculos

void loop(){
  int estado = 0;
  float Si,Sd,Sm;
  float AVANCE = 1;
  float GIRO = 45;
  // Estado inicial
  estado = 0;
  // Loop infinito
  
  while(1){
   // Se leen los sensores
    Si = shs("infra",3);
    Sm = shs("infra",2);
    Sd = shs("infra",1);
    //Serial.print("Estado Presente: ");
    //Serial.println(estado);
    Serial.print(posX);
    Serial.print(",");
    Serial.println(posY);
    //Serial.print("Si: ");
    Serial.print(Si);
    Serial.print(",");
    Serial.print(Sm);
    Serial.print(",");
    //Serial.print("Sd: ");
    Serial.println(Sd);
    switch (estado){
      case 0: // est0
        if (Si < 150){
          if (Sd < 150){
            estado = 0;
            ADELANTE;
            //Serial.println("ADELANTE");
          }
          else{
            estado = 1;
            ALTO;
            //Serial.println("ALTO");
          }
        }
        else{
          if (Sd < 150){
            estado = 3;
            ALTO;
            //Serial.println("ALTO");
          }
          else{
            estado = 5;
            ALTO;
            //Serial.println("ALTO");
          }
        }
        break;

      case 1:// est1
        estado = 2;
        ATRAS;
        //Serial.println("ATRAS");
        break;
      case 2:// est2
        estado = 0;
        GIRO_IZQ;
        //Serial.println("GIRO_IZQ");
        break;
      case 3:// est3
        estado = 4;
        ATRAS;
        //Serial.println("ATRAS");
        break;
      case 4:// est4
        estado = 0;
        GIRO_DER;
        //Serial.println("GIRO_DER");
        break;
      case 5:// est5
        estado = 6;
        ATRAS;
        //Serial.println("ATRAS");
        break;
      case 6:// est6
        estado = 7;
        GIRO_IZQ;
        //Serial.println("GIRO_IZQ");
        break;
      case 7:// est7
        estado = 8;
        GIRO_IZQ;
        //Serial.println("GIRO_IZQ");
        break;
      case 8:// est8
        estado = 9;
        ADELANTE;
        //Serial.println("ADELANTE");
        break;
      case 9:// est9
        estado = 10;
        ADELANTE;
        //Serial.println("ADELANTE");
        break;
      case 10:// est10
        estado = 11;
        GIRO_DER;
        //Serial.println("GIRO_DER");
        break;
      case 11:// est11
        estado = 0;
        GIRO_DER;
        //Serial.println("GIRO_DER");
        break;
      } // end case
  } // end while
} // end Main (loop)



// ----- control de motores -----
void moveFront() {
  digitalWrite(IN1, LOW);
  analogWrite(EN1, PWM1);
  digitalWrite(IN3, LOW);
  analogWrite(EN2, PWM2);
  //Serial.println("Avanzando...");
}

void moveBack() {
  digitalWrite(IN1, HIGH);
  analogWrite(EN1, PWM1);
  digitalWrite(IN3, HIGH);
  analogWrite(EN2, PWM2);
  //Serial.println("Retrocediendo...");
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  analogWrite(EN1, speedT);
  digitalWrite(IN3, LOW);
  analogWrite(EN2, speedT);
  //Serial.println("Giro derecha...");
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  analogWrite(EN1, speedT);
  digitalWrite(IN3, HIGH);
  analogWrite(EN2, speedT);
  //Serial.println("Giro izquierda...");
}

void stopMotors() {
  digitalWrite(EN1, LOW);
  digitalWrite(EN2, LOW);
  //Serial.println("Parado.");
}
