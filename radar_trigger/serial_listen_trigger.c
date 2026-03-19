
#include <wiringPi.h>

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define	FAST_COUNT	10000000
#define	SLOW_COUNT	 1000000
#define	PASSES		       5

void speedTest (int pin, int maxCount)
{
  int count, sum, perSec, i ;
  unsigned int start, end ;

  sum = 0 ;

  for (i = 0 ; i < PASSES ; ++i)
  {
    start = millis () ;
    for (count = 0 ; count < maxCount ; ++count){
    //   digitalWrite (pin, 1) ;
    //   digitalWrite (pin, 0) ;
    digitalWriteByte2(0xFF);
      }
    end = millis () ;
    printf (" %6d", end - start) ;
    fflush (stdout) ;
    sum += (end - start) ;
  }

  digitalWrite (pin, 0) ;
  printf (". Av: %6dmS", sum / PASSES) ;
  perSec = (int)(double)maxCount / (double)((double)sum / (double)PASSES) * 1000.0 ;
  printf (": %7d/sec\n", perSec) ;
}

void speedTest2(const int pins){
    while (1){
        digitalWriteByte2(pins);
        delayMicroseconds(2);
        digitalWriteByte2(0x00);
        delayMicroseconds(10);
    }




}


int main (void)
{   
    wiringPiSetup () ;
    wiringPiSetupGpio () ;
    // wiringPiSetupPhys () ;
    for (int i=1; i<=8; i++)
        pinMode (i, OUTPUT) ;
    speedTest2(0xFF);
//   printf ("Raspberry Pi wiringPi GPIO speed test program\n") ;
//   printf ("=============================================\n") ;

// // Start the standard way

//   printf ("\nNative wiringPi method: (%8d iterations)\n", FAST_COUNT) ;
//   wiringPiSetup () ;
//   pinMode (0, OUTPUT) ;
//   speedTest (0, FAST_COUNT) ;

// // GPIO

//   printf ("\nNative GPIO method: (%8d iterations)\n", FAST_COUNT) ;
//   wiringPiSetupGpio () ;
//   pinMode (17, OUTPUT) ;
//   speedTest (17, FAST_COUNT) ;

// // Phys

//   printf ("\nPhysical pin GPIO method: (%8d iterations)\n", FAST_COUNT) ;
//   wiringPiSetupPhys () ;
//   pinMode (11, OUTPUT) ;
//   speedTest (11, FAST_COUNT) ;

// // Switch to SYS mode: -> character device ABI

//   printf ("\n/sys/class/gpio method: (%8d iterations)\n", SLOW_COUNT) ;
//   wiringPiSetupSys () ;
//   speedTest (17, SLOW_COUNT) ;

// // // character device ABI

// //   printf ("\ncharacter device ABI method: (%8d iterations)\n", SLOW_COUNT) ;
// //   wiringPiSetupGpioDevice () ;
// //   pinMode (17, OUTPUT) ;
// //   speedTest (17, SLOW_COUNT) ;


  return 0 ;
}
