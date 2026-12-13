#include "RCC_Driver.h"
#include "FLASH_Driver.h"
#include "PWR_Driver.h"
#include "stm32f412xG.h"
#include "stm32f412xg_macros.h"

#define SYSTEM_CLOCK_HZ    100000000UL

/*Enables the GPIO Peripheral Clock for a particular GPIO port */
void RCC_Enable_GPIO(GPIO_RegDef_T *port)
{
	if(port == GPIOA)
	{
		RCC->AHB1ENR |= GPIOA_EN;
	}

	else if (port == GPIOB){
		RCC->AHB1ENR |= GPIOB_EN;
	}

	else if (port == GPIOC){
		RCC->AHB1ENR |= GPIOC_EN;
	}

	else if (port == GPIOD){
		RCC->AHB1ENR |= GPIOD_EN;
	}

	else if (port == GPIOE){
		RCC->AHB1ENR |= GPIOE_EN;
	}

	else if (port == GPIOF){
	    RCC->AHB1ENR |= GPIOF_EN;
	}

	else if (port == GPIOG){
	    RCC->AHB1ENR |= GPIOG_EN;
	}

	else if (port == GPIOH){
		RCC->AHB1ENR |= GPIOH_EN;
	}
}

/*Disables the GPIO Peripheral Clock for a particular GPIO port */
void RCC_Disable_GPIO(GPIO_RegDef_T *port){
	if(port == GPIOA){
		RCC->AHB1ENR &= ~GPIOA_EN;
	}

	else if (port == GPIOB){
		RCC->AHB1ENR &= ~GPIOB_EN;
	}

	else if (port == GPIOC){
		RCC->AHB1ENR &= ~GPIOC_EN;
	}

	else if (port == GPIOD){
		RCC->AHB1ENR &= ~GPIOD_EN;
	}

	else if (port == GPIOE){
		RCC->AHB1ENR &= ~GPIOE_EN;
	}

	else if (port == GPIOF){
	    RCC->AHB1ENR &= ~GPIOF_EN;
	}

	else if (port == GPIOG){
	    RCC->AHB1ENR &= ~GPIOG_EN;
	}

	else if (port == GPIOH){
		RCC->AHB1ENR &= ~GPIOH_EN;
	}
}


void RCC_Config_HSE_SystemClock(void){
    /* Configure Power voltage scaling */
    PWR_SetVoltageScale1();

    /* Configure Flash for 100 MHz */
    FLASH_ConfigFor100MHz();
    // 1. Enable HSE
    RCC->CR |= HSE_ON;

    // 2. Wait until HSE is ready
    while (!(RCC->CR & HSE_RDY));

    // 3. Configure PLL
    // PLLM = 4
    // PLLN = 100
    // PLLP = 2
    // PLLSRC = HSE

    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLM_MASK;
    RCC->PLLCFGR |=  RCC_PLLCFGR_PLLM_DIV4;              // PLLM = 4

    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLN_MASK;
    RCC->PLLCFGR |=  RCC_PLLCFGR_PLLN_MUL100;            // PLLN = 100

    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLP_MASK;
    RCC->PLLCFGR |=  RCC_PLLCFGR_PLLP_DIV2;          // PLLP = 2

    RCC->PLLCFGR &= ~RCC_PLLCFGR_PLLSRC_MASK;
    RCC->PLLCFGR |= RCC_PLLCFGR_PLLSRC_HSE;             // PLLSRC = HSE

    // 4. Configure AHB
    // AHB = SYSCLK / 1
    RCC->CFGR &= ~RCC_CFGR_HPRE_MASK;
    RCC->CFGR |=  RCC_CFGR_HPRE_DIV1;

    // 5. Configure APB1
    // APB1 = HCLK / 2
    RCC->CFGR &= ~RCC_CFGR_PPRE1_MASK;
    RCC->CFGR |=  RCC_CFGR_PPRE1_DIV2;

    // 6. Configure APB2
    // APB2 = HCLK / 1
    RCC->CFGR &= ~RCC_CFGR_PPRE2_MASK;
    RCC->CFGR |=  RCC_CFGR_PPRE2_DIV1;

    /* Configure PLLI2S clock */
    RCC_Config_PLLI2S_Clock();

    // 7. Enable PLL
    RCC->CR |= RCC_CR_PLLON;

    // 8. Wait until PLL is ready
    while (!(RCC->CR & RCC_CR_PLLRDY));

    // 9. Select PLL as System Clock
    RCC->CFGR &= ~RCC_CFGR_SW_MASK;
    RCC->CFGR |=  RCC_CFGR_SW_PLL;

    // 10. Wait until PLL is selected
    while ((RCC->CFGR & RCC_CFGR_SWS_MASK) != RCC_CFGR_SWS_PLL);
}

