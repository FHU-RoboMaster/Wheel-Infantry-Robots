#include "convert.h"

#include <math.h>
#include <stdint.h>
/**
************************************************************************
* @brief:      	float_to_uint: 浮点数转换为无符号整数函数
* @param[in]:   x_float:	待转换的浮点数
* @param[in]:   x_min:		范围最小值
* @param[in]:   x_max:		范围最大值
* @param[in]:   bits: 		目标无符号整数的位数（1..30）
* @retval:     	无符号整数结果（钳位至 [0, (1<<bits)-1]）
* @details:    	将给定的浮点数 x 在指定范围 [x_min, x_max]
*内进行线性映射，对非法参数、非有限值及越界输入执行安全回退与钳位。
************************************************************************
**/
int float_to_uint(float x_float, float x_min, float x_max, int bits) {
  if ((bits <= 0) || (bits >= 31) || !isfinite(x_min) || !isfinite(x_max) ||
      !(x_max > x_min)) {
    return 0;
  }

  const uint32_t max_int = (1UL << (uint32_t)bits) - 1UL;
  if (!isfinite(x_float)) {
    /* 非有限值优先回退到 0（在对称量程内即安全零点），否则回退到下界。 */
    x_float = ((x_min <= 0.0f) && (x_max >= 0.0f)) ? 0.0f : x_min;
  }
  if (x_float <= x_min) {
    return 0;
  }
  if (x_float >= x_max) {
    return (int)max_int;
  }

  const float span = x_max - x_min;
  const float scaled = (x_float - x_min) * ((float)max_int) / span;
  if (scaled <= 0.0f) {
    return 0;
  }
  if (scaled >= (float)max_int) {
    return (int)max_int;
  }
  return (int)scaled;
}
/**
************************************************************************
* @brief:      	uint_to_float: 无符号整数转换为浮点数函数
* @param[in]:   x_int: 待转换的无符号整数
* @param[in]:   x_min: 范围最小值
* @param[in]:   x_max: 范围最大值
* @param[in]:   bits:  无符号整数的位数（1..30）
* @retval:     	浮点数结果（钳位至 [x_min, x_max]）
* @details:    	将给定的无符号整数 x_int 在指定范围 [x_min, x_max]
*内进行线性映射，对非法参数及越界整数执行安全钳位与精确端点输出。
************************************************************************
**/
float uint_to_float(int x_int, float x_min, float x_max, int bits) {
  if ((bits <= 0) || (bits >= 31) || !isfinite(x_min) || !isfinite(x_max) ||
      !(x_max > x_min)) {
    return 0.0f;
  }

  const int max_int = (int)((1UL << (uint32_t)bits) - 1UL);
  if (x_int <= 0) {
    return x_min;
  }
  if (x_int >= max_int) {
    return x_max;
  }

  const float span = x_max - x_min;
  return ((float)x_int) * span / ((float)max_int) + x_min;
}
