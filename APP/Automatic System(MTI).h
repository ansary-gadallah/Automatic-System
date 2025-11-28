/*
 * Automatic_System_MTI_.h
 *
 * Created: 30/11/2023 14:13:47
 *  Author: Ansary Gad Allah  91514
 */  


#ifndef AUTOMATIC SYSTEM(MTI)_H_
#define AUTOMATIC SYSTEM(MTI)_H_

#ifdef led_type

typedef enum
{
	led_0=PINB0,
	led_1,
	led_2,
	total_led
}led_type;
#define   RGB_EN_DES         PIND7
#endif

 #define   led_3   PINA0
 #define   led_4   PINA7

#ifndef  Led_Type
 
void System_Init(void);
void Ultrasonic_check(void); 
void Ultrasonic_Get_Count(void);
void Smart_Mode(void);               
void Automatic_System_Runnable(void);
void Change_Mode(void);
  u16 GetDes_EXI(u16*des);
#endif

#endif /* AUTOMATIC SYSTEM(MTI)_H_ */