void RCC_Config_PLLI2S_Clock(void)
{
    /* 1. Disable PLLI2S */
    RCC->CR &= ~RCC_CR_PLLI2SON_Msk;

    /* 2. Wait until PLLI2S is disabled */
    while (RCC->CR & RCC_CR_PLLI2SRDY_Msk);

    /* 3. Select PLLI2S input clock source */
    RCC->PLLI2SCFGR &= ~RCC_PLLI2SCFGR_SRC_Msk;

    /* 4. Configure PLLI2SM = 5 */
    RCC->PLLI2SCFGR &= ~RCC_PLLI2SCFGR_M_Msk;
    RCC->PLLI2SCFGR |= (5U << RCC_PLLI2SCFGR_M_Pos);

    /* 5. Configure PLLI2SN = 128 */
    RCC->PLLI2SCFGR &= ~RCC_PLLI2SCFGR_N_Msk;
    RCC->PLLI2SCFGR |= (128U << RCC_PLLI2SCFGR_N_Pos);

    /* 6. Configure PLLI2SQ = 4 */
    RCC->PLLI2SCFGR &= ~RCC_PLLI2SCFGR_Q_Msk;
    RCC->PLLI2SCFGR |= (4U << RCC_PLLI2SCFGR_Q_Pos);

    /* 7. Configure PLLI2SR = 5 */
    RCC->PLLI2SCFGR &= ~RCC_PLLI2SCFGR_R_Msk;
    RCC->PLLI2SCFGR |= (5U << RCC_PLLI2SCFGR_R_Pos);

    /* 8. Select PLLI2S_R clock for APB1 I2S peripherals */
    RCC->DCKCFGR &= ~RCC_DCKCFGR_I2S1SRC_Msk;

    /* 9. Select PLLI2S_R clock for APB2 I2S peripherals */
    RCC->DCKCFGR &= ~RCC_DCKCFGR_I2S2SRC_Msk;

    /* 10. Enable PLLI2S */
    RCC->CR |= RCC_CR_PLLI2SON_Msk;

    /* 11. Wait until PLLI2S is ready */
    while (!(RCC->CR & RCC_CR_PLLI2SRDY_Msk));
}

void RCC_Enable_SYSCFG(void){ RCC->APB2ENR |= SYSCFG_EN; }
/*
 *                  HSE
                 8 MHz
                   │
                   ▼
              ┌─────────┐
              │   PLL   │
              │ M = 4   │
              │ N = 100 │
              │ P = 2   │
              └────┬────┘
                   │
                100 MHz
                   │
                 SYSCLK
                   │
              ┌────┴────┐
              │         │
             AHB       APB
              │         │
           100 MHz      │
              │         │
             HCLK       ├── APB1 /2 → 50 MHz
                        │
                        └── APB2 /1 → 100 MHz

                        */
uint32_t RCC_Get_PCLK1(void){
    uint32_t hclk;
    uint32_t pclk1;
    uint32_t hpre;
    uint32_t ppre1;

    hpre = (RCC->CFGR & RCC_CFGR_HPRE_MASK_PCLK1) / RCC_CFGR_HPRE_DIV1_PCLK1;

    if (hpre < RCC_CFGR_HPRE_DIV2_ENCODING){
        hclk = SYSTEM_CLOCK_HZ;
    }else{
        hclk = SYSTEM_CLOCK_HZ / (1 << (hpre - 7));
    }

    ppre1 = (RCC->CFGR & RCC_CFGR_PPRE1_MASK_PCLK1) / RCC_CFGR_PPRE1_DIV1_PCLK1;

    if (ppre1 < RCC_CFGR_PPRE_DIV2_ENCODING){
        pclk1 = hclk;
    }else {
        pclk1 = hclk / (1 << (ppre1 - 3));
    }

    return pclk1;
}

