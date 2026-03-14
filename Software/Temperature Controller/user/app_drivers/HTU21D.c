#include "HTU21D.h"


#define IIC_LL_DRIVE_EN 0
#if IIC_LL_DRIVE_EN
#define IIC_CHANNEL I2C4
#endif

/*!
 * @brief   IIC写入数据
 * @param   [in] dev_addr：iic器件地址
 * @param   [in] value：需要发送的数据
 * @param   [in] len：数据长度
 * @return 	NULL
 */
static void htu21d_iic_write_data(uint8_t dev_addr, uint8_t *value, uint8_t len)
{
#if IIC_LL_DRIVE_EN

    while (LL_I2C_IsActiveFlag_BUSY(IIC_CHANNEL) == SET)
        ;

    LL_I2C_HandleTransfer(IIC_CHANNEL, dev_addr, LL_I2C_ADDRSLAVE_7BIT, len, LL_I2C_MODE_AUTOEND, LL_I2C_GENERATE_START_WRITE);

    for (uint16_t i = 0; i < len; i++)
    {
        while (LL_I2C_IsActiveFlag_TXE(IIC_CHANNEL) == RESET)
            ;
        LL_I2C_TransmitData8(IIC_CHANNEL, value[i]);
    }
    while (LL_I2C_IsActiveFlag_STOP(IIC_CHANNEL) == RESET)
        ;

    LL_I2C_ClearFlag_STOP(IIC_CHANNEL);
#else
    for (int i = 0; i < 3; i++)
    {
        if (HAL_I2C_Master_Transmit(&I2cHandle, dev_addr, value, len, 0xff) == 0)
            return;
    }

#endif
}

/*!
 * @brief   IIC读取数据
 * @param   [in] dev_addr：iic器件地址
 * @param   [in] reg_addr：寄存器地址
 * @param   [out] value：读取的数据
 * @param   [in] len：数据长度
 * @return 	0:成功  1：失败
 */
static uint8_t htu21d_iic_read_data(uint8_t dev_addr, uint8_t reg_addr, uint8_t *value, uint8_t len)
{
#if IIC_LL_DRIVE_EN
    uint8_t i = 0;
    uint32_t Tickstart = HAL_GetTick();
#define TIMEOUT 500

    while (LL_I2C_IsActiveFlag_BUSY(IIC_CHANNEL) == SET)
    {
        if ((HAL_GetTick() - Tickstart) > TIMEOUT)
            return 1;
    }

    LL_I2C_HandleTransfer(IIC_CHANNEL, dev_addr, LL_I2C_ADDRSLAVE_7BIT, 1, LL_I2C_MODE_SOFTEND, LL_I2C_GENERATE_START_WRITE);

    while (LL_I2C_IsActiveFlag_TXE(IIC_CHANNEL) == RESET)
    {
        if ((HAL_GetTick() - Tickstart) > TIMEOUT)
            return 1;
    }
    LL_I2C_TransmitData8(IIC_CHANNEL, reg_addr);
    while (LL_I2C_IsActiveFlag_TXE(IIC_CHANNEL) == RESET)
    {
        if ((HAL_GetTick() - Tickstart) > TIMEOUT)
            return 1;
    };
    while (LL_I2C_IsActiveFlag_TC(IIC_CHANNEL) == RESET)
    {
        if ((HAL_GetTick() - Tickstart) > TIMEOUT)
            return 1;
    }

    LL_I2C_HandleTransfer(IIC_CHANNEL, dev_addr, LL_I2C_ADDRSLAVE_7BIT, len, LL_I2C_MODE_AUTOEND, LL_I2C_GENERATE_START_READ); // LL_I2C_MODE_SOFTEND
    while (!LL_I2C_IsActiveFlag_STOP(IIC_CHANNEL))
    {
        if (LL_I2C_IsActiveFlag_RXNE(IIC_CHANNEL))
        {
            value[i] = LL_I2C_ReceiveData8(IIC_CHANNEL);
            i++;
        }

        if ((HAL_GetTick() - Tickstart) > TIMEOUT)
            return 1;
    }

    LL_I2C_ClearFlag_STOP(IIC_CHANNEL);
    return 0;
#else
    HAL_StatusTypeDef state;
    for (int i = 0; i < 3; i++)
    {
        state = HAL_I2C_Mem_Read(&I2cHandle, dev_addr, reg_addr, I2C_MEMADD_SIZE_8BIT, value, len, 0xff);
        if (state == HAL_OK)
            break;
//        HAL_I2C_DeInit(&hi2c1);
//        MX_I2C1_Init();
    }
    if (state != HAL_OK)
    {
        //printf("失败 %d\r\n", state);
    }
    return (state != HAL_OK) ? 1 : 0;
#endif
}

