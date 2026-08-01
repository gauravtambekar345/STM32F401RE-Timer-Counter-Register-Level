
#ifndef lcdfunctionsheader
#include <stdio.h>
#define lcdfunctionsheader

#define LCDD0Pin 1
#define LCDD0Port GPIOA
#define LCDD1Pin 2
#define LCDD1Port GPIOA
#define LCDD2Pin 3
#define LCDD2Port GPIOA
#define LCDD3Pin 4
#define LCDD3Port GPIOA
#define LCDD4Pin 5
#define LCDD4Port GPIOA
#define LCDD5Pin 6
#define LCDD5Port GPIOA
#define LCDD6Pin 7
#define LCDD6Port GPIOA
#define LCDD7Pin 8
#define LCDD7Port GPIOA
#define LCDEnablepin  9
#define LCDEnableport GPIOA
#define LCDReadwritepin  10
#define LCDReadwriteport GPIOA
#define LCDRegisterselectpin  11
#define LCDRegisterselectport GPIOA
#define timedelaybeforeenable 4000
#define timedelaybeforedisable 8000
#define nextline 0b11000000

void nonexacttimedelay (int timedelay){
	volatile int i;
	for (i=0;i< timedelay;i++){

	}
}
void setportandpinforoutput (GPIO_TypeDef *port, int pinnumber){
	if (port==GPIOA){
		RCC ->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
	}
	if (port==GPIOB){
			RCC ->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;
		}
	if (port==GPIOC){
			RCC ->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;
		}
	if (port==GPIOD){
			RCC ->AHB1ENR |= RCC_AHB1ENR_GPIODEN;
		}
	if (port==GPIOE){
			RCC ->AHB1ENR |= RCC_AHB1ENR_GPIOEEN;
		}



	port -> MODER &= ~(1<<((pinnumber*2)+1));
	port -> MODER |= (1<<pinnumber*2);
	port -> OTYPER &= ~(1<<pinnumber);
	port -> OSPEEDR |= (1<<((pinnumber*2)+1)) | (1<<pinnumber*2);

	port -> PUPDR &= ~(1<<pinnumber);


}


void initializeportsforlcd ()
{
	setportandpinforoutput (LCDD0Port, LCDD0Pin);
	setportandpinforoutput (LCDD1Port, LCDD1Pin);
	setportandpinforoutput (LCDD2Port, LCDD2Pin);
	setportandpinforoutput (LCDD3Port, LCDD3Pin);
	setportandpinforoutput (LCDD4Port, LCDD4Pin);
	setportandpinforoutput (LCDD5Port, LCDD5Pin);
	setportandpinforoutput (LCDD6Port, LCDD6Pin);
	setportandpinforoutput (LCDD7Port, LCDD7Pin);
	setportandpinforoutput (LCDEnableport, LCDEnablepin);
	setportandpinforoutput (LCDReadwriteport, LCDReadwritepin);
	setportandpinforoutput (LCDRegisterselectport, LCDRegisterselectpin);
}



void sendbittoportandpin (GPIO_TypeDef *port, int pinnumber, uint8_t bitstate){
	  if (bitstate){
		  GPIOA -> BSRR = (1 << pinnumber);
	  }
	  else {
		  GPIOA -> BSRR = (1 << (pinnumber + 16));
	  }
}

void enablelcd (){
	nonexacttimedelay(timedelaybeforeenable);
	sendbittoportandpin (LCDEnableport, LCDEnablepin, 1 );
}

void lcdsettowrite (){
	sendbittoportandpin (LCDReadwriteport, LCDReadwritepin, 0 );
	enablelcd();
}

void lcdsettoread (){
	sendbittoportandpin (LCDReadwriteport, LCDReadwritepin, 1 );

}

void lcdinstructionmode (){
	sendbittoportandpin (LCDRegisterselectport, LCDRegisterselectpin, 0 );
	enablelcd();
}

void lcdcharactermode (){
	sendbittoportandpin (LCDRegisterselectport, LCDRegisterselectpin, 1 );
	enablelcd();
}


void sendabytetothelcddatapins (char character){
	  sendbittoportandpin (LCDD0Port, LCDD0Pin, character & 0b00000001 );
	  sendbittoportandpin (LCDD1Port, LCDD1Pin, character & 0b00000010 );
	  sendbittoportandpin (LCDD2Port, LCDD2Pin, character & 0b00000100 );
	  sendbittoportandpin (LCDD3Port, LCDD3Pin, character & 0b00001000 );
	  sendbittoportandpin (LCDD4Port, LCDD4Pin, character & 0b00010000 );
	  sendbittoportandpin (LCDD5Port, LCDD5Pin, character & 0b00100000 );
	  sendbittoportandpin (LCDD6Port, LCDD6Pin, character & 0b01000000 );
	  sendbittoportandpin (LCDD7Port, LCDD7Pin, character & 0b10000000 );
	  nonexacttimedelay(timedelaybeforedisable);
	  sendbittoportandpin (LCDEnableport, LCDEnablepin, 0 );


}

void lcdsendacharacter (char character){
	lcdsettowrite();
	lcdcharactermode();
	enablelcd();
	sendabytetothelcddatapins(character);
}

void lcdsendaninstruction (char character){
	lcdsettowrite();
	lcdinstructionmode();
	enablelcd();
	sendabytetothelcddatapins(character);
}

void lcdsendastring (char *stringofcharacters){
	while (*stringofcharacters){
	lcdsendacharacter(*stringofcharacters++);
	}
}

void lcdsetupdisplay(){
	lcdsendaninstruction(0b00111000);
	lcdsendaninstruction(0b00001110);
	lcdsendaninstruction(0b00000110);
	lcdsendaninstruction(0b00000001);
}

void sendaninteger (uint16_t integertobedisplayed){
	char stringnumber[6];
	snprintf(stringnumber, sizeof(stringnumber), "%-5u", integertobedisplayed);
	lcdsendastring (stringnumber);
}

void sendafloatingpoint (float floatingpointtobedisplayed, uint8_t decimalplaces){
	char stringnumber[16];
	snprintf(stringnumber, sizeof(stringnumber), "%.*f", decimalplaces, floatingpointtobedisplayed);
	lcdsendastring(stringnumber);
}

void lcdsetcursorlocation (uint8_t x,uint8_t y){
	lcdsendaninstruction(0x80 + x + (y * 64));
}
#endif
