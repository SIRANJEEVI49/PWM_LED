/*
 * File:   PWM_LED.c
 * Author: SIRANJEEVI
 *
 * Created on 25 JUN, 2026, 6:17 PM
 */

#pragma FOSC = HS,WDTE = OFF,PWRTE = ON,BORN = OFF,LVP = OFF ,MCLRE = ON
#include <xc.h>
#define _XTAL_FREQ 20000000
void delay(unsigned int t)
{
    while(t--);
}
void pwm(unsigned int duty)
{
    if(duty > 1023)
    {
        duty = 1023;  // 10 BIT SAMPELS
    }
    CCPR1L = (duty >> 2);  // RC2 PIN SELECT  // UPPER THE 8 BIT
    // CCP1CON| = (a & 0x30)<<4; 
    CCP1CONbits.DC1B = duty & 0x03; // LOWER 2 BITS
}
void adc()
{
    TRISE = 0X01;   // RE0
    ADCON0 = 0X15;  // ANALOG PIN A5/ON
    ADCON1 = 0X80;
}
unsigned int adc_read()
{
    int a,b;
    GO = 1;   // ANALOG BIT CONVERSITION
    while(GO == 1);
    
    a = ADRESL;  // LOW BIT 0 to 8
    b = ADRESH;  // HIGH BIT 2 pin
    
    return((b << 8) + a );
}
void main(void) 
{
    PORTC = TRISC = PORTE = 0X00;
    ANSEL = 0X20;    // ANALOG PIN A5/RE0
    PR2 = 249;       // PRE SCALAR VALVU
    CCP1CON = 0X0C; // PWM MODE IS  ON
    T2CON = 0X05;   // TIMER 2 ENABLE 
    CCPR1L = 0;     // INITIZILE ZERO(0)
    adc();
    unsigned int pot,i;
    // pwm running using at adc
    while(1)
    {     
        pot = adc_read();
        pwm(pot);
    }
    
    // pwm just on and off
    
  /*  while(1)
    {
       for(i = 0; i<1023;i++)
        {
            pwm(i);      
            delay(1000);
        }
        for(i = 1023;i>0;i--)
        {
            pwm(i);
            delay(1000);
        }
    }*/
    return;

}