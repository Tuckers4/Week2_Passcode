#include "mbed.h"
#define BLINKING_RATE 1000ms
#define BLINKING_RATE_FAST 500ms

#define BUTTON_PRESS 1

int main() {
    // Initialise the appropriate digital inputs and outputs
#if defined(LED1) && defined(LED2)
    DigitalOut led1(LED1);
    DigitalOut led2(LED2);
    DigitalIn b1(D2);
    DigitalIn b2(D3);
    DigitalIn b3(D4);
    DigitalIn b4(D5);
    DigitalIn b5(D6);
    DigitalIn b6(D7);
#else
    bool led1;
    bool led2;
#endif

    b1.mode(PullDown);
    b2.mode(PullDown);
    b3.mode(PullDown);
    b4.mode(PullDown);
    b5.mode(PullDown);
    b6.mode(PullDown);

    //Warning mode
        int warningCounter = 0;
    while (true) {
        led1 = !led1;
        ThisThread::sleep_for(BLINKING_RATE);
        warningCounter++;
        if (warningCounter == 30) {
            led1 = 0;
            break;
        }
    }





}
