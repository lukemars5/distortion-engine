#include "Utilities.h"

#include "nlohmann/json.hpp"

void from_json(const nlohmann::json& data, ModelConfig& config)
{
	data.at("id").get_to(config.id);
	data.at("path").get_to(config.path);
}

void from_json(const nlohmann::json& data, TransformData& config)
{
	config.position.x = data.at("position")[0].get<float>();
	config.position.y = data.at("position")[0].get<float>();
	config.position.z = data.at("position")[0].get<float>();
	config.rotation.x = data.at("rotation")[0].get<float>();
	config.rotation.y = data.at("rotation")[0].get<float>();
	config.rotation.z = data.at("rotation")[0].get<float>();
	config.scale.x = data.at("scale")[0].get<float>();
	config.scale.y = data.at("scale")[0].get<float>();
	config.scale.z = data.at("scale")[0].get<float>();
}

void from_json(const nlohmann::json& data, EntityConfig& config)
{
	data.at("name").get_to(config.name);
	data.at("transform").get_to(config.transform);
	data.at("model").get_to(config.model);
}