// 温湿度传感器初始化
int HTU21DF_Init(void)
{
    HTU21DF_Reset();

    uint8_t addr = 0x00;

    htu21d_iic_read_data(HTU21DF_I2CADDR, HTU21DF_READREG, &addr, 1);

    if (addr != 0x2) // 应为0x02
    {
        printf("\r\n<-- 找不到温湿度传感器！ -->\r\n");
        return 1;
    }
    printf("\r\n<-- 温湿度传感器正常，ID : 0x%02X -->\r\n", addr);

    return 0;
}

// 温湿度传感器复位
void HTU21DF_Reset(void)
{
    uint8_t sendValue[2] = {0x00, 0x00};
    sendValue[0] = HTU21DF_RESET;
    htu21d_iic_write_data(HTU21DF_I2CADDR, sendValue, 1);
    HAL_Delay(15);
}

// 读取温度值
float HTU21DF_ReadTemperature(void)
{
    //  uint8_t sendValue[2] = { 0x00, 0x00 };
    //  sendValue[0] = HTU21DF_READTEMP;
    //  htu21d_iic_write_data(HTU21DF_I2CADDR, sendValue, 1);

    //  HAL_Delay(50);

    uint8_t recValue[3] = {0x00, 0x00, 0x00};
    htu21d_iic_read_data(HTU21DF_I2CADDR, HTU21DF_READTEMP, recValue, 2);

    uint16_t raw_temp = (uint16_t)(recValue[0] << 8 | recValue[1]);

    float temp = (0.002681 * raw_temp) - 46.85; // 计算摄氏度温度值（0.002681 = 175.72 / 65536）

    if (temp > -40 && temp < 125)
    {
        return temp;
    }
    else
    {
        return 0;
    }
}

// 读取湿度值
float HTU21DF_ReadHumidity(void)
{
    //  uint8_t sendValue[2] = { 0x00, 0x00 };
    //  sendValue[0] = HTU21DF_READHUM;
    //  htu21d_iic_write_data(HTU21DF_I2CADDR, sendValue, 1);
    //

    //  HAL_Delay(50);

    uint8_t recValue[3] = {0x00, 0x00, 0x00};
    htu21d_iic_read_data(HTU21DF_I2CADDR, HTU21DF_READHUM, recValue, 2);

    uint16_t raw_humidity = (uint16_t)(recValue[0] << 8 | recValue[1]); // 将湿度值转换成16位无符号整数

    float hum = (-6.0 + (125.0 / 65536.0) * (float)raw_humidity); // 计算相对湿度值

    if (hum > 0 && hum < 100)
    {
        return hum;
    }
    else
    {
        return 0;
    }
}

void HTU21D_Get_TemperatureAndHumidity(sensor_tempnhumi_t *tempnhumi_sensor)
{
    int16_t temperature = 0;
    int16_t humidity = 0;

    humidity = (int16_t)(HTU21DF_ReadHumidity() * 100);
    temperature = (int16_t)(HTU21DF_ReadTemperature() * 100);

    tempnhumi_sensor->humidity = humidity;
    tempnhumi_sensor->temperature = temperature;
}
