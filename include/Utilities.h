#pragma once

#include <nlohmann/json_fwd.hpp>

#include "Entity.h"
#include "ModelLoader.h"
#include "Transform.h"

void from_json(const nlohmann::json& data, ModelConfig& config);
void from_json(const nlohmann::json& data, TransformData& config);
void from_json(const nlohmann::json& data, EntityConfig& config);
