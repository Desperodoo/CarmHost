#!/usr/bin/env python3
"""
旋转变换工具函数
提供绕X轴旋转90度的齐次变换矩阵函数
"""

import numpy as np
from scipy.spatial.transform import Rotation as R

# 相对导入（当作为包使用时）
from .pose_diff import (homogeneous_diff, homogeneous_diff_with_scale,
                       quaternion_slerp)
# 从 surreal 包导入（作为已安装的包）
from surreal.surreal_data_model import CalibrationMode


def rotate_x_90_ccw(homogeneous_matrix):
    """
    对4维齐次变换矩阵绕X轴逆时针旋转90度
    
    Args:
        homogeneous_matrix (numpy.ndarray): 4x4齐次变换矩阵
        
    Returns:
        numpy.ndarray: 变换后的4x4齐次变换矩阵
        
    Raises:
        ValueError: 如果输入矩阵不是4x4的
    """
    # 检查输入矩阵的维度
    if homogeneous_matrix.shape != (4, 4):
        raise ValueError("输入矩阵必须是4x4的齐次变换矩阵")
    
    # 创建绕X轴旋转90度的变换矩阵
    # 注意：R.from_euler使用度数(degrees=True)
    rotation_matrix = R.from_euler('x', 90, degrees=True).as_matrix()
    
    # 创建4x4的齐次变换矩阵
    T_x_90_ccw = np.eye(4)
    T_x_90_ccw[:3, :3] = rotation_matrix
    
    # 应用变换：T_x_90_ccw @ homogeneous_matrix
    transformed_matrix = T_x_90_ccw @ homogeneous_matrix
    
    return transformed_matrix

# 求将手柄坐标变换至自研臂后的矩阵
def surreal_to_arm_projection(homogeneous_matrix, calibration_mode):
    """
    将surreal坐标变换至自研臂后的矩阵,采用投影法，直接计算齐次变换矩阵
    两种模式，需要根据标定结果选择
    x_left = True: 手柄X轴向左
    x_left = False: 手柄X轴向前
    """  
    T = np.eye(4)
    if calibration_mode == CalibrationMode.X_LEFT.value:
        T[:3, :3] = [[0,0,-1],
             [1,0,0],
             [0,1,0]]
        
    elif calibration_mode == CalibrationMode.X_FORWARD.value:
        T[:3, :3] = [[1,0,0],
             [0,0,1],
             [0,1,0]]
    elif calibration_mode == CalibrationMode.X_RIGHT.value:
        T[:3, :3] = [[0,0,1],
             [-1,0,0],
             [0,1,0]]
    elif calibration_mode == CalibrationMode.X_BACKWARD.value:
        T[:3, :3] = [[-1,0,0],
             [0,0,-1],
             [0,1,0]]
    else:
        raise ValueError("Invalid calibration mode")
    transformed_matrix = T @ homogeneous_matrix
    return transformed_matrix

def surreal_to_arm_euler(homogeneous_matrix, calibration_mode):
    """
    将自研臂坐标变换至surreal坐标后的矩阵,采用欧拉法
    """
    if calibration_mode == CalibrationMode.X_LEFT.value:
        return surreal_to_arm_x_left(homogeneous_matrix)
    elif calibration_mode == CalibrationMode.X_FORWARD.value:
        return surreal_to_arm_x_forward(homogeneous_matrix)
    elif calibration_mode == CalibrationMode.X_RIGHT.value:
        return surreal_to_arm_x_right(homogeneous_matrix)
    elif calibration_mode == CalibrationMode.X_BACKWARD.value:
        return surreal_to_arm_x_backward(homogeneous_matrix)

def surreal_to_arm_x_left(homogeneous_matrix):
    """
    将x轴向左的surreal坐标变换至自研臂坐标,采用欧拉法
    """
    rotation_matrix_x = R.from_euler('x', 90, degrees=True).as_matrix()
    T_x= np.eye(4)
    T_x[:3, :3] = rotation_matrix_x

    rotation_matrix_z = R.from_euler('z', 90, degrees=True).as_matrix()
    T_z = np.eye(4)
    T_z[:3, :3] = rotation_matrix_z

    T_x_inv = [[-1,0,0,0],
         [0,1,0,0],
         [0,0,1,0], 
         [0,0,0,1]] # X轴反向
    transformed_matrix = T_x_inv@T_z @ T_x @ homogeneous_matrix  
    return transformed_matrix

