/*
 * @Description:
 * @Author: xiaenming
 * @Date: 2026-03-06 11:42:01
 * @LastEditTime: 2026-03-06 14:49:42
 * @LastEditors: xiaenming
 */
#include "ntc_thermistor.h"
#include "math.h"

/**
 * 3950 10k NTC 热敏电阻温度-标称阻值对应表
 * 数据来源：您提供的规格表
 * 温度范围：0℃ 到 90℃
 * 阻值单位：欧姆(Ω)，已取整
 * 数组格式：[温度(℃), 标称阻值(Ω)]
 */
const uint16_t temp_res_table[][2] = {
    // 温度(℃), 标称阻值(Ω)
    {0, 32755},
    {1, 31124},
    {2, 29585},
    {3, 28130},
    {4, 26756},
    {5, 25456},
    {6, 24227},
    {7, 23065},
    {8, 21965},
    {9, 20924},
    {10, 19938},
    {11, 19004},
    {12, 18119},
    {13, 17281},
    {14, 16486},
    {15, 15732},
    {16, 15016},
    {17, 14338},
    {18, 13693},
    {19, 13082},
    {20, 12501},
    {21, 11949},
    {22, 11424},
    {23, 10925},
    {24, 10451},
    {25, 10000},
    {26, 9571},
    {27, 9163},
    {28, 8774},
    {29, 8404},
    {30, 8051},
    {31, 7715},
    {32, 7395},
    {33, 7090},
    {34, 6800},
    {35, 6522},
    {36, 6258},
    {37, 6005},
    {38, 5764},
    {39, 5534},
    {40, 5315},
    {41, 5105},
    {42, 4905},
    {43, 4713},
    {44, 4530},
    {45, 4355},
    {46, 4188},
    {47, 4028},
    {48, 3875},
    {49, 3728},
    {50, 3588},
    {51, 3454},
    {52, 3326},
    {53, 3203},
    {54, 3085},
    {55, 2972},
    {56, 2864},
    {57, 2760},
    {58, 2660},
    {59, 2565},
    {60, 2473},
    {61, 2386},
    {62, 2301},
    {63, 2221},
    {64, 2143},
    {65, 2069},
    {66, 1997},
    {67, 1928},
    {68, 1862},
    {69, 1799},
    {70, 1738},
    {71, 1679},
    {72, 1623},
    {73, 1569},
    {74, 1517},
    {75, 1467},
    {76, 1419},
    {77, 1372},
    {78, 1328},
    {79, 1285},
    {80, 1243},
    {81, 1203},
    {82, 1165},
    {83, 1128},
    {84, 1092},
    {85, 1058},
    {86, 1025},
    {87, 993},
    {88, 962},
    {89, 933},
    {90, 904}};

#define TABLE_SIZE (sizeof(temp_res_table) / sizeof(temp_res_table[0]))

/*!
 * @brief   计算ntc电阻值
 * @param   volt:电压值 单位：mV
 * @return 	电阻值 单位：0.1欧
 */
uint32_t ntc_CalculateResistance(float volt)
{
    float res = 0.0;

    res = (3300 - volt) / volt * 10000;

    return (uint32_t)(res * 10);
}

/**
 * @brief  获取NTC温度值
 * @param  Rntc: NTC当前的阻值，单位：0.1欧
 * @retval 温度值，单位℃
 * @note    NTC阻值和温度公式：Rt = Rp * EXP(B*(1/T-1/Tn))
 *              Rt:热敏电阻的当前阻值;
 *              Rp:热敏电阻在常温下的标称阻值，例如：10k;
 *              B值是热敏电阻的温度系数,例如3950
 *              EXP是e的n次方；
 *              这里T和Tn指的是K度即开尔文温度，K度=273.15(绝对温度)+摄氏度；
 */
float ntc_get_temp(const float Rntc)
{
    float temp;
    temp = Rntc;              // 该函数是获取NTC当前的阻值，需自己实现，返回的值的单位是KΩ
    temp = log(temp / 10000); // ln(Rt/Rp)：Rt:当前温度下的阻值 Rp:25℃下的NTC阻值(K)
    temp /= 3950.0;           // ln(Rt/Rp)/B 注：B值一般为NTC的规格，本次用的NTC型号是3950
    temp += (1 / (273.15 + 25.0));
    temp = 1 / temp;
    temp -= 273.15;
    return temp;
}

/*!
 * @brief   查表法计算ntc电阻值
 * @param   resistance:电阻值
 * @return 	温度值，单位℃
 */
float ntc_get_temp_by_resistance(uint16_t resistance)
{
    // 边界检查
    if (resistance >= temp_res_table[0][1])
    {
        return temp_res_table[0][0] - 1.0f; // 低于0℃
    }
    if (resistance <= temp_res_table[TABLE_SIZE - 1][1])
    {
        return temp_res_table[TABLE_SIZE - 1][0] + 1.0f; // 高于90℃
    }

    // 二分查找
    uint8_t low = 0;
    uint8_t high = TABLE_SIZE - 1;
    uint8_t mid;

    while ((high - low) > 1)
    {
        mid = (low + high) / 2;

        if (temp_res_table[mid][1] > resistance)
        {
            low = mid; // 当前点电阻大于测量值，向高温方向查找
        }
        else if (temp_res_table[mid][1] < resistance)
        {
            high = mid; // 当前点电阻小于测量值，向低温方向查找
        }
        else
        {
            return (float)temp_res_table[mid][0]; // 精确匹配
        }
    }

    // 线性插值（使用整型运算提高速度）
    uint16_t r_low = temp_res_table[low][1];
    uint16_t r_high = temp_res_table[high][1];
    int16_t t_low = temp_res_table[low][0];
    int16_t t_high = temp_res_table[high][0];

    // 使用整型运算计算插值，最后转换为浮点数
    // 公式: temp = t_low + (t_high - t_low) * (resistance - r_low) / (r_high - r_low)
    int32_t numerator = (int32_t)(t_high - t_low) * (resistance - r_low);
    int32_t denominator = r_high - r_low;

    // 避免除零错误
    if (denominator == 0)
    {
        return (float)t_low;
    }

    float temp = t_low + (float)numerator / denominator;

    return temp;
}

