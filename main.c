#include "stm32f4xx.h"
#include "lcdfunctions.h"

int main(void)
{

    initializeportsforlcd();
    lcdsetupdisplay();

    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;

    TIM1->PSC = 65535;

    TIM1->ARR = 65535;

    TIM1->EGR |= TIM_EGR_UG;

    TIM1->CNT = 0;

    TIM1->CR1 |= TIM_CR1_CEN;

    lcdsetcursorlocation(0,0);
    lcdsendastring("Counter:");

    lcdsetcursorlocation(0,1);
    lcdsendastring("PSC:");

    while(1)
    {

        lcdsetcursorlocation(9,0);
        sendaninteger(TIM1->CNT);
        lcdsendastring("     ");


        lcdsetcursorlocation(4,1);
        sendaninteger(TIM1->PSC);
        lcdsendastring("     ");

        nonexacttimedelay(20000);
    }
}
