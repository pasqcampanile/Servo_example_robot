#include "mbed.h"
#include "Servo.h"

// Definizione dei pin PWM (D2-D7)
Servo S1(D2);
Servo S2(D3);
Servo S3(D4);
Servo S4(D5);
Servo S5(D6);
Servo S6(D7);

BufferedSerial pc(USBTX, USBRX, 115200);

// Settaggio servo da valore 0–100 
void set_servo(Servo &servo, int percent) {
    float val = percent / 100.0f; // Converte 0-100 in 0.0–1.0
    if (val < 0.0f) val = 0.0f;
    if (val > 1.0f) val = 1.0f;
    servo.write(val);
}

void default_pos(){
    S1.attach(SERVO_POS_MIN);
    S2.attach(SERVO_POS_MIN);
    S3.attach(SERVO_POS_MIN);
    S4.attach(SERVO_POS_MIN);
    S5.attach(SERVO_POS_MIN);
    S6.attach(SERVO_POS_MIN);

    ThisThread::sleep_for(100ms);

    S1.write(50);
    S2.write(50);
    S3.write(50);
    S4.write(50);
    S5.write(50);
    S6.write(50);
}

int main() {

    default_pos();
    char buf[64] = {0};
    int a[6] = {0};

    while (true) {
        if (pc.readable()) {
            memset(buf, 0, sizeof(buf));
            pc.read(buf, sizeof(buf));
            if (buf[0] == '#') {
                sscanf(&buf[1], "%d,%d,%d,%d,%d,%d", &a[0], &a[1], &a[2], &a[3], &a[4], &a[5]);

                S1.write(a[0]);
                S2.write(a[1]);
                S3.write(a[2]);
                S4.write(a[3]);
                S5.write(a[4]);
                S6.write(a[5]);
            }
        }
        ThisThread::sleep_for(10ms);
    }
}






/************************************/


// #include "mbed.h"
// #include <Servo.h>

// Servo servo(D4);

// int main() {

//     servo.attach(SERVO_POS_MIN);

//     while(1) {
//       
//       for (int i = SERVO_POS_MIN; i <= SERVO_POS_MAX; i++)
//       {
//         servo.write(i);
//         wait_us(10000);
//       }

//       
//       for (int i = SERVO_POS_MAX; i >= SERVO_POS_MIN; i--)
//       {
//         servo.write(i);
//         wait_us(10000);
//       }

//       wait_us(1000000);
//     }
//   }