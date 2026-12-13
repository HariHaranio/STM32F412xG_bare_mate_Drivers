#include "I2S_Driver.h"
#include "RCC_Driver.h"
#include "GPIO_Driver.h"
#include "stm32f412xG.h"
#include "stm32f412xg_macros.h"

void I2S_Init(I2S_Config_t *Config)
{
    I2S_RegDef_t *I2Sx;

    /* 1. Validate configuration pointer */
    if(Config == 0)
    {
        return;
    }

    /* 2. Get I2S peripheral instance */
    I2Sx = Config->I2Sx;

    /* 3. Validate I2S peripheral */
    if((I2Sx != I2S1) &&
       (I2Sx != I2S2) &&
       (I2Sx != I2S3) &&
       (I2Sx != I2S4) &&
       (I2Sx != I2S5))
    {
        return;
    }

    /* Validate prescaler */
    if(Config->Prescaler < 2U)
    {
        return;
    }

    /* 24-bit and 32-bit data require 32-bit channels */
    if((Config->DataLength != I2S_DATA_LEN_16BIT) &&
       (Config->ChannelLength != I2S_CHANNEL_LEN_32BIT))
    {
        return;
    }

    /* 4. Enable I2S peripheral clock */
    RCC_Enable_I2S(I2Sx);

    /* Configure I2S GPIO pins */
    I2S_ConfigureGPIO(I2Sx);

    /* 5. Disable SPI and I2S before configuration */
    I2Sx->CR1 &= ~(1U << 6U);
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_I2SE_Msk;

    /* 6. Select I2S mode */
    I2Sx->I2SCFGR |= SPI_I2SCFGR_I2SMOD_Msk;

    /* 7. Configure operating mode */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_I2SCFG_Msk;
    I2Sx->I2SCFGR |=
        (Config->Mode << SPI_I2SCFGR_I2SCFG_Pos);

    /* 8. Configure communication standard */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_I2SSTD_Msk;
    I2Sx->I2SCFGR |=
        (Config->Standard << SPI_I2SCFGR_I2SSTD_Pos);

    /* 9. Configure data length */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_DATLEN_Msk;
    I2Sx->I2SCFGR |=
        (Config->DataLength << SPI_I2SCFGR_DATLEN_Pos);

    /* 10. Configure channel length */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_CHLEN_Msk;
    I2Sx->I2SCFGR |=
        (Config->ChannelLength << SPI_I2SCFGR_CHLEN_Pos);

    /* 11. Configure clock polarity */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_CKPOL_Msk;
    I2Sx->I2SCFGR |=
        (Config->ClockPolarity << SPI_I2SCFGR_CKPOL_Pos);

    /* 12. Configure PCM synchronization */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_PCMSYNC_Msk;
    I2Sx->I2SCFGR |=
        (Config->PCMSync << SPI_I2SCFGR_PCMSYNC_Pos);

    /* 13. Configure asynchronous start */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_ASTREN_Msk;
    I2Sx->I2SCFGR |=
        (Config->AsyncStart << SPI_I2SCFGR_ASTREN_Pos);

    /* 14. Configure linear prescaler */
    I2Sx->I2SPR &= ~SPI_I2SPR_I2SDIV_Msk;
    I2Sx->I2SPR |=
        (Config->Prescaler << SPI_I2SPR_I2SDIV_Pos);

    /* 15. Configure odd prescaler factor */
    I2Sx->I2SPR &= ~SPI_I2SPR_ODD_Msk;
    I2Sx->I2SPR |=
        (Config->Odd << SPI_I2SPR_ODD_Pos);

    /* 16. Configure master clock output */
    I2Sx->I2SPR &= ~SPI_I2SPR_MCKOE_Msk;
    I2Sx->I2SPR |=
        (Config->MasterClock << SPI_I2SPR_MCKOE_Pos);

    /* GPIO configuration and I2S enable pending */
}
void I2S_DeInit(I2S_Config_t *Config) {
    I2S_RegDef_t *I2Sx;

    /* Validate configuration pointer */
    if(Config == 0)
    {
        return;
    }

    /* Get I2S peripheral instance */
    I2Sx = Config->I2Sx;

    /* Validate I2S peripheral */
    if((I2Sx != I2S1) &&
       (I2Sx != I2S2) &&
       (I2Sx != I2S3) &&
       (I2Sx != I2S4) &&
       (I2Sx != I2S5))
    {
        return;
    }

    /* Disable I2S communication */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_I2SE_Msk;

    /* Disable I2S peripheral clock */
    RCC_Disable_I2S(I2Sx);
}

