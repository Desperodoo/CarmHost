#pragma once

#include <mutex>

#include "ca_five_kinematics.h"
#include "ca_four_kinematics.h"
#include "carm_abstract_kinematics.h"
#include "carm_tool_abstract_kinematics.h"
#include "carm_utilities/enum_string.hpp"
#include "cs_gripper_kinematics.h"
#include "interface/itool_user_interface.h"
#include "log_manager.h"
#include "org_kinematics.h"
#include "param_config.h"
#include "sw_six_kinematics.h"

enum class ModelTypeEnum {
    none = -1,
    org,
    sw,
    c4a,
    c5a,
};

enum class ToolTypeEnum {
    none = -1,
    grp,
    ryhand,
};

static std::map<ModelTypeEnum, std::string> model_type_str{
        {ModelTypeEnum::none, "none"},
        {ModelTypeEnum::org, "org"},
        {ModelTypeEnum::sw, "sw"},
        {ModelTypeEnum::c4a, "c4a"},
        {ModelTypeEnum::c5a, "c5a"},
};

static std::map<ToolTypeEnum, std::string> tool_type_str{
        {ToolTypeEnum::none, "flange"},
        {ToolTypeEnum::grp, "gripper_base"},
        {ToolTypeEnum::ryhand, "ryhand_base"},
};

namespace kine {
class KinematicsAdaptor : public iToolEvent {
private:
    std::vector<std::shared_ptr<CarmAbstractKinematics>> kine_ptr_list_;
    std::mutex tool_ptr_mtx_;
    std::vector<std::shared_ptr<CarmToolAbstractKinematics>> tool_kine_ptr_list_;

public:
    KinematicsAdaptor() { tool_manager_global.attachToolEventListener(this); }
    ~KinematicsAdaptor() {}

    static kine::KinematicsAdaptor& getInstance() {
        static kine::KinematicsAdaptor k;
        return k;
    }
    bool addRobot(const std::string& arm_name, const std::string& model_type) {
        ModelTypeEnum current_model_type;
        int robot_type = carm::str_2_enum(model_type_str, model_type);
        if (robot_type != INT_MAX) {
            current_model_type = (ModelTypeEnum) robot_type;
            minfo("KinematicsAdaptor add robot %s", arm_name.c_str());
        } else {
            current_model_type = ModelTypeEnum::none;
            mwarn("正逆运动学不支持机器人%s", arm_name.c_str());
            return false;
        }
        std::shared_ptr<CarmAbstractKinematics> kine_ptr = nullptr;
        switch (current_model_type) {
        case ModelTypeEnum::sw: {
            kine_ptr = std::make_shared<SwSixKinematics>(arm_name);
            break;
        }
        case ModelTypeEnum::c4a: {
            kine_ptr = std::make_shared<CaFourKinematics>(arm_name);
            break;
        }
        case ModelTypeEnum::c5a: {
            kine_ptr = std::make_shared<CaFiveKinematics>(arm_name);
            break;
        }
        case ModelTypeEnum::org: {
            kine_ptr = std::make_shared<OrgKinematics>(arm_name);
            break;
        }
        default: {
            return false;
        }
        }
        kine_ptr_list_.push_back(kine_ptr);
        minfo("KinematicsAdaptor add robot %s, kinematics ptr valid %b",
              arm_name.c_str(),
              kine_ptr != nullptr);

        std::shared_ptr<CarmToolAbstractKinematics> tool_ptr = nullptr;
        tool_ptr = std::make_shared<CarmToolAbstractKinematics>("");
        tool_kine_ptr_list_.push_back(tool_ptr);
        return true;
    }
    std::shared_ptr<CarmAbstractKinematics> getKinematicsPtr(int index) {
        if (index < kine_ptr_list_.size())
            return kine_ptr_list_[index];
        else
            return nullptr;
    }
    std::shared_ptr<CarmAbstractKinematics> getKinematicsPtr(const std::string& robot) {
        for (auto k : kine_ptr_list_) {
            if (k->getRobotName() == robot) {
                return k;
            }
        }
        return nullptr;
    }
    std::shared_ptr<CarmAbstractKinematics> operator[](int index) {
        if (index < kine_ptr_list_.size())
            return kine_ptr_list_[index];
        else
            return nullptr;
    }
    std::shared_ptr<CarmAbstractKinematics> operator[](const std::string& robot) {
        for (auto k : kine_ptr_list_) {
            if (k->getRobotName() == robot) {
                return k;
            }
        }
        return nullptr;
    }
    std::vector<std::shared_ptr<CarmAbstractKinematics>> getKinematicsPtrList() {
        return kine_ptr_list_;
    }
    std::vector<std::shared_ptr<CarmToolAbstractKinematics>> getToolKinematicsPtrList() {
        std::lock_guard<std::mutex> lock(tool_ptr_mtx_);
        return tool_kine_ptr_list_;
    }

    virtual void onToolChanged(int index, int tool_index) {
        if (tool_index < 0 ||
            tool_index >= param_global[index]->coordinate_frame.tool_coordinate.size()) {
            mwarn("输入工具号超限, tool_index = %d, limit = 0 - %d",
                  tool_index,
                  param_global[index]->coordinate_frame.tool_coordinate.size());
            return;
        }
        kine_ptr_list_[index]->onToolChanged(tool_index);

        std::string tool_name =
                param_global[index]->coordinate_frame.tool_coordinate[tool_index].type;
        if (tool_kine_ptr_list_[index]->getToolName() == tool_name) {
            minfo("KinematicsAdaptor tool is already %s", tool_name.c_str());
            return;
        }
        ToolTypeEnum current_tool_type;
        int tool_id = carm::str_2_enum(tool_type_str, tool_name);
        if (tool_id != INT_MAX) {
            current_tool_type = (ToolTypeEnum) tool_id;
        } else {
            current_tool_type = ToolTypeEnum::none;
            mwarn("正逆运动学不支持工具%s", tool_name.c_str());
            return;
        }
        std::shared_ptr<CarmToolAbstractKinematics> kine_ptr = nullptr;
        switch (current_tool_type) {
        case ToolTypeEnum::none: {
            kine_ptr = std::make_shared<CarmToolAbstractKinematics>("");
            break;
        }
        case ToolTypeEnum::grp: {
            kine_ptr = std::make_shared<CSGripperKinematics>(tool_name);
            break;
        }
        case ToolTypeEnum::ryhand: {
            kine_ptr = std::make_shared<CarmToolAbstractKinematics>(tool_name);
            break;
        }
        default: {
            return;
        }
        }
        {
            std::lock_guard<std::mutex> lock(tool_ptr_mtx_);
            tool_kine_ptr_list_[index] = kine_ptr;
        }
        minfo("KinematicsAdaptor change tool %s, kinematics ptr valid %b",
              tool_name.c_str(),
              kine_ptr != nullptr);
    }
};
}  // namespace kine

#define kinematics_adaptor_global kine::KinematicsAdaptor::getInstance()
