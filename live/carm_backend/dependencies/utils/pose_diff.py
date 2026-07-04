"""
brief: 计算两个齐次变换矩阵之间的差值
author: Fangping Yang
date: 2025-08-27
"""
import numpy as np
from scipy.spatial.transform import Rotation as R

def homogeneous_diff(T1, T2):
    """
    计算两个齐次变换矩阵之间的差值
    返回位置差值和旋转差值(四元数形式)
    """
    # 位置差值
    pos_diff = T2[:3, 3] - T1[:3, 3]
    
    # 旋转差值
    R1 = T1[:3, :3]
    R2 = T2[:3, :3]
    R_diff = R2 @ R1.T  # 相对旋转矩阵
    
    # 转换为四元数
    rot_diff = R.from_matrix(R_diff).as_quat()
    
    return pos_diff, rot_diff

def homogeneous_diff_with_scale(T1, T2, scale):
    """
    计算两个齐次变换矩阵之间的差值,位移和旋转都缩放scale倍
    返回位置差值和旋转差值(四元数形式)
    """
    pos_diff = T2[:3, 3] - T1[:3, 3]
    pos_diff = pos_diff * scale
    
    R1 = T1[:3, :3]
    R2 = T2[:3, :3]
    R_diff = R2 @ R1.T  # 相对旋转矩阵
    
    q1 = np.array([0, 0, 0, 1]) # 初始四元数为单位四元数
    q2 = R.from_matrix(R_diff).as_quat()
    rot_diff = quaternion_slerp(q1, q2, scale)
    
    return pos_diff, rot_diff

def quaternion_slerp(q0, q1, t):
    """球面线性插值 (Slerp)"""
    # 确保单位四元数
    q0 = q0 / np.linalg.norm(q0)
    q1 = q1 / np.linalg.norm(q1)
    
    # 计算点积和夹角
    dot = np.dot(q0, q1)

    # 若点积为负，取反以保证最短路径
    if dot < 0.0:
        q1 = -q1
        dot = -dot
    
    # 避免数值误差导致超出[-1,1]范围
    dot = np.clip(dot, -1.0, 1.0)
    theta = np.arccos(dot)

    # 当角度接近0时退化为线性插值
    if theta < 1e-7:
        return (1 - t) * q0 + t * q1
    
    # 标准Slerp计算
    return (np.sin((1 - t) * theta) * q0 + np.sin(t * theta) * q1) / np.sin(theta)


def apply_transform_to_pose(pose, pos_diff, quat_diff, swap_x = False):
    """
    将差值应用到目标位姿(四元数表示)
    pose: [x, y, z, qx, qy, qz, qw]
    pos_diff: [dx, dy, dz]
    quat_diff: [qx, qy, qz, qw]
    """
    # 更新位置
    new_pos = pose[:3] + pos_diff
    # 更新姿态(四元数乘法)
    current_quat = pose[3:]
    diff_quat = R.from_quat(quat_diff)
    current_rot = R.from_quat(current_quat)
    new_rot = diff_quat * current_rot #scipy.spatial.transform.Rotation类支持四元数乘法
    new_quat = new_rot.as_quat()
    
    return np.concatenate([new_pos, new_quat])


def transform_diff_to_right_hand(pos_diff, quat_diff):
    """
     将位置差值和旋转差值从左手系->右手系，X轴换向
    """
    pos_diff[0] = -pos_diff[0]
    quat_diff[1] = -quat_diff[1]
    quat_diff[2] = -quat_diff[2]
    return pos_diff, quat_diff

# 示例使用
if __name__ == "__main__":
    # 创建两个示例齐次变换矩阵
    T1 = np.eye(4)
    T1[:3, 3] = [1, 2, 3]  # 平移部分
    T1[:3, :3] = R.from_euler('xyz', [30, 0, 0], degrees=True).as_matrix()  # 旋转部分
    
    T2 = np.eye(4)
    T2[:3, 3] = [2, 3, 4]  # 平移部分
    T2[:3, :3] = R.from_euler('xyz', [45, 10, 5], degrees=True).as_matrix()  # 旋转部分
    
    # 计算差值
    pos_diff, quat_diff = homogeneous_diff(T1, T2)
    print("位置差值:", pos_diff)
    print("旋转差值(四元数):", quat_diff)
    
    # 测试homogeneous_diff_with_scale函数
    print("\n=== 测试 homogeneous_diff_with_scale 函数 ===")
    scale = 0.5
    pos_diff_scaled, quat_diff_scaled = homogeneous_diff_with_scale(T1, T2, scale)
    print(f"缩放因子: {scale}")
    print(f"原始位置差值: {pos_diff}")
    print(f"缩放后位置差值: {pos_diff_scaled}")
    print(f"原始旋转差值: {quat_diff}")
    print(f"缩放后旋转差值: {quat_diff_scaled}")
    
    # 验证位置缩放是否正确
    expected_pos_scaled = pos_diff * scale
    print(f"期望位置差值: {expected_pos_scaled}")
    print(f"位置缩放验证: {np.allclose(pos_diff_scaled, expected_pos_scaled)}")
    
    # 目标位姿(四元数表示)
    target_pose = np.array([0, 0, 0, 0, 0, 0, 1])  # [x,y,z, qx,qy,qz,qw]
    
    # 应用差值
    new_pose = apply_transform_to_pose(target_pose, pos_diff, quat_diff)
    print("\n原始位姿:", target_pose)
    print("更新后位姿:", new_pose)

    target_pose = np.array([0.7039559864711157, -0.000869637544775567, 0.1240001266616316, 0.7855643723701965, 0.00044020699379249123, 0.6187797387545182, -0.00024080554813631644])  # [x,y,z, qx,qy,qz,qw]
    pos_diff = np.array([0.0, 0.0, 0.0])
    quat_diff = np.array([0, 0, 0, 1])
    new_pose = apply_transform_to_pose(target_pose, pos_diff, quat_diff)
    print("\n原始位姿:", target_pose)
    print("更新后位姿:", new_pose)
     
    # 测试quaternion_slerp
    # 初始姿态和目标姿态 (w, x, y, z 格式)
    q_start = np.array([0.707, 0, 0.707, 0])   # 绕Y轴旋转90°
    q_target = np.array([0, 0, 1, 0])          # 绕Y轴旋转180°

    # 生成5个插值点 (t=0, 0.25, 0.5, 0.75, 1)
    steps = [quaternion_slerp(q_start, q_target, t) for t in np.linspace(0, 1, 5)]

    # 转换为欧拉角可视化
    for i, q in enumerate(steps):
        euler = R.from_quat(q).as_euler('xyz', degrees=True)
        print(f"Step {i}: Euler Angles (°) = {euler}")
    
        

    