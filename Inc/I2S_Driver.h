#ifndef I2S_DRIVER_H_
#define I2S_DRIVER_H_

#include "stm32f412xG.h"
#include "stm32f412xg_macros.h"

typedef enum {

    I2S_SLAVE_TX  = 0U,
    I2S_SLAVE_RX  = 1U,
    I2S_MASTER_TX = 2U,
    I2S_MASTER_RX = 3U

} I2S_Mode_t;

typedef enum {

    I2S_STANDARD_PHILIPS = 0U,
    I2S_STANDARD_MSB     = 1U,
    I2S_STANDARD_LSB     = 2U,
    I2S_STANDARD_PCM     = 3U

} I2S_Standard_t;

typedef enum
{
    I2S_DATA_LEN_16BIT = 0U,
    I2S_DATA_LEN_24BIT = 1U,
    I2S_DATA_LEN_32BIT = 2U

} I2S_DataLength_t;

typedef enum
{
    I2S_CHANNEL_LEN_16BIT = 0U,
    I2S_CHANNEL_LEN_32BIT = 1U

} I2S_ChannelLength_t;

typedef enum
{
    I2S_CPOL_LOW  = 0U,
    I2S_CPOL_HIGH = 1U

} I2S_ClockPolarity_t;

typedef enum
{
    I2S_PCM_SHORT_FRAME = 0U,
    I2S_PCM_LONG_FRAME  = 1U

} I2S_PCMSync_t;

typedef enum
{
    I2S_MCLK_DISABLE = 0U,
    I2S_MCLK_ENABLE  = 1U

} I2S_MasterClock_t;

typedef enum
{
    I2S_PRESCALER_EVEN = 0U,
    I2S_PRESCALER_ODD  = 1U

} I2S_PrescalerOdd_t;

typedef enum
{
    I2S_ASYNC_DISABLE = 0U,
    I2S_ASYNC_ENABLE  = 1U

} I2S_AsyncStart_t;

typedef enum
{
    I2S_OK = 0U,
    I2S_ERROR,
    I2S_TIMEOUT,
    I2S_OVERRUN,
    I2S_UNDERRUN

} I2S_Status_t;

typedef struct
{
    I2S_RegDef_t         *I2Sx;

    I2S_Mode_t           Mode;
    I2S_Standard_t       Standard;
    I2S_DataLength_t     DataLength;
    I2S_ChannelLength_t  ChannelLength;
    I2S_ClockPolarity_t  ClockPolarity;
    I2S_PCMSync_t        PCMSync;
    I2S_MasterClock_t    MasterClock;
    I2S_PrescalerOdd_t   Odd;
    I2S_AsyncStart_t     AsyncStart;

    uint8_t              Prescaler;

} I2S_Config_t;


void I2S_Init(I2S_Config_t *Config);
void I2S_DeInit(I2S_Config_t *Config);

void I2S_Enable(I2S_Config_t *Config);
void I2S_Disable(I2S_Config_t *Config);

I2S_Status_t I2S_ReceiveData(I2S_Config_t *Config,uint16_t *RxBuffer,uint32_t Length,uint32_t Timeout);

I2S_Status_t I2S_TransmitData(I2S_Config_t *Config,const uint16_t *TxBuffer,uint32_t Length,uint32_t Timeout);

void I2S_ConfigureGPIO(I2S_RegDef_t *I2Sx);

#endif /* I2S_DRIVER_H_ */
