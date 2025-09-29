#include <xc.h>
#include "timer0.h"
#include "pps.h"

/* Config Timer0 */
void TIMER0_Initialize(void)
{
    /* Unlock PPS */
    PPS_unlock();
    
    /* Map TMR0 output to RC7 */
    RC7PPS = 0x39;   
    
    /* Lock PPS */
    PPS_lock();
     
}


void TIMER0_Delay(void)
{  
    /* Timer0 as 16-bit timer */
	T0CON0bits.MD16 = 1;
    
    /* Timer0 no postscaler */
    T0CON0bits.OUTPS = 0;
    
    /* Timer0 clock select = HFINTOSC */
    T0CON1bits.CS = 0b011;
    
    /* Timer0 not synchronized to system clocks */
    T0CON1bits.ASYNC = 1;
    
    /* Timer0 prescaler = 256 */ 
    T0CON1bits.CKPS = 0b1000;   
    
    /* Load TMR0 with initial value 0BDB(hex) = 3035(dec) */
    /* TIMER0_time = (1/TMR0_clock_source) x (end_value - initial_value) x prescaler */
    /*             = (1/1MHz ) x (65535-3035) x 256 = 250 ms */
	TMR0H = 0x0B;
	TMR0L = 0xDB;
         
    /* Timer0 enabled */
    T0CON0bits.EN=1;    
    
    /* Wait for TMR0IF = 1 */
    while (PIR3bits.TMR0IF != 1)
              ;
        
    /* Clear TMR0IF bit */
    PIR3bits.TMR0IF = 0;
             
    /* Timer0 disabled */
	T0CON0bits.EN = 0;
}