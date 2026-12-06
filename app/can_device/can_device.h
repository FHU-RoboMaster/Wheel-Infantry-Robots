#pragma once

#include "comp_cmd.h"
#include "dj_motor_def.h"
#include "imu_can.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief 完成 CAN 对象绑定、过滤器配置、设备注册与总线启动。
 *
 * 在 RTOS 调度器启动前调用一次即可；内部任一步骤失败即进入 Error_Handler()。
 */
void can_device_Init(void);

/**
 * @brief 注册所有 CAN 设备及其 RX 回调。
 *
 * 须在 STM32CAN_Init() 之后、CAN_StartAll() 之前调用，确保任务之间不会
 * 竞争 STM32CAN_SubscribeRx() 与设备对象初始化。
 * @return OK 成功；否则为失败步骤返回的错误码。
 */
err_t CAN_RegisterAllDevices(void);

/**
 * @brief 启动全部 CAN 总线。
 *
 * 所有设备注册完成后才允许调用；调用后禁止新增 RX 订阅者。
 * @return OK 成功；否则为失败步骤返回的错误码。
 */
err_t CAN_StartAll(void);

/**
 * @brief 获取 IMU CAN 设备对象指针。
 *
 * 供 IMU 任务访问已注册的设备对象，封装内部持有的对象。
 * @return IMU 对象指针。
 */
IMUCAN_t* can_device_get_imu(void);

/**
 * @brief 获取 CAN1 共享 DJI 电机总线对象（供发射与云台共用）。
 *
 * 同一物理 CAN1 上必须共用单个 dj_motor_bus_t，避免不同子模块各自维护
 * 0x1FF 控制组导致相互清零对方槽位。
 * @return 已初始化的 CAN1 DJI 总线指针；未初始化时返回 NULL。
 */
dj_motor_bus_t* can_device_get_can1_dj_bus(void);

/**
 * @brief 获取 CAN2 共享 DJI 电机总线对象（供底盘及后续 CAN2 DJI 电机共用）。
 *
 * 同一物理 CAN2 上统一共用单个 dj_motor_bus_t，避免后续新增模块各自建 bus
 * 导致同控制组互相覆写或重复占用 RX 订阅槽。
 * @return 已初始化的 CAN2 DJI 总线指针；未初始化时返回 NULL。
 */
dj_motor_bus_t* can_device_get_can2_dj_bus(void);

#ifdef __cplusplus
}
#endif
