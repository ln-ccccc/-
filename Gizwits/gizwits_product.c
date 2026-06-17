/**
************************************************************
* @file         gizwits_product.c
* @brief        Gizwits control protocol processing, and platform-related       hardware initialization 
* @author       Gizwits
* @date         2017-07-19
* @version      V03030000
* @copyright    Gizwits
* 
* @note         鏈烘櫤浜?鍙负鏅鸿兘纭欢鑰岀敓
*               Gizwits Smart Cloud  for Smart Products
*               閾炬帴|澧炲€贾祙寮€鏀緗涓珛|瀹夊叏|鑷湁|鑷敱|鐢熸€?*               www.gizwits.com
*
***********************************************************/

#include <stdio.h>
#include <string.h>
#include "hal_key.h"
#include "gizwits_product.h"
#include "common.h"
#include "hal_rgb_led.h"
#include "hal_motor.h"
#include "hal_temp_hum.h"
#include "hal_infrared.h"
#include "Logic/control_logic.h"
#include "delay.h"

static uint32_t timerMsCount;
uint8_t aRxBuffer;

typedef control_motor_state_t motorState_t;

static motorState_t s_motorState = CONTROL_MOTOR_STOP;
static bool s_hasValidTempHum = false;
static uint8_t s_lastTemperature = 0;
static uint8_t s_lastHumidity = 0;

/** User area the current device state structure*/
dataPoint_t currentDataPoint;

extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

/**@} */
/**@name Gizwits User Interface
* @{
*/

/**
* @brief Event handling interface

* Description:

* 1. Users can customize the changes in WiFi module status

* 2. Users can add data points in the function of event processing logic, such as calling the relevant hardware peripherals operating interface

* @param [in] info: event queue
* @param [in] data: protocol data
* @param [in] len: protocol data length
* @return NULL
* @ref gizwits_protocol.h
*/
int8_t gizwitsEventProcess(eventInfo_t *info, uint8_t *gizdata, uint32_t len)
{
    uint8_t i = 0;
    dataPoint_t *dataPointPtr = (dataPoint_t *)gizdata;
    moduleStatusInfo_t *wifiData = (moduleStatusInfo_t *)gizdata;
    protocolTime_t *ptime = (protocolTime_t *)gizdata;
    
#if MODULE_TYPE
    gprsInfo_t *gprsInfoData = (gprsInfo_t *)gizdata;
#else
    moduleInfo_t *ptModuleInfo = (moduleInfo_t *)gizdata;
#endif

    if((NULL == info) || (NULL == gizdata))
    {
        return -1;
    }

    for(i=0; i<info->num; i++)
    {
        switch(info->event[i])
        {
        case EVENT_LED_R:
            currentDataPoint.valueLED_R = dataPointPtr->valueLED_R;
            GIZWITS_LOG("Evt: EVENT_LED_R %d \n", currentDataPoint.valueLED_R);
            if(0x01 == currentDataPoint.valueLED_R)
            {
            //user handle
            }
            else
            {
            //user handle    
            }
            break;


        case EVENT_Motor_Speed:
            currentDataPoint.valueMotor_Speed = dataPointPtr->valueMotor_Speed;
            GIZWITS_LOG("Evt:EVENT_Motor_Speed %d\n",currentDataPoint.valueMotor_Speed);
            //user handle
            break;
        case EVENT_Temperature_threshold:
            currentDataPoint.valueTemperature_threshold = dataPointPtr->valueTemperature_threshold;
            GIZWITS_LOG("Evt:EVENT_Temperature_threshold %d\n",currentDataPoint.valueTemperature_threshold);
            //user handle
            break;
        case EVENT_Humidity_threshold:
            currentDataPoint.valueHumidity_threshold = dataPointPtr->valueHumidity_threshold;
            GIZWITS_LOG("Evt:EVENT_Humidity_threshold %d\n",currentDataPoint.valueHumidity_threshold);
            //user handle
            break;


        case WIFI_SOFTAP:
            break;
        case WIFI_AIRLINK:
            break;
        case WIFI_STATION:
            break;
        case WIFI_CON_ROUTER:
 
            break;
        case WIFI_DISCON_ROUTER:
 
            break;
        case WIFI_CON_M2M:
 
            break;
        case WIFI_DISCON_M2M:
            break;
        case WIFI_RSSI:
            GIZWITS_LOG("RSSI %d\n", wifiData->rssi);
            break;
        case TRANSPARENT_DATA:
            GIZWITS_LOG("TRANSPARENT_DATA \n");
            //user handle , Fetch data from [data] , size is [len]
            break;
        case WIFI_NTP:
            GIZWITS_LOG("WIFI_NTP : [%d-%d-%d %02d:%02d:%02d][%d] \n",ptime->year,ptime->month,ptime->day,ptime->hour,ptime->minute,ptime->second,ptime->ntp);
            break;
        case MODULE_INFO:
            GIZWITS_LOG("MODULE INFO ...\n");
#if MODULE_TYPE
            GIZWITS_LOG("GPRS MODULE ...\n");
            //Format By gprsInfo_t
            GIZWITS_LOG("moduleType : [%d] \n",gprsInfoData->Type);
#else
            GIZWITS_LOG("WIF MODULE ...\n");
            //Format By moduleInfo_t
            GIZWITS_LOG("moduleType : [%d] \n",ptModuleInfo->moduleType);
#endif
        break;
        default:
            break;
        }
    }

    return 0;
}