void I2S_Enable(I2S_Config_t *Config) {
    I2S_RegDef_t *I2Sx;

    /* Validate configuration pointer */
    if(Config == 0)
    {
        return;
    }

    /* Get I2S peripheral instance */
    I2Sx = Config->I2Sx;

    /* Validate I2S peripheral */
    if((I2Sx != I2S1) &&
       (I2Sx != I2S2) &&
       (I2Sx != I2S3) &&
       (I2Sx != I2S4) &&
       (I2Sx != I2S5))
    {
        return;
    }

    /* Enable I2S communication */
    I2Sx->I2SCFGR |= SPI_I2SCFGR_I2SE_Msk;
}

void I2S_Disable(I2S_Config_t *Config) {
    I2S_RegDef_t *I2Sx;

    /* Validate configuration pointer */
    if(Config == 0)
    {
        return;
    }

    /* Get I2S peripheral instance */
    I2Sx = Config->I2Sx;

    /* Validate I2S peripheral */
    if((I2Sx != I2S1) &&
       (I2Sx != I2S2) &&
       (I2Sx != I2S3) &&
       (I2Sx != I2S4) &&
       (I2Sx != I2S5))
    {
        return;
    }

    /* Disable I2S communication */
    I2Sx->I2SCFGR &= ~SPI_I2SCFGR_I2SE_Msk;
}

I2S_Status_t I2S_TransmitData(I2S_Config_t *Config,
                              const uint16_t *TxBuffer,
                              uint32_t Length,
                              uint32_t Timeout){
    I2S_RegDef_t *I2Sx;
    uint32_t TimeoutCount;

    /* Validate input parameters */
    if((Config == 0) || (TxBuffer == 0) || (Length == 0U))
    {
        return I2S_ERROR;
    }

    /* Get I2S peripheral instance */
    I2Sx = Config->I2Sx;

    /* Validate I2S peripheral */
    if((I2Sx != I2S1) &&
       (I2Sx != I2S2) &&
       (I2Sx != I2S3) &&
       (I2Sx != I2S4) &&
       (I2Sx != I2S5))
    {
        return I2S_ERROR;
    }

    /* Check whether I2S is enabled */
    if(!(I2Sx->I2SCFGR & SPI_I2SCFGR_I2SE_Msk))
    {
        return I2S_ERROR;
    }

    /* Check transmit mode */
    if((Config->Mode != I2S_MASTER_TX) &&
       (Config->Mode != I2S_SLAVE_TX))
    {
        return I2S_ERROR;
    }

    while(Length > 0U)
    {
        TimeoutCount = Timeout;

        /* Wait until transmit buffer is empty */
        while(!(I2Sx->SR & SPI_SR_TXE_Msk))
        {
            if(TimeoutCount == 0U)
            {
                return I2S_TIMEOUT;
            }

            TimeoutCount--;
        }

        /* Check for underrun in slave transmit mode */
        if(Config->Mode == I2S_SLAVE_TX)
        {
            if(I2Sx->SR & SPI_SR_UDR_Msk)
            {
                return I2S_UNDERRUN;
            }
        }

        /* Write 16-bit data into the data register */
        I2Sx->DR = *TxBuffer;

        /* Move to the next buffer location */
        TxBuffer++;

        Length--;
    }

    return I2S_OK;
}

I2S_Status_t I2S_ReceiveData(I2S_Config_t *Config,
                             uint16_t *RxBuffer,
                             uint32_t Length,
                             uint32_t Timeout)
{
    I2S_RegDef_t *I2Sx;
    uint32_t TimeoutCount;

    /* Validate input parameters */
    if((Config == 0) || (RxBuffer == 0) || (Length == 0U))
    {
        return I2S_ERROR;
    }

    /* Get I2S peripheral instance */
    I2Sx = Config->I2Sx;

    /* Validate I2S peripheral */
    if((I2Sx != I2S1) &&
       (I2Sx != I2S2) &&
       (I2Sx != I2S3) &&
       (I2Sx != I2S4) &&
       (I2Sx != I2S5))
    {
        return I2S_ERROR;
    }

    /* Check whether I2S is enabled */
    if(!(I2Sx->I2SCFGR & SPI_I2SCFGR_I2SE_Msk))
    {
        return I2S_ERROR;
    }

    /* Check receive mode */
    if((Config->Mode != I2S_MASTER_RX) &&
       (Config->Mode != I2S_SLAVE_RX))
    {
        return I2S_ERROR;
    }

    while(Length > 0U)
    {
        TimeoutCount = Timeout;

        /* Wait until receive buffer is not empty */
        while(!(I2Sx->SR & SPI_SR_RXNE_Msk))
        {
            if(TimeoutCount == 0U)
            {
                return I2S_TIMEOUT;
            }

            TimeoutCount--;
        }

        /* Check for overrun error */
        if(I2Sx->SR & SPI_SR_OVR_Msk)
        {
            /* Clear overrun flag: read DR followed by SR */
            (void)I2Sx->DR;
            (void)I2Sx->SR;

            return I2S_OVERRUN;
        }

        /* Read received 16-bit data */
        *RxBuffer = (uint16_t)I2Sx->DR;

        /* Move to the next buffer location */
        RxBuffer++;

        Length--;
    }

    return I2S_OK;
}