uint32_t RCC_Get_PCLK2(void){
    uint32_t hclk;
    uint32_t pclk2;
    uint32_t hpre;
    uint32_t ppre2;

//    hpre = (RCC->CFGR & (0x0F << 4)) / (1 << 4);
    hpre = (RCC->CFGR & RCC_CFGR_HPRE_MASK_PCLK2) / RCC_CFGR_HPRE_DIV1_PCLK2;

    if (hpre < RCC_CFGR_HPRE_DIV2_ENCODING){
        hclk = SYSTEM_CLOCK_HZ;
    }else{
        hclk = SYSTEM_CLOCK_HZ / (1 << (hpre - 7));
    }

    ppre2 = (RCC->CFGR & RCC_CFGR_PPRE2_MASK_PCLK2) / RCC_CFGR_PPRE2_DIV1_PCLK2;

    if (ppre2 < RCC_CFGR_PPRE_DIV2_ENCODING){
        pclk2 = hclk;
    }else{
        pclk2 = hclk / (1 << (ppre2 - 3));
    }

    return pclk2;
}


void RCC_Enable_USART(USART_RegDef_T *USARTx){
    if (USARTx == USART1){
        RCC->APB2ENR |= USART_EN_1;

    }else if (USARTx == USART6){
        RCC->APB2ENR |= USART_EN_6;

    }else if (USARTx == USART2){
        RCC->APB1ENR |= USART_EN_2;

    }else if (USARTx == USART3){
        RCC->APB1ENR |= USART_EN_3;
    }
}


void RCC_Disable_USART(USART_RegDef_T *USARTx){
    if (USARTx == USART1){
        RCC->APB2ENR &= ~USART_EN_1;

    }else if (USARTx == USART6){
        RCC->APB2ENR &= ~USART_EN_6;

    }else if (USARTx == USART2){
        RCC->APB1ENR &= ~USART_EN_2;

    }else if (USARTx == USART3){
        RCC->APB1ENR &= ~USART_EN_3;
    }
}


void RCC_Enable_I2C(I2C_RegDef_T *I2Cx)
{
    if(I2Cx == I2C_1){
        RCC->APB1ENR |= I2C_EN_1;
    }

    else if(I2Cx == I2C_2){
        RCC->APB1ENR |= I2C_EN_2;
    }

    else if(I2Cx == I2C_3){
        RCC->APB1ENR |= I2C_EN_3;
    }

    else if(I2Cx == I2CFMP1){
        RCC->APB1ENR |= I2C_EN_FMP1;
    }
}

void RCC_Disable_I2C(I2C_RegDef_T *I2Cx){
    if(I2Cx == I2C_1){
        RCC->APB1ENR &= ~I2C_EN_1;
    }

    else if(I2Cx == I2C_2){
        RCC->APB1ENR &= ~I2C_EN_2;
    }

    else if(I2Cx == I2C_3){
        RCC->APB1ENR &= ~I2C_EN_3;
    }

    else if(I2Cx == I2CFMP1){
        RCC->APB1ENR &= ~I2C_EN_FMP1;
    }
}

void RCC_Enable_TIM2(void)	{

	RCC->APB1ENR |= RCC_APB1ENR_TIM2EN;
}

void RCC_Disable_TIM2(void)	{

	RCC->APB1ENR &= ~RCC_APB1ENR_TIM2EN;
}

void RCC_Enable_ADC1(ADC_RegDef_T *ADCx)	{

	if(ADCx == ADC1){
		RCC->APB2ENR |= RCC_APB2ENR_ADC1EN;
	}
}
void RCC_Disable_ADC1(ADC_RegDef_T *ADCx){

	if(ADCx == ADC1){
		RCC->APB2ENR &= ~RCC_APB2ENR_ADC1EN;
	}

}


void RCC_Enable_I2S(I2S_RegDef_t *I2Sx){
	if(I2Sx == I2S1){ RCC->APB2ENR |= RCC_I2S_EN_1;

	}else if(I2Sx == I2S2){ RCC->APB1ENR |= RCC_I2S_EN_2;

	}else if(I2Sx == I2S3){ RCC->APB1ENR |= RCC_I2S_EN_3;

	}else if(I2Sx == I2S4){ RCC->APB2ENR |= RCC_I2S_EN_4;

	}else if(I2Sx == I2S5){ RCC->APB2ENR |= RCC_I2S_EN_5;

	}else{
	}
}


void RCC_Disable_I2S(I2S_RegDef_t *I2Sx)
{
    if(I2Sx == I2S1){  RCC->APB2ENR &= ~RCC_I2S_EN_1;

    }else if(I2Sx == I2S2){  RCC->APB1ENR &= ~RCC_I2S_EN_2;

    }else if(I2Sx == I2S3){ RCC->APB1ENR &= ~RCC_I2S_EN_3;

    }else if(I2Sx == I2S4){ RCC->APB2ENR &= ~RCC_I2S_EN_4;

    }else if(I2Sx == I2S5){ RCC->APB2ENR &= ~RCC_I2S_EN_5;

    }else{
    }
}