/**
* User data acquisition

* Here users need to achieve in addition to data points other than the collection of data collection, can be self-defined acquisition frequency and design data filtering algorithm

* @param none
* @return none
*/
void userHandle(void)
{
    static uint32_t lastSensorTime = 0;
    uint32_t now = gizGetTimerCount();
    uint8_t temperature = 0, humidity = 0;
    bool infrared = false;
    bool tempHumValid = false;
    motorState_t nextMotorState = s_motorState;

    if (now - lastSensorTime < 200) return;
    lastSensorTime = now;

    if (dht11Read(&temperature, &humidity) == 0)
    {
        tempHumValid = true;
        s_hasValidTempHum = true;
        s_lastTemperature = temperature;
        s_lastHumidity = humidity;
        currentDataPoint.valueTemperature = temperature;
        currentDataPoint.valueHumidity = humidity;
        GIZWITS_LOG("DHT11: T=%dC, H=%d%%\r\n", temperature, humidity);
    }

    infrared = irHandle();
    currentDataPoint.valueInfrared = infrared;

    if (infrared)
    {
        ledRgbControl(255, 255, 255);
        currentDataPoint.valueLED_R = 1;
        GIZWITS_LOG("IR: detected, light on\r\n");
    }
    else
    {
        ledRgbControl(0, 0, 0);
        currentDataPoint.valueLED_R = 0;
        GIZWITS_LOG("IR: clear, light off\r\n");
    }

    if (tempHumValid || s_hasValidTempHum)
    {
        if(!tempHumValid)
        {
            temperature = s_lastTemperature;
            humidity = s_lastHumidity;
        }

        nextMotorState = control_logic_decide_motor_state(temperature, humidity, s_motorState);

        if(nextMotorState != s_motorState)
        {
            motorStatus((nextMotorState == CONTROL_MOTOR_EXTEND) ? Motor_Forward : Motor_Reverse);
            s_motorState = nextMotorState;
        }

        currentDataPoint.valueMotor_Speed = control_logic_motor_state_to_datapoint(s_motorState);

        if(s_motorState == CONTROL_MOTOR_EXTEND)
        {
            GIZWITS_LOG("Motor: extend (T=%d, H=%d)\r\n", temperature, humidity);
        }
        else if(s_motorState == CONTROL_MOTOR_RETRACT)
        {
            GIZWITS_LOG("Motor: retract (T=%d, H=%d)\r\n", temperature, humidity);
        }
        else
        {
            GIZWITS_LOG("Motor: hold (T=%d, H=%d)\r\n", temperature, humidity);
        }
    }
}

