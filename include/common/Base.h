/**
 * @file Base.h
 * @author Noah G. Wood (@Noah G. Wood)
 * @brief Core pch for shared types, utils, and GLM config
 * @version 0.1
 * @date 2025-07-11
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#pragma once
#include <set>
#include <chrono>
#include <memory>
#include <string>
#include <vector>
#include <variant>
#include <filesystem>
#include <functional>
#include <optional>
#include <stddef.h>
#include <stdint.h>
#include <unordered_map>
#include <cassert>
#include <fstream>
#include <csignal>
#include <iostream>
#include <thread>
#include <mutex>
#include <queue>
#include <atomic>
#include <regex>

#ifndef GLM_FORCE_RADIANS
#define GLM_FORCE_RADIANS
#endif
#ifndef GLM_ENABLE_EXPERIMENTAL
    #define GLM_ENABLE_EXPERIMENTAL
#endif
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtx/euler_angles.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtx/transform.hpp>
// #include <nlohmann/json.hpp>
// using json = nlohmann::json;
namespace fs = std::filesystem;

#include <common/Logger.h>

#include <common/ImGuiExtensions.h>