#pragma once

#include <nlohmann/json_fwd.hpp>

#include "ModelLoader.h"

void from_json(const nlohmann::json& data, ModelConfig& config);
