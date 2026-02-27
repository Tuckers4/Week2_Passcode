#include "mbed.h"
#define BLINKING_RATE 1000ms


void warningMode(DigitalOut &led1, int &incorrectCounter) {
}

void lockdownMode(DigitalOut &led1, DigitalOut led2, int &incorrectCounter) {
}

int main() {
    // Initialise the appropriate digital inputs and outputs
    DigitalOut led1(LED1);
    DigitalOut led2(LED2);
    DigitalOut led3(LED3);
    DigitalIn enter(BUTTON1);
    DigitalIn b1(D2);
    DigitalIn b2(D3);
    DigitalIn b3(D4);
    DigitalIn b4(D5);
    DigitalIn b5(D6);
    DigitalIn b6(D7);

    enter.mode(PullDown);
    b1.mode(PullDown);
    b2.mode(PullDown);
    b3.mode(PullDown);
    b4.mode(PullDown);
    b5.mode(PullDown);
    b6.mode(PullDown);


    int incorrectCounter = 0;
    int lockdownNo = 0;
    while (true) {
        //detect pressed button
        while (b1 == 1 || b2 == 1 || b3 == 1 || b4 == 1 || b5 == 1 || b6 == 1) {
            led3 = 1; //indicates button has been pressed
            ThisThread::sleep_for(500ms); //to give human time to press button
            led3 = 0;
//correct code entered
            if (enter == true) {
                if (b1 && b2 && b3 && b4) {
                    led1 = 1; //correct code LED
                    led3 = 0;
                    ThisThread::sleep_for(500ms);
                    led1= 0;
                    incorrectCounter = 0;
                    //incorrect code entered
                } else {
                    incorrectCounter++;
                    led1 = 0;
                }
                //Warning mode
                if (incorrectCounter == 3) {
                    int warningCounter = 0;
                    while (true) {
                        led1 = !led1;
                        led2 = 0;
                        led3 = 0;
                        ThisThread::sleep_for(BLINKING_RATE);
                        warningCounter++;
                        if (warningCounter == 30) {
                            led1 = 0;
                            break;
                        }
                    }
                }
                //lockdown mode
                if (incorrectCounter == 4) {
                    int LockdownCounter = 0;
                    while (true) {
                        if (enter == true) {
                            if (b2 && b3 && b4 && b5) {
                                incorrectCounter = 0;
                                led2 = 0;
                                led3 = 0;
                                lockdownNo++;
                                break;
                            }
                        }
                        led1 = 1;
                        led2 = !led2;
                        led3 = 0;
                        ThisThread::sleep_for(BLINKING_RATE);
                        LockdownCounter++;
                        if (LockdownCounter == 60) {
                            led1 = 0;
                            led2 = 0;
                            incorrectCounter = 0;
                            lockdownNo++;
                            break;
                        }
                    }
                }
            }
        }
        //tracks the amount of lockdowns
        if (lockdownNo == 1) {
            led1 = 1;
        }
        if (lockdownNo == 2) {
            led1 = 1;
            led2 = 1;
        }
        if (lockdownNo == 3) {
            led1 = 1;
            led2 = 1;
            led3 = 1;
            lockdownNo = 0;
            break;
        }
    }
}
