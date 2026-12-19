#include "Utilities.h"

#include "nlohmann/json.hpp"

void from_json(const nlohmann::json& data, ModelConfig& config)
{
	data.at("id").get_to(config.id);
	data.at("path").get_to(config.path);
}