void userInit(void)
{
    memset((uint8_t*)&currentDataPoint, 0, sizeof(dataPoint_t));
    s_motorState = CONTROL_MOTOR_STOP;
    s_hasValidTempHum = false;
    s_lastTemperature = 0;
    s_lastHumidity = 0;

    /** Warning !!! DataPoint Variables Init , Must Within The Data Range **/
    currentDataPoint.valueLED_R = 0;
    currentDataPoint.valueMotor_Speed = 0;
    currentDataPoint.valueTemperature_threshold = 20;
    currentDataPoint.valueHumidity_threshold = 50;
    currentDataPoint.valueInfrared = 0;
    currentDataPoint.valueTemperature = 0;
    currentDataPoint.valueHumidity = 0;

}


/**
* @brief Millisecond timing maintenance function, milliseconds increment, overflow to zero

* @param none
* @return none
*/
void gizTimerMs(void)
{
    timerMsCount++;
}

/**
* @brief Read millisecond count

* @param none
* @return millisecond count
*/
uint32_t gizGetTimerCount(void)
{
    return timerMsCount;
}

/**
* @brief MCU reset function

* @param none
* @return none
*/
void mcuRestart(void)
{
    __set_FAULTMASK(1);
    HAL_NVIC_SystemReset();
}

/**@} */

#ifdef __GNUC__
  /* With GCC/RAISONANCE, small printf (option LD Linker->Libraries->Small printf
     set to 'Yes') calls __io_putchar() */
  #define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
  #define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif /* __GNUC__ */
/**
  * @brief  Retargets the C library printf function to the USART.
  * @param  None
  * @retval None
  */
PUTCHAR_PROTOTYPE
{
  /* Place your implementation of fputc here */
  /* e.g. write a character to the USART1 and Loop until the end of transmission */
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xFFFF);
 
  return ch;
}

/**
  * @brief  Period elapsed callback in non blocking mode 
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if(htim==&htim2)
	{
			keyHandle();
			gizTimerMs();
	}
}

/**
* @brief Timer TIM3 init function

* @param none
* @return none
*/
void timerInit(void)
{
	HAL_TIM_Base_Start_IT(&htim2);
}

/**
  * @brief  This function handles USART IDLE interrupt.
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef*UartHandle)  
{  
    if(UartHandle->Instance == USART2)  
    {  
				gizPutData((uint8_t *)&aRxBuffer, 1);

        HAL_UART_Receive_IT(&huart2, (uint8_t *)&aRxBuffer, 1);//寮€鍚笅涓€娆℃帴鏀朵腑鏂? 
    }  
}  

/**
* @brief USART init function

* Serial communication between WiFi modules and device MCU
* @param none
* @return none
*/
void uartInit(void)
{
	HAL_UART_Receive_IT(&huart2, (uint8_t *)&aRxBuffer, 1);//寮€鍚笅涓€娆℃帴鏀朵腑鏂? 
}

/**
* @brief Serial port write operation, send data to WiFi module
*
* @param buf      : buf address
* @param len      : buf length
*
* @return : Return effective data length;-1锛宺eturn failure
*/
int32_t uartWrite(uint8_t *buf, uint32_t len)
{
		uint8_t crc[1] = {0x55};
    uint32_t i = 0;
	
    if(NULL == buf)
    {
        return -1;
    }

    for(i=0; i<len; i++)
    {
        HAL_UART_Transmit_IT(&huart2, (uint8_t *)&buf[i], 1);
				while (huart2.gState != HAL_UART_STATE_READY);//Loop until the end of transmission

        if(i >=2 && buf[i] == 0xFF)
        {
						HAL_UART_Transmit_IT(&huart2, (uint8_t *)&crc, 1);
						while (huart2.gState != HAL_UART_STATE_READY);//Loop until the end of transmission
        }
    }

#ifdef PROTOCOL_DEBUG
    GIZWITS_LOG("MCU2WiFi[%4d:%4d]: ", gizGetTimerCount(), len);
    for(i=0; i<len; i++)
    {
        GIZWITS_LOG("%02x ", buf[i]);

        if(i >=2 && buf[i] == 0xFF)
        {
            GIZWITS_LOG("%02x ", 0x55);
        }
    }
    GIZWITS_LOG("\n");
#endif
		
		return len;
}  