void I2S_ConfigureGPIO(I2S_RegDef_t *I2Sx)
{
    GPIO_PINCONFIG_T GpioI2sPinConfig = {

        .pin = 0,
        .mode = GPIO_MODE_ALT,
        .otype = GPIO_OTYPE_PP,
        .speed = GPIO_SPEED_HIGH,
        .pupdr = GPIO_NO_PULL,
        .alternatefunc = 0
    };

    /* Configure the GPIO for I2S1 */
    if(I2Sx == I2S1)
    {
        /*
         * PA4 - I2S1_WS
         * PA5 - I2S1_CK
         * PA7 - I2S1_SD
         * Alternate Function - 5
         */

        RCC_Enable_GPIO(GPIOA);

        GpioI2sPinConfig.alternatefunc = 5;

        GpioI2sPinConfig.pin = 4;
        GPIO_Init(GPIOA, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 5;
        GPIO_Init(GPIOA, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 7;
        GPIO_Init(GPIOA, &GpioI2sPinConfig);
    }

    /* Configure the GPIO for I2S2 */
    else if(I2Sx == I2S2)
    {
        /*
         * PB12 - I2S2_WS
         * PB13 - I2S2_CK
         * PB15 - I2S2_SD
         * Alternate Function - 5
         */

        RCC_Enable_GPIO(GPIOB);

        GpioI2sPinConfig.alternatefunc = 5;

        GpioI2sPinConfig.pin = 12;
        GPIO_Init(GPIOB, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 13;
        GPIO_Init(GPIOB, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 15;
        GPIO_Init(GPIOB, &GpioI2sPinConfig);
    }

    /* Configure the GPIO for I2S3 */
    else if(I2Sx == I2S3)
    {
        /*
         * PA15 - I2S3_WS
         * PC10 - I2S3_CK
         * PC12 - I2S3_SD
         * Alternate Function - 6
         */

        RCC_Enable_GPIO(GPIOA);
        RCC_Enable_GPIO(GPIOC);

        GpioI2sPinConfig.alternatefunc = 6;

        GpioI2sPinConfig.pin = 15;
        GPIO_Init(GPIOA, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 10;
        GPIO_Init(GPIOC, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 12;
        GPIO_Init(GPIOC, &GpioI2sPinConfig);
    }

    /* Configure the GPIO for I2S4 */
    else if(I2Sx == I2S4)
    {
        /*
         * PE4 - I2S4_WS
         * PE2 - I2S4_CK
         * PE6 - I2S4_SD
         * Alternate Function - 5
         */

        RCC_Enable_GPIO(GPIOE);

        GpioI2sPinConfig.alternatefunc = 5;

        GpioI2sPinConfig.pin = 4;
        GPIO_Init(GPIOE, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 2;
        GPIO_Init(GPIOE, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 6;
        GPIO_Init(GPIOE, &GpioI2sPinConfig);
    }

    /* Configure the GPIO for I2S5 */
    else if(I2Sx == I2S5)
    {
        /*
         * PE4 - I2S5_WS
         * PE2 - I2S5_CK
         * PE6 - I2S5_SD
         * Alternate Function - 6
         */

        RCC_Enable_GPIO(GPIOE);

        GpioI2sPinConfig.alternatefunc = 6;

        GpioI2sPinConfig.pin = 4;
        GPIO_Init(GPIOE, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 2;
        GPIO_Init(GPIOE, &GpioI2sPinConfig);

        GpioI2sPinConfig.pin = 6;
        GPIO_Init(GPIOE, &GpioI2sPinConfig);
    }
}