def surreal_to_arm_x_forward(homogeneous_matrix):
    """
    将x轴向前的surreal坐标变换至自研臂坐标,采用欧拉法
    """
    rotation_matrix_x = R.from_euler('x', 90, degrees=True).as_matrix()
    T_x= np.eye(4)
    T_x[:3, :3] = rotation_matrix_x

    T_y_inv = [[1,0,0,0],
         [0,-1,0,0],
         [0,0,1,0], 
         [0,0,0,1]] # Y轴反向
    transformed_matrix = T_y_inv @T_x @ homogeneous_matrix  
    return transformed_matrix

def surreal_to_arm_x_right(homogeneous_matrix):
    """
    将x轴向右的surreal坐标变换至自研臂坐标,采用欧拉法
    """
    rotation_matrix_x = R.from_euler('x', 90, degrees=True).as_matrix()
    T_x= np.eye(4)
    T_x[:3, :3] = rotation_matrix_x

    rotation_matrix_z = R.from_euler('z', 90, degrees=True).as_matrix()
    T_z = np.eye(4)
    T_z[:3, :3] = rotation_matrix_z

    T_y_inv = [[1,0,0,0],
         [0,-1,0,0],
         [0,0,1,0], 
         [0,0,0,1]] # Y轴反向
         
    transformed_matrix = T_y_inv @ T_z @ T_x @ homogeneous_matrix   
    # print("transformed_matrix: ",transformed_matrix)
    return transformed_matrix

def surreal_to_arm_x_backward(homogeneous_matrix):
    """
    将x轴向后的surreal坐标变换至自研臂坐标,采用欧拉法
    """
    rotation_matrix_x = R.from_euler('x', 90, degrees=True).as_matrix()
    T_x= np.eye(4)
    T_x[:3, :3] = rotation_matrix_x

    T_x_inv = [[-1,0,0,0],
         [0,1,0,0],
         [0,0,1,0], 
         [0,0,0,1]] # X轴反向
    transformed_matrix = T_x_inv @ T_x @ homogeneous_matrix  
    return transformed_matrix


def transform_diff_to_right_hand(pos_diff, quat_diff, calibration_mode):
    """
     将位置差值和旋转差值从左手系->右手系，X轴换向
    """
    pos_diff[0] = -pos_diff[0]
    if calibration_mode == CalibrationMode.X_LEFT.value or calibration_mode == CalibrationMode.X_BACKWARD.value:
        # print("transform_diff_to_right_hand: X_LEFT or X_BACKWARD")
        quat_diff[1] = -quat_diff[1]
        quat_diff[2] = -quat_diff[2]
    elif calibration_mode == CalibrationMode.X_FORWARD.value or calibration_mode == CalibrationMode.X_RIGHT.value:
        # print("transform_diff_to_right_hand: X_FORWARD or X_RIGHT")
        quat_diff[0] = -quat_diff[0]
        quat_diff[2] = -quat_diff[2]
    return pos_diff, quat_diff

# 求将手柄坐标变换至自研臂后的矩阵
def pico_to_arm(homogeneous_matrix):
    """
    将pico坐标变换至自研臂后的矩阵
    1. 沿基坐标系的X轴，按右手坐标系X轴逆时针转90度
    2. 沿基坐标系的Z轴，旋转-90度
    """  
    rotation_matrix_x = R.from_euler('x', 90, degrees=True).as_matrix()
    T_x= np.eye(4)
    T_x[:3, :3] = rotation_matrix_x

    rotation_matrix_z = R.from_euler('z', -90, degrees=True).as_matrix()
    T_z = np.eye(4)
    T_z[:3, :3] = rotation_matrix_z
    transformed_matrix = T_z @ T_x @ homogeneous_matrix  
    print("transformed_matrix: ",transformed_matrix)
    return transformed_matrix

