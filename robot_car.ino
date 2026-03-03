/*
 * robot car go nyooommmmmmmmm
 */


#include <Servo.h>

#define LEFT  (-90)
#define AHEAD (0)
#define RIGHT (90)

#define DEFAULT_SPEED   (100)

#define DEGREES_TO_MS   (2150)  //1/4 rev
//#define DEGREES_TO_MS   (2090)  //2 rev
//#define DEGREES_TO_MS   (2065)    //4 rev

//calibration constants -- set after building the bot
#define LOOK_OFFSET (0)   //adjust the servo so it looks straight (0 is default)
#define LEFT_SPD_OFF  (1) //if the bot veers right, make this number larger (1 is default)


//motor control pins
#define Lpwm_pin  5		//ENA
#define Rpwm_pin  6		//ENB
#define pinLB 2			//IN1
#define pinLF 4			//IN2
#define pinRB 7			//IN3
#define pinRF 8			//IN4
Servo myservo;


void setup()
{
  myservo.attach(A2);
  pinMode(A1, OUTPUT);
  pinMode(A0, INPUT);
  pinMode(pinLB, OUTPUT); // /pin 2
  pinMode(pinLF, OUTPUT); // pin 4
  pinMode(pinRB, OUTPUT); // pin 7
  pinMode(pinRF, OUTPUT);  // pin 8
  pinMode(Lpwm_pin, OUTPUT);  // pin 5 (PWM)
  pinMode(Rpwm_pin, OUTPUT);  // pin6(PWM)

  look(AHEAD);
  set_speed(DEFAULT_SPEED);
  Serial.begin(9600);

  delay(500);

  //uncomment this if testing hardware on a newly built bot
  //this will stop execution after running
  //hardware_test();
}

void loop()
{
	//your code goes here!!
	//blah blah blah


	//leave this at the end of loop()
	while(1);
}


//////////////////////////////////////////////////////

/*
expected behavior:
wheels go forward, then wheels go backwards, then eyes look
left, then right, then center, then wheels run forward continuously
until the ultrasonic is blocked
*/
void hardware_test(void)
{
  //test wheels
  fd();
  delay(500);
  stop();
  delay(500);
  bk();
  delay(500);
  stop();
  delay(500);

  //test head servo
  look(LEFT);
  delay(500);
  look(RIGHT);
  delay(500);
  look(AHEAD);
  delay(500);

  //test ultrasonic (drive fd until something blocks the ultrasonic sensor)
  fd();
  while(range() > 20);
  stop();

  while(1);
}

int sweep(int deg)
{
  if(deg >= 90)
    deg -= 15;

  const int sweep_range = 6;
  const int sweep_incr = 3;

  long r_min = 10000;
  for(int d=deg-sweep_range; d<=deg+sweep_range; d+=sweep_incr)
  {
    look(d);
    long r = range();
    if(r < r_min)
    {
      r_min = r;
    }
  }
  return r_min;
}

int range(void)
{
  const int iters = 3;
  int r = 0;
  for(int i=0; i<iters; i++)
  {
    r += range_single();
  }
  r /= iters;

  //Serial.print("range = ");
  //Serial.println(r);
  //Serial.println(" mm");

  return r;
}

int range_single(void)
{
  digitalWrite(A1, LOW);
  delayMicroseconds(2);
  digitalWrite(A1, HIGH);
  delayMicroseconds(10);
  digitalWrite(A1, LOW);
  int distance = pulseIn(A0, HIGH) * 10 / 58;
  delay(10);
  return distance;
}

void look(int angle)
{
  int val = 90 - LOOK_OFFSET - angle;
  //Serial.print("writing to servo: ");
  //Serial.println(val);
  myservo.write(val);
  delay(400);
}


void set_speed(unsigned char pwm)
{
  analogWrite(Lpwm_pin, pwm * LEFT_SPD_OFF);
  analogWrite(Rpwm_pin, pwm);
}

void fd()    //  going forward
{
     digitalWrite(pinRB,HIGH);  //making motor move towards right rear
     digitalWrite(pinRF,LOW);
     digitalWrite(pinLB,HIGH);  //making motor move towards left rear
     digitalWrite(pinLF,LOW);
}

void turnR()        //turning right(dual wheel)
{
     digitalWrite(pinRB,LOW);  //making motor move towards right rear
     digitalWrite(pinRF,HIGH);
     digitalWrite(pinLB,HIGH);
     digitalWrite(pinLF,LOW);  //making motor move towards left front
}

void turnL()         //turning left(dual wheel)
{
     digitalWrite(pinRB,HIGH);
     digitalWrite(pinRF,LOW );   //making motor move towards right front
     digitalWrite(pinLB,LOW);   //making motor move towards left rear
     digitalWrite(pinLF,HIGH);
}

void turn(long deg)
{
  if(deg > 0)
  {
    turnR();
  }
  else
  {
    turnL();
    deg = 0 - deg;
  }

  delay(deg * DEGREES_TO_MS / 360);
  stop();
}

void stop()        //stop
{
     digitalWrite(pinRB,HIGH);
     digitalWrite(pinRF,HIGH);
     digitalWrite(pinLB,HIGH);
     digitalWrite(pinLF,HIGH);
}

void bk()         //back up
{
     digitalWrite(pinRB,LOW);  // making motor move towards right rear
     digitalWrite(pinRF,HIGH);
     digitalWrite(pinLB,LOW);  // making motor move towards left rear
     digitalWrite(pinLF,HIGH);
}
