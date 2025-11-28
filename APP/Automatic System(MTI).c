/*
 * Automatic_System_MTI_.c
 *
 * Created: 30/11/2023 14:13:47
 *  Author: Ansary Gad Allah  91514
 */ 

#define  led_type
//#define  Led_Type
#include "stdtypes.h"
#include "DIO_interface.h"

#include "Utils.h"
#define F_CPU 8000000
#include <util/delay.h>
#include "ULTRASONIC.h"

#include "Automatic System(MTI).h"
 #include "Automatic_System(MTI)_cfg.h"
#include "LCD.h" 
#include "SERVO_MOTOR.h"
#include "EX_Interrupt.h"  
#include "Smart Home.h"  
#include "UART_Services.h"
#include "Timers.h"
     
	 
	 
	 
	 
   static volatile u16 t1,t2;
   static volatile u8 flag3=0;
   static volatile u16 count1=0,count2=0;
static void F1(void);
static void FF(void);
   u16 GetDes_EXI(u16*des)
   {
	    u16 d,c;
	   static u32 t;
	   Timer1_Init(TIMER1_FASTPWM_ICR_TOP_MODE,TIMER1_SCALER_8);
	   Timer1_OVF_InterruptEnable();
	   Timer1_OVF_SetCallBack(FF);
	   ICR1=1000;
	   EXI_SetCallBack(EX_INT1,F1);
	   EXI_TriggerEdge(EX_INT1,RISING_EDGE);
	   EXI_Enable(EX_INT1);
	   //TCNT1=0;
	   flag3=0;
	   DIO_WritePin(US2,HIGH);
	   _delay_us(10);
	   DIO_WritePin(US2,LOW);
	   while((flag3<2)&&(c<23000))
	   {
		   c++;//
		   _delay_us(1);
	   }
	   if (flag3==2)
	   {
		   
		   t=t2-t1+(u32)count1*1000;
		   d=t/58;
		   *des=d;
	   }
	   return *des;
   }
   
   void System_Init(void)
   {
	   /* Init INTERRUPT*/ 
	   EXI_Init();
	   EXI_Enable(EX_INT0);
	   EXI_TriggerEdge(EX_INT0,RISING_EDGE);
	   EXI_SetCallBack(EX_INT0,Change_Mode);
	   DIO_WritePin(PINB4,LOW); // this iS a button in a keypad for (EX_INT0)
	   
   }
   
    static s8 count;
	
  static volatile u32 d1=0,d2=0;
void Ultrasonic_check(void)
{
	static s16 des1,des2,x1=0,x2=0;
	static u16 pdistance;
	 static u8 flag1=0,flag2=0;
	ULTRASONIC_Init();
	ULTRASONIC_GetDistance(US1,&des1);
	_delay_ms(100);   
	x1=GetDes_EXI(&des2);
	_delay_ms(100); 
	
	SERVO_Init();
	if(des1<=point1 && flag1==0)
	{
		flag1=1;
			(count)++;
		if(count<=max_number_person)
		{
			SERVO_SetPosition(180,SERVO_1);
		}     
	}
	else if(des1>point1)
	{
		flag1=0;
		SERVO_SetPosition(0,SERVO_1);
	} 
	if(des2<=point2 && flag2==0)
	{
		flag2=1;
		
		if(count>0)
		{
			(count)--;
			SERVO_SetPosition(180,SERVO_2);
		}
	}
	else if(des2>point2)
	{
		flag2=0;
		SERVO_SetPosition(0,SERVO_2);
	} 
	d2=des2;
	d1=des1;

}

/*****************************************/

static void F1(void)
{
	
	if (flag3==0)
	{
		t1=TCNT1;
		EXI_TriggerEdge(EX_INT1,FALLING_EDGE);
		flag3=1;
		  count1=0;
		
	}
	else if (flag3==1)
	{
		t2=TCNT1;
		EXI_TriggerEdge(EX_INT1,RISING_EDGE);
		flag3=2;
		
	}
}
static void FF(void)
{
	count1++;
	count2++;
	
}
void Ultrasonic_Get_Count()
{
	
	
	if(count>max_number_person)
	{
		LCD_SetCursor(0,0);
		LCD_WriteString("      SORRY        ");
		LCD_SetCursor(1,0);
		LCD_WriteString(" NOT Available");
		count--;
		_delay_ms(500);
		LCD_Clear();
		  
	}
	else
	{
		if(count>=0)
		{
			LCD_SetCursor(0,0);
			LCD_WriteNumber(count);
			LCD_WriteString(" Persons inside");
			LCD_SetCursor(1,0);
			LCD_WriteString("D1:");
			LCD_WriteNumber(d1);
			LCD_WriteString("     ");
			LCD_SetCursor(1,8);
			LCD_WriteString("D2:");
			LCD_WriteNumber(d2);
			LCD_WriteString("      ");
		}
		
	}
	static u8 buz=0;
	if(count==1)
	{
		if(buz==0)
		{
			buz=1;
			DIO_WritePin(Buzzer_onoff,HIGH);
		}
		u8 i;
		for(i=led_0;i<=led_2;i++)
		{			DIO_WritePin(i,HIGH);
			_delay_ms(500);
		}           DIO_WritePin(led_3,HIGH);
		   _delay_ms(500);
		   DIO_WritePin(led_4,HIGH);
		   _delay_ms(500);
		   
		   
		DIO_WritePin(M1_IN1,HIGH);
		//DIO_WritePin(M1_IN2,LOW);
		DIO_WritePin(Buzzer_onoff,LOW);

		// code
	}
	else if(count==0)
	{
		buz=0;
		u8 i;		     DIO_WritePin(led_4,LOW);
		     _delay_ms(500);             DIO_WritePin(led_3,LOW);
             _delay_ms(500);

		for(i=led_2;i>=led_0;i--)
		{
			DIO_WritePin(i,LOW);
			_delay_ms(500);
		}		
		DIO_WritePin(M1_IN1,LOW);        /*DIO_WritePin(Buzzer_onoff,HIGH);
		_delay_ms(100);
		DIO_WritePin(Buzzer_onoff,LOW);*/
		
		//DIO_WritePin(M1_IN2,LOW);
		// code 		
	}	
}
	static u8 str[20];
void Smart_Mode(void)
{
	

	Smart_HomeInit();
	DIO_WritePin(RGB_EN_DES,LOW);
	//void Search_string(u8*str);
	 Smart_SearchString(str);
	//On_Off();

     /*
	 
	 led
	 rgb
	 buzzer
	 fan
	 servo
	  */
	 
	
	
}

 static volatile u8 flag=0,flag2=0;
void Automatic_System_Runnable(void)
{
	if(flag==0)
	{
		if(flag2==0)
		{
			flag2=1;
			LCD_Clear();
		}
		Ultrasonic_check();
		Ultrasonic_Get_Count();
	}
	else if(flag)
	{
		if(flag2==0)
		{
			flag2=1;
			LCD_Clear();
		}
		LCD_SetCursor(1,3);
		LCD_WriteString("SMART MODE");
		
		Smart_Mode();
		
	}
}

void Change_Mode(void)
{
	flag=!flag;
	flag2=0;
	
    /*LCD_Clear();*/
}





/*
void Servo_rotate(void)
{
	
}*/
/* SERVO_Init();
	
	if(des1<=point1)
	{
		
		SERVO_SetPosition(90);
	}
	else if(des1>point1)
	{
		SERVO_SetPosition(0);
	}
	if(des2<=point2)
	{
		//SERVO_SetPosition(90);	
	}
	else if(des2>point2)
	{
		//SERVO_SetPosition(0);
	}*/