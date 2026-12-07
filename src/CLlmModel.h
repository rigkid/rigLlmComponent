#pragma once

#include <entt/entt.hpp>
#include <string>
#include <vector>

#include "ecs/PropertyReflection.h"

namespace rigkit {
namespace ecs {

/**
 * @brief A local language model and its context limits. Speaks `rig.llm.model`.
 * @details `asset` is a `rig.media.asset_ref` entity (the GGUF file), not a raw path.
 * `modelId` is the name the engine reports or the host lists (for example a file stem).
 * `targetArch` is what the model was prepared for; a backend that cannot run it reports
 * unavailable, it never reinterprets the file. Live process state, token streams, and device
 * handles live in the backend pack, not here.
 */
struct CLlmModel {
	enum class TargetArch : int { Hailo10h = 0, Cpu = 1, Gpu = 2, Vulkan = 3, Cuda = 4 };

	entt::entity asset{entt::null};
	std::string modelId;
	TargetArch targetArch = TargetArch::Cpu;
	int contextTokens = 4096;
	int maxTokens = 1024;

	std::vector<sProp> GetProperties() {
		static const char* const kArch[] = {"hailo10h", "cpu", "gpu", "vulkan", "cuda"};
		return {{0, "modelId", EPT_STRING, &modelId},
				{1, "targetArch", EPT_ENUM, reinterpret_cast<int*>(&targetArch), kArch, 5},
				{2, "contextTokens", EPT_INT, &contextTokens},
				{3, "maxTokens", EPT_INT, &maxTokens}};
	}
};

} // namespace ecs
} // namespace rigkit