if __name__ == "__main__":
    # 测试三种等价的姿态变换方式
    homogeneous_matrix = np.eye(4)
    homogeneous_matrix[:3, :3] = R.from_euler('x', 90, degrees=True).as_matrix()
    homogeneous_matrix[:3, 3] = [1, 2, 3]
    ori_mat = homogeneous_matrix.copy()
    print("原始矩阵: ",ori_mat)

    
    
    rotation_matrix_y = R.from_euler('y', 45, degrees=True).as_matrix()
    T_y= np.eye(4)
    T_y[:3, :3] = rotation_matrix_y
    new_mat = T_y @ homogeneous_matrix

    pos_diff, quat_diff = homogeneous_diff(ori_mat, new_mat)
    pos_diff_scaled, quat_diff_scaled = homogeneous_diff_with_scale(ori_mat, new_mat, 0.5)

    print("pos_diff, quat_diff:",pos_diff, quat_diff)
    print("pos_diff_scaled, quat_diff_scaled:",pos_diff_scaled, quat_diff_scaled)
    euler = R.from_quat(quat_diff).as_euler('xyz', degrees=True)
    print("euler:", euler)
    euler_scaled = R.from_quat(quat_diff_scaled).as_euler('xyz', degrees=True)
    print("euler_scaled:", euler_scaled)

    # 测试采用欧拉法左乘，将手柄坐标变换至自研臂后的矩阵
    rotation_matrix_x = R.from_euler('x', 90, degrees=True).as_matrix()
    T_x= np.eye(4)
    T_x[:3, :3] = rotation_matrix_x

    rotation_matrix_z = R.from_euler('z', -90, degrees=True).as_matrix()
    T_z = np.eye(4)
    T_z[:3, :3] = rotation_matrix_z
    
    # T_new = [[1,0,0,0],
    #      [0,-1,0,0],
    #      [0,0,1,0],
    #      [0,0,0,1]]
    # matrix = T_new @ T_z @ T_x 
    matrix = T_z @ T_x 
    print("采用欧拉法，maxtix:", matrix)
    # t_res_euler = matrix @ homogeneous_matrix
    # print("采用欧拉法，maxtix:", t_res_euler)

    # 采用投影矩阵，将手柄坐标变换至自研臂后的矩阵
    T = [[0,0,-1,0],
         [1,0,0,0],
         [0,1,0,0],
         [0,0,0,1]]
    
    print("投影矩阵T:", T)

    ori_mat_arm = T @ ori_mat
    new_mat_arm = T @ new_mat
    T = np.eye(4)
    q = R.from_matrix(T[:3, :3]).as_quat()
    print("q:",q)

    pos_diff, quat_diff = homogeneous_diff(ori_mat_arm, new_mat_arm)
    print("pos_diff, quat_diff:",pos_diff, quat_diff)
    pos_diff_scaled, quat_diff_scaled = homogeneous_diff_with_scale(ori_mat_arm, new_mat_arm, 0.5)
    print("pos_diff_scaled, quat_diff_scaled:",pos_diff_scaled, quat_diff_scaled)
    # 将quat_diff 转换为欧拉角
    euler = R.from_quat(quat_diff).as_euler('xyz', degrees=True)
    print("euler:", euler)
    euler_scaled = R.from_quat(quat_diff_scaled).as_euler('xyz', degrees=True)
    print("euler_scaled:", euler_scaled)

    q_diff = quaternion_slerp(q, quat_diff, 0.5)
    print("q_diff:", q_diff)
    euler_diff = R.from_quat(q_diff).as_euler('xyz', degrees=True)
    print("euler_diff:", euler_diff)
    # t_res_projection = T @ homogeneous_matrix
    # print("采用投影矩阵，maxtix:", t_res_projection)

    # # 测试用采用欧拉法右乘，将手柄坐标变换至自研臂后的矩阵
    # rotation_matrix_x = R.from_euler('x', 90, degrees=True).as_matrix()
    # T_x= np.eye(4)
    # T_x[:3, :3] = rotation_matrix_x

    # rotation_matrix_y = R.from_euler('y', -90, degrees=True).as_matrix()
    # T_y = np.eye(4)
    # T_y[:3, :3] = rotation_matrix_y
    # matrix =   T_x @ T_y 

    # t_res_euler_right = matrix @ homogeneous_matrix
    # print("采用欧拉法右乘，maxtix:", t_res_euler_right)

    # 测试投影法和欧拉法的等价
    # calibration_mode = CalibrationMode.X_LEFT
    # t_res_projection = surreal_to_arm_projection(ori_mat, calibration_mode.value)
    # print("采用投影法，maxtix:", t_res_projection)
    # pos_projection = t_res_projection[:3, 3]
    # quat_projection = R.from_matrix(t_res_projection[:3, :3]).as_quat()
    # print("四元素:", quat_projection)

    # t_res_euler = surreal_to_arm_euler(ori_mat, calibration_mode.value)
    # pos = t_res_euler[:3, 3]
    # quat = R.from_matrix(t_res_euler[:3, :3]).as_quat()
    # print("四元素:", quat)
    # pos1, quat1 = transform_diff_to_right_hand(pos, quat, calibration_mode.value)
    # t_res_euler1 = np.eye(4)
    # t_res_euler1[:3, 3] = pos1
    # t_res_euler1[:3, :3] = R.from_quat(quat1).as_matrix()
    # print("采用欧拉法，maxtix:", t_res_euler1)

    
    print("=== 测试完成 ===")
