/*
 * Smart_Home.h
 *
 * Created: 09/03/2023 11:14:04
 *  Author: Kimo Store
 */ 


#ifndef SMART HOME_H_
#define SMART HOME_H_

typedef struct{
	u8*str;
	void (*Fptr)(void);
	
}task_t;




/*
{"rgb white",On_Off},
{"rgb red",On_Off},
{"rgb green",On_Off},
{"rgb blue",On_Off},
{"rgb yellow",On_Off},*/
	
#define  rgb white    PINB4
#define  rgb red      PINB4
#define  rgb green    PINB4
#define  rgb blue     PINB4
#define  rgb yellow   PINB4

/*
typedef enum{
	ledon_1=1,
	ledon_2,
	ledon_3,
	ledon_4,
	ledon_5,
	ledon_6,
	ledon_7,
	ledon_8,
	ledon_9,
	ledon_10,
}led_t;
*/

#define num_task   23
void Smart_HomeInit(void);
//void Search_string(u8*str);
u8 Smart_StringCompare(u8*str);
void Smart_SearchString(u8*str);
void On_Off(void);





#endif /* SMART HOME_H_ */