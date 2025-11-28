

#define  led_type
#define  Led_Type
#include "stdtypes.h"
#include "DIO_interface.h"
#include "Smart Home.h"
#include "DIO_interface.h"
//#include "MemMap.h"
#include "Utils.h"
#include "RGB.h"
#include "Timers.h"
#include "Automatic System(MTI).h"
#include "SERVO_MOTOR.h"
#include "Automatic_System(MTI)_cfg.h"

/*
#define F_CPU 8000000
#include <util/delay.h>*/

/*
task_t arr_smart[num_task]={
	                        {"ledon 0",On_Off},
	                        {"ledon 1",On_Off},
		                    {"ledon 2",On_Off},
	                        {"ledon 3",On_Off},
	                     	{"ledon 4",On_Off},
						    {"ledoff 0",On_Off},
							{"ledoff 1",On_Off},
							{"ledoff 2",On_Off},
							{"ledoff 3",On_Off},
						    {"ledoff 4",On_Off},
								
							{"rgb white",On_Off},
							{"rgb red",On_Off},
							{"rgb orange",On_Off},
							{"rgb yellow",On_Off},
							{"rgb green",On_Off},
							{"rgb trqaz",On_Off},
							{"rgb cyan",On_Off},
							{"rgb blue",On_Off},
							{"rgb move",On_Off},
							{"rgb rose",On_Off},
							{"rgb clear",On_Off},
	
								 };
								*/
	
extern const task_t arr_smart[num_task];        
volatile static u8 flag;
void Smart_HomeInit(void)
{
	Timer1_Init(TIMER1_FASTPWM_ICR_TOP_MODE,TIMER1_SCALER_8);
	Timer1_OCRA1Mode(OCRA_NON_INVERTING);
	Timer1_OCRB1Mode(OCRB_NON_INVERTING);
	TIMER0_Init(TIMER0_FASTPWM_MODE,TIMER0_SCALER_8);
	TIMER0_OC0Mode(OC0_NON_INVERTING);
	ICR1=255;
	UART_Init();
}
u8 Smart_StringCompare(u8*str)
{
	
	u8 i,j=0;
	for(i=0; str[i]||arr_smart[j].str[i]; i++)
	{
		if(str[i]!=arr_smart[j].str[i])
		{
			i=0;
			j++;
			//return 0;
		}
		else if( (!(str[i+1]) && !(arr_smart[j].str[i+1])) )
		{
			flag=j;
			return 1;
		}
		if(j>22)
		{
			return 0;
		}
	}
	return 0;
	
}

void Smart_SearchString(u8*str)
{
	u8 i,j;
	UART_ReceiveString(str);  //"ansary"
	i=Smart_StringCompare(str);
	/*j=string_len(str);
	str[j]=str[j]-'0';*/
	if(i==1)
	{
		arr_smart[flag].Fptr();
		
	}
	else  
	{
		
		UART_SendString("  <<WRONG STRING 3>>  ");
		LCD_SetCursor(0,1);
		LCD_WriteString(" <Wrong Frame>");
	}
	
}
void On_Off(void)           // led_0=PINC0
{
	if(flag>=19)
	{
		DIO_WritePin(RGB_EN_DES,HIGH);
	}
	/*************     TO turn on led       ***********/
	if (flag==0)
	{
		DIO_WritePin(led_0,HIGH);
	}
	else if (flag==1)
	{
		DIO_WritePin(led_1,HIGH);
	}
	else if (flag==2)
	{
		DIO_WritePin(led_2,HIGH);
	}
	else if (flag==3)
	{
		DIO_WritePin(led_3,HIGH);
	}
	else if (flag==4)
	{
		DIO_WritePin(led_4,HIGH);
	}
	
	/********   TO turn off led      *********/
	
	else if (flag==5)
	{
		DIO_WritePin(led_0,LOW);
	}
	else if (flag==6)
	{
		DIO_WritePin(led_1,LOW);
	}
	else if (flag==7)
	{
		DIO_WritePin(led_2,LOW);
	}
	else if (flag==8)
	{
		DIO_WritePin(led_3,LOW);
	}
	else if (flag==9)
	{
		DIO_WritePin(led_4,LOW);
	}
	
	/*****      RGB          ***************/
	
	else if (flag==10)
	{
		Get_Color(white);
		//DIO_WritePin(PINC3,LOW);
	}
	else if (flag==11)
	{
		Get_Color(red);
		//DIO_WritePin(PINC5,LOW);
	}
	else if (flag==12)
	{
		Get_Color(green);
	}
	else if (flag==13)
	{
		Get_Color(blue);
	}
	else if (flag==14)
	{
		Get_Color(yellow);
	}
	

    /*****      buzzer          ***************/
	
	else if (flag==15)
	{
		DIO_WritePin(Buzzer_onoff,HIGH);
	}
	else if (flag==16)
	{
		DIO_WritePin(Buzzer_onoff,LOW);
	}
	
	 /*****      fan          ***************/
	else if (flag==17)
	{
		DIO_WritePin(M1_IN1,HIGH);
		//DIO_WritePin(M1_IN2,LOW);
	}
	else if (flag==18)
	{
		DIO_WritePin(M1_IN1,LOW);
		//DIO_WritePin(M1_IN2,LOW);
	}
	
	 /*****      servo          ***************/
	else if (flag==19)
	{
		/*LCD_SetCursor(1,10);
		LCD_WriteNumber(12);*/
		SERVO_Init();
		SERVO_SetPosition(180,SERVO_1);
	}
	else if (flag==20)
	{
		
		SERVO_Init();
		SERVO_SetPosition(0,SERVO_1);
	}
	else if (flag==21)
	{
		SERVO_Init();
		SERVO_SetPosition(180,SERVO_2);
		
	}
	else if (flag==22)
	{
		SERVO_Init();
		SERVO_SetPosition(0,SERVO_2);
	}
	else if (flag==23)
	{
		/*OCR0=0;
		OCR1A=0;
		OCR1B=0;*/
	}
	
}







/*
u8 string_compare(u8*str1,u8*str2)
{
	u8 i;

	for(i=0; str1[i]||str2[i]; i++)
	{
		if(str1[i]!=str2[i])
		{
			return 0;
		}

	}
	return 1;

}*/



 /*
	 
	 led
	 rgb
	 buzzer
	 fan
	 servo
	  